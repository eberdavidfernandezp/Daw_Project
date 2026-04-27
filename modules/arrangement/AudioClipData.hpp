#ifndef AUDIO_CLIP_DATA_HPP
#define AUDIO_CLIP_DATA_HPP

#include <string>
#include <vector>
#include <iostream>

// Estructura para almacenar la información física del audio en memoria
struct AudioClipData {
    std::string filePath;
    std::vector<float> samples; // Datos de audio normalizados (-1.0f a 1.0f)
    int channels = 0;
    int sampleRate = 0;
    long long totalFrames = 0;

    // Estado del clip en la Playlist
    std::string name;
    long long timelinePosition = 0; // Posición en samples dentro del proyecto
    bool selected = false;
    bool isLoaded = false;

    AudioClipData() = default;

    // Constructor rápido para inicializar un clip
    AudioClipData(std::string n, long long pos) : name(n), timelinePosition(pos) {}

    // Método para obtener un sample específico de forma segura
    // Útil para el motor de audio (Mixing)
    float GetSample(long long frame, int channel) const {
        if (!isLoaded || samples.empty()) return 0.0f;
        
        size_t index = (frame * channels) + (channel % channels);
        if (index < samples.size()) {
            return samples[index];
        }
        return 0.0f;
    }

    // Retorna la duración en segundos
    float GetDuration() const {
        if (sampleRate == 0) return 0.0f;
        return (float)totalFrames / (float)sampleRate;
    }
};

#endif