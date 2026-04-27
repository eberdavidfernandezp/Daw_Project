#ifndef CHANNEL_RACK_VIEW_HPP
#define CHANNEL_RACK_VIEW_HPP

#include <imgui.h>
#include <vector>
#include "../modules/sequencer/ChannelData.hpp"
#include "../core/Transport.hpp"

inline void DrawChannelRack(bool* open, std::vector<ChannelData*>& channels, Transport& transport) {
    if (!*open) return;

    ImGui::SetNextWindowSize(ImVec2(700, 400), ImGuiCond_FirstUseEver);
    
    // Estilo oscuro FL
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.12f, 0.12f, 0.12f, 1.0f));

    if (ImGui::Begin("Channel Rack", open)) {
        
        // --- CABECERA ---
        if (ImGui::Button("+ Add Channel")) {
            int currentSteps = channels.empty() ? 16 : (int)channels[0]->steps.size();
            channels.push_back(new ChannelData("Sampler", currentSteps));
        }
        
        ImGui::SameLine();
        ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
        ImGui::SameLine();

        // CONTROL DE STEPS (Aumentar/Disminuir)
        ImGui::Text("Steps:");
        ImGui::SameLine();
        
        if (ImGui::ArrowButton("##step_dec", ImGuiDir_Left)) {
            for (auto& ch : channels) {
                if (ch->steps.size() > 4) {
                    ch->steps.resize(ch->steps.size() - 4);
                }
            }
        }
        
        ImGui::SameLine();
        int totalSteps = channels.empty() ? 16 : (int)channels[0]->steps.size();
        ImGui::Text("%d", totalSteps);
        
        ImGui::SameLine();
        if (ImGui::ArrowButton("##step_inc", ImGuiDir_Right)) {
            for (auto& ch : channels) {
                ch->steps.resize(ch->steps.size() + 4, false);
            }
        }

        ImGui::Separator();

        // --- LISTA DE CANALES ---
        ImGui::BeginChild("RackScroll", ImVec2(0, 0), false, ImGuiWindowFlags_HorizontalScrollbar);

        for (int i = 0; i < (int)channels.size(); i++) {
            ImGui::PushID(i);
            
            // LED y Nombre
            ImGui::ColorButton("##led", ImVec4(0.1f, 0.4f, 0.1f, 1.0f), ImGuiColorEditFlags_NoTooltip, ImVec2(12, 25));
            ImGui::SameLine();
            if (ImGui::Button(channels[i]->name, ImVec2(110, 25))) { /* Config */ }
            
            ImGui::SameLine(0, 10);

            // Dibujar Steps
            for (int s = 0; s < (int)channels[i]->steps.size(); s++) {
                ImGui::PushID(s);
                
                bool isDark = (s / 4) % 2 == 1;
                ImVec4 color = channels[i]->steps[s] ? ImVec4(1.0f, 0.6f, 0.2f, 1.0f) : 
                               (isDark ? ImVec4(0.2f, 0.2f, 0.2f, 1.0f) : ImVec4(0.35f, 0.35f, 0.35f, 1.0f));

                ImGui::PushStyleColor(ImGuiCol_Button, color);
                if (ImGui::Button("##s", ImVec2(18, 25))) {
                    channels[i]->steps[s] = !channels[i]->steps[s];
                }

                // Luz de Playback
                int currentStep = (int)(transport.currentSamplePosition.load() / 5512) % (int)channels[i]->steps.size();
                if (transport.isPlaying.load() && currentStep == s) {
                    ImGui::GetWindowDrawList()->AddRectFilled(
                        ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), 
                        IM_COL32(255, 255, 255, 120)
                    );
                }

                ImGui::PopStyleColor();
                if (s < (int)channels[i]->steps.size() - 1) ImGui::SameLine(0, 2);
                ImGui::PopID();
            }

            ImGui::PopID();
        }
        ImGui::EndChild();
    }
    ImGui::End();
    ImGui::PopStyleColor();
}

#endif 