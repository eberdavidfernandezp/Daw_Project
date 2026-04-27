#ifndef PICKER_ITEM_HPP
#define PICKER_ITEM_HPP

#include <string>
#include <vector>
#include <imgui.h>
#include "TrackData.hpp" // Necesario para la estructura AudioClip

enum class PickerType { Audio, Pattern, Automation };

struct PickerItem {
    std::string name;
    std::string path; 
    PickerType type;
    ImVec4 color;     
    bool selected = false;

    // --- NUEVO: Data de audio real ---
    // Si el tipo es Audio, aquí guardaremos los samples cargados
    AudioClip audioData; 
    bool isLoaded = false;

    PickerItem(std::string n, PickerType t, ImVec4 c, std::string p = "") 
        : name(n), type(t), color(c), path(p) {
            audioData.name = n;
            audioData.frames = 0;
            audioData.data = nullptr;
        }

    // Limpieza de memoria si el item se destruye
    void FreeData() {
        if (audioData.data) {
            delete[] audioData.data;
            audioData.data = nullptr;
        }
        isLoaded = false;
    }
};

#endif