#ifndef AUDIO_ENGINE_HPP
#define AUDIO_ENGINE_HPP

#include <portaudio.h>
#include <vector>
#include <iostream>
#include <algorithm>
#include <cmath>
#include "../modules/arrangement/TrackData.hpp"
#include "../core/Transport.hpp"
#include "../core/AudioAnalyzer.hpp"

class AudioEngine {
public:
    float globalPitch = 1.0f;  
    float masterVolume = 1.0f; 

    AudioEngine() : stream(nullptr), tracks(nullptr), transport(nullptr), analyzer(nullptr) {}
    ~AudioEngine() { Stop(); }

    bool Init() {
        PaError err = Pa_Initialize();
        if (err != paNoError) return false;

        err = Pa_OpenDefaultStream(&stream, 0, 2, paFloat32, 44100, 256, AudioCallback, this);
        if (err != paNoError) return false;

        return true;
    }

    void Start() { 
        if (stream) Pa_StartStream(stream); 
    }

    void Stop() { 
        if (stream) {
            Pa_StopStream(stream);
            Pa_CloseStream(stream);
            stream = nullptr;
        }
        Pa_Terminate(); 
    }

    void SetProjectData(std::vector<TrackData*>* t, Transport* tr, AudioAnalyzer* al) {
        tracks = t;
        transport = tr;
        analyzer = al;
    }

private:
    PaStream* stream;
    std::vector<TrackData*>* tracks;
    Transport* transport;
    AudioAnalyzer* analyzer;

    static int AudioCallback(const void* inputBuffer, void* outputBuffer,
                             unsigned long framesPerBuffer,
                             const PaStreamCallbackTimeInfo* timeInfo,
                             PaStreamCallbackFlags statusFlags,
                             void* userData) 
    {
        AudioEngine* engine = (AudioEngine*)userData;
        float* out = (float*)outputBuffer;
        
        std::fill(out, out + (framesPerBuffer * 2), 0.0f);

        if (!engine->transport || !engine->tracks) return paContinue;

        // Si el transporte está en pausa, limpiamos los VUs de todos los tracks
        if (!engine->transport->isPlaying.load()) {
            for (auto* track : *engine->tracks) {
                track->peakLevel *= 0.85f; // Caída suave a cero
            }
            if (engine->analyzer) {
                for (unsigned int i = 0; i < framesPerBuffer; i++) engine->analyzer->pushSample(0.0f);
            }
            return paContinue;
        }

        long long currentPos = engine->transport->currentSamplePosition.load();
        float pScale = engine->globalPitch;

        // --- MEZCLA DE TRACKS Y CÁLCULO DE VU METERS ---
        for (auto* track : *engine->tracks) {
            float trackMax = 0.0f; // Para capturar el pico de este buffer

            if (!track->muted) {
                for (auto& clip : track->clips) {
                    if (!clip.data || !clip.isLoaded) continue;

                    long long clipStart = clip.position;
                    long long clipEnd = clip.position + (long long)(clip.frames / pScale);

                    for (unsigned int f = 0; f < framesPerBuffer; f++) {
                        long long absoluteFrame = currentPos + f;
                        if (absoluteFrame >= clipStart && absoluteFrame < clipEnd) {
                            double frameInClip = (double)(absoluteFrame - clipStart) * pScale;
                            long long idx = (long long)frameInClip;
                            
                            if (idx < clip.frames - 1) {
                                float trackVol = track->volume;
                                float leftSample = 0, rightSample = 0;

                                if (clip.channels == 2) {
                                    leftSample = clip.data[idx * 2] * trackVol;
                                    rightSample = clip.data[idx * 2 + 1] * trackVol;
                                } else { 
                                    leftSample = rightSample = clip.data[idx] * trackVol;
                                }

                                // Sumar al output general
                                out[f * 2]     += leftSample;
                                out[f * 2 + 1] += rightSample;

                                // --- CÁLCULO DE PICO PARA EL VU ---
                                float monoPeak = (std::abs(leftSample) + std::abs(rightSample)) * 0.5f;
                                if (monoPeak > trackMax) trackMax = monoPeak;
                            }
                        }
                    }
                }
            }

            // --- ACTUALIZACIÓN DE PEAKLEVEL CON DECAIMIENTO ---
            // Si el nuevo pico es mayor, sube instantáneamente. 
            // Si es menor, baja suavemente (factor 0.92f)
            if (trackMax >= track->peakLevel) {
                track->peakLevel = trackMax;
            } else {
                track->peakLevel *= 0.92f; 
            }
        }

        // APLICAR VOLUMEN MAESTRO Y ANALIZADOR
        float master = engine->masterVolume;
        for (unsigned int i = 0; i < framesPerBuffer; i++) {
            out[i * 2] *= master;
            out[i * 2 + 1] *= master;

            if (engine->analyzer) {
                float monoSample = (out[i * 2] + out[i * 2 + 1]) * 0.5f;
                engine->analyzer->pushSample(monoSample);
            }
        }

        engine->transport->currentSamplePosition.store(currentPos + framesPerBuffer);
        return paContinue;
    }
};

#endif