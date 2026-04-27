#ifndef EDITOR_WINDOW_HPP
#define EDITOR_WINDOW_HPP

#include "../lib/imgui/imgui.h"
#include "../modules/mixer/Mixer.hpp"
#include "../core/Transport.hpp"

class EditorWindow {    
public:
    static void draw(Mixer& mixer, Transport& transport) {
        // 1. Ventana del Mezclador
        ImGui::Begin("Mixer de MiDAW");
        
        for (int i = 0; i < 4; ++i) { // Dibujamos los primeros 4 canales
            ImGui::PushID(i);
            MixerChannel& chan = mixer.getChannel(i);
            
            // Slider Vertical para el Volumen
            if (ImGui::VSliderFloat("##vol", ImVec2(40, 150), &chan.volume, 0.0f, 1.0f, "%.2f")) {
                // Aquí podrías disparar eventos si quisieras
            }
            
            ImGui::Text("Ch %d", i + 1);
            ImGui::Checkbox("Mute", &chan.mute);
            
            ImGui::SameLine();
            ImGui::PopID();
        }
        
        ImGui::End();

        // 2. Ventana de Transporte
        ImGui::Begin("Transporte");
        if (ImGui::Button(transport.getSamplePos() > 0 ? "Stop" : "Play")) {
            transport.togglePlay();
        }
        ImGui::SameLine();
        ImGui::Text("Beat: %.2f", transport.getPositionInBeats());
        ImGui::End();
    }
};

#endif