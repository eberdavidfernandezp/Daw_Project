#ifndef TRACK_DATA_HPP
#define TRACK_DATA_HPP

#include <imgui.h>
#include <cstdio>
#include <string>
#include <vector>
#include <cstring>

struct AudioClip
{
    std::string name;
    std::string filePath; 
    
    float *data = nullptr; 
    long long frames = 0;   
    int channels = 0;       
    int sampleRate = 0;     
    
    long long position;     
    bool selected = false;
    bool isMuted = false;
    bool isLoaded = false;

    void Release() {
        if (data) {
            delete[] data;
            data = nullptr;
        }
        isLoaded = false;
    }
};

struct TrackData
{
    char name[64];
    char groupName[64];
    ImVec4 color;
    bool colorAuto;
    
    float volume = 1.0f;    
    float pan = 0.0f;       
    bool muted = false;
    bool solo = false;
    
    // --- PARÁMETROS DE REJILLA ---
    float height = 80.0f; 

    // --- NUEVO: NIVEL DE AUDIO PARA VU METER ---
    // Este valor debe ser actualizado en el callback de audio (0.0f a 1.0f)
    float peakLevel = 0.0f; 

    TrackData(const char *n)
    {
        strncpy(name, n, sizeof(name));
        name[sizeof(name) - 1] = '\0';
        memset(groupName, 0, sizeof(groupName));
        
        color = ImVec4(0.3f, 0.3f, 0.3f, 0.6f);
        colorAuto = true;
        
        // Inicialización de parámetros
        height = 80.0f; 
        peakLevel = 0.0f; // Aseguramos que empiece en silencio
    }

    std::vector<AudioClip> clips;
};

#endif