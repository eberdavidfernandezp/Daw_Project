#ifndef AUDIO_LOADER_HPP
#define AUDIO_LOADER_HPP

#define DR_WAV_IMPLEMENTATION
#include "../../dr_wav.h" 

#define DR_MP3_IMPLEMENTATION
#include "../../dr_mp3.h"

#include "TrackData.hpp"
#include <iostream>
#include <string>
#include <algorithm>

namespace AudioLoader {
    
    inline bool HasExtension(const std::string& path, const std::string& ext) {
        if (path.length() < ext.length()) return false;
        std::string suffix = path.substr(path.length() - ext.length());
        std::transform(suffix.begin(), suffix.end(), suffix.begin(), ::tolower);
        return suffix == ext;
    }

    inline bool LoadFileToClip(const std::string& path, AudioClip& clip) {
        float* pSampleData = nullptr;
        unsigned int channels = 0;
        unsigned int sampleRate = 0;
        long long totalFrames = 0;

        if (HasExtension(path, ".wav")) {
            drwav_uint64 f;
            pSampleData = drwav_open_file_and_read_pcm_frames_f32(path.c_str(), &channels, &sampleRate, &f, NULL);
            totalFrames = (long long)f;
        } 
        else if (HasExtension(path, ".mp3")) {
            drmp3_config config; // Estructura para recibir los datos del MP3
            drmp3_uint64 f;
            
            pSampleData = drmp3_open_file_and_read_pcm_frames_f32(path.c_str(), &config, &f, NULL);
            
            if (pSampleData) {
                channels = config.channels;
                sampleRate = config.sampleRate;
                totalFrames = (long long)f;
            }
        }

        if (!pSampleData) {
            std::cerr << "[AudioLoader] Error cargando: " << path << std::endl;
            return false;
        }

        clip.filePath = path;
        clip.data = pSampleData;
        clip.frames = totalFrames;
        clip.channels = (int)channels;
        clip.sampleRate = (int)sampleRate;
        clip.isLoaded = true;
        
        size_t lastSlash = path.find_last_of("/\\");
        clip.name = (lastSlash == std::string::npos) ? path : path.substr(lastSlash + 1);

        return true;
    }
}
#endif