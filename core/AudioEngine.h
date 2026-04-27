#ifndef AUDIO_ENGINE_HPP
#define AUDIO_ENGINE_HPP

#include <portaudio.h>
#include <vector>
#include <cmath>
#include <algorithm>
#include "Transport.hpp"
#include "../modules/arrangement/TrackData.hpp"

class AudioEngine {
public:
    AudioEngine() : stream(nullptr), transport(nullptr), tracks(nullptr), globalPitch(1.0f) {}

    // ... (Init, Start, Stop se mantienen igual)

    float globalPitch = 1.0f; 

    // Función de procesamiento principal (Callback de PortAudio)
    static int AudioCallback(const void* inputBuffer, void* outputBuffer,
                             unsigned long framesPerBuffer,
                             const PaStreamCallbackTimeInfo* timeInfo,
                             PaStreamCallbackFlags statusFlags, void* userData) 
    {
        AudioEngine* engine = (AudioEngine*)userData;
        float* out = (float*)outputBuffer;
        std::fill(out, out + (framesPerBuffer * 2), 0.0f);

        if (!engine->transport || !engine->transport->isPlaying.load() || !engine->tracks) {
            return paContinue;
        }

        // 1. OBTENER VALORES ACTUALES DEL TRANSPORT
        long long currentPos = engine->transport->currentSamplePosition.load();
        float bpm = engine->transport->bpm.load();
        float pScale = engine->globalPitch;
        
        // 2. LÓGICA DE PROCESAMIENTO POR TRACK
        for (auto* track : *engine->tracks) {
            if (track->mute) continue;

            for (auto& clip : track->clips) {
                if (!clip.isLoaded) continue;

                // El clipStart y clipEnd ahora deben considerar el BPM si quieres "Time Stretching"
                // Pero lo estándar es que el inicio sea fijo en samples:
                long long clipStart = clip.position; 
                long long clipEnd = clipStart + (long long)(clip.frames / pScale);

                for (unsigned int f = 0; f < framesPerBuffer; f++) {
                    long long absoluteFrame = currentPos + f;

                    if (absoluteFrame >= clipStart && absoluteFrame < clipEnd) {
                        // CÁLCULO DE LECTURA (PITCH)
                        double readPos = (double)(absoluteFrame - clipStart) * pScale;
                        long long idx = (long long)readPos;

                        if (idx < clip.frames - 1) {
                            float sL = (clip.channels == 2) ? clip.data[idx * 2] : clip.data[idx];
                            float sR = (clip.channels == 2) ? clip.data[idx * 2 + 1] : clip.data[idx];

                            out[f * 2]     += sL * track->volume;
                            out[f * 2 + 1] += sR * track->volume;
                        }
                    }
                }
            }
        }

        // 3. AVANCE DEL TRANSPORTE (Aquí es donde el Tempo hace su magia)
        // El avance es constante en samples, pero la UI usará el BPM para dibujar el cursor
        engine->transport->currentSamplePosition.store(currentPos + framesPerBuffer);
        
        return paContinue;
    }

private:
    PaStream* stream;
    Transport* transport;
    std::vector<TrackData*>* tracks;
};

#endif