#ifndef MIXER_VIEW_HPP
#define MIXER_VIEW_HPP

#include <imgui.h>
#include <imgui_internal.h>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <cstdio>
#include "../modules/mixer/MixerChannel.hpp"
#include "UIUtils.hpp" 

static bool isMixerMaximized = false;

inline void DrawLevelMeter(float peak, float width, float height) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 pos = ImGui::GetCursorScreenPos();
    draw_list->AddRectFilled(pos, ImVec2(pos.x + width, pos.y + height), IM_COL32(10, 10, 10, 255));
    
    float visual_level = (peak > 1.2f) ? 1.2f : peak;
    float fill_height = (visual_level / 1.2f) * height;
    
    ImU32 color = IM_COL32(40, 255, 40, 255); 
    if (peak > 0.7f) color = IM_COL32(255, 255, 40, 255);
    if (peak > 1.0f) color = IM_COL32(255, 40, 40, 255);

    draw_list->AddRectFilled(ImVec2(pos.x, pos.y + height - fill_height), ImVec2(pos.x + width, pos.y + height), color);
    ImGui::Dummy(ImVec2(width, height));
}

inline void DrawMixer(bool* open, MixerChannel& master, std::vector<MixerChannel>& channels) {
    if (!*open) return;

    int stylesPushed = 0;
    if (isMixerMaximized) {
        ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        stylesPushed = 2;
    }

    ImGuiWindowFlags window_flags = ImGuiWindowFlags_None;
    if (isMixerMaximized) {
        window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;
    }

    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.07f, 0.07f, 0.07f, 1.00f));
    
    if (ImGui::Begin("Mixer", open, window_flags)) {
        ImVec2 window_pos = ImGui::GetWindowPos();
        ImVec2 window_size = ImGui::GetWindowSize();
        ImDrawList* draw_list = ImGui::GetWindowDrawList();

        // --- 1. BARRA DE HERRAMIENTAS / CABECERA ---
        float toolbar_h = 45.0f;
        
        if (isMixerMaximized) {
            draw_list->AddRectFilled(window_pos, ImVec2(window_pos.x + window_size.x, window_pos.y + toolbar_h), ImColor(30, 30, 30));
            draw_list->AddLine(ImVec2(window_pos.x, window_pos.y + toolbar_h), ImVec2(window_pos.x + window_size.x, window_pos.y + toolbar_h), ImColor(60, 60, 60));
            draw_list->AddText(ImVec2(window_pos.x + 15, window_pos.y + 15), ImColor(180, 180, 180), "MIXER ENGINE");
        }
        
        // --- 2. BOTÓN DE MAXIMIZAR (POSICIÓN FIJA RELATIVA) ---
        float btn_size = 22.0f;
        // Si está maximizado, lo ponemos en la barra personalizada. 
        // Si no, lo bajamos un poco para que no choque con el botón de cerrar de ImGui.
        float offset_y = isMixerMaximized ? 12.0f : 30.0f; 
        ImVec2 btn_pos = ImVec2(window_pos.x + window_size.x - btn_size - 12, window_pos.y + offset_y);
        
        ImGui::SetCursorScreenPos(btn_pos);
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0,0,0,0));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1,1,1,0.1f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(1,1,1,0.2f));
        
        if (ImGui::Button("##MaxBtn", ImVec2(btn_size, btn_size))) {
            isMixerMaximized = !isMixerMaximized;
        }
        ImGui::PopStyleColor(3);
        
        // Dibujamos el icono procedural
        UI::DrawMaximizeIcon(ImVec2(btn_pos.x + 5, btn_pos.y + 5), 12, ImColor(220, 220, 220));

        // --- 3. ESPACIADO DE CONTENIDO ---
        // Ajustamos el inicio del contenido para que siempre esté debajo del botón
        float content_start_y = isMixerMaximized ? toolbar_h + 10.0f : 55.0f;
        ImGui::SetCursorPosY(content_start_y);

        ImVec2 avail = ImGui::GetContentRegionAvail();
        float final_h = avail.y - 15.0f; 

        const float channel_width = 90.0f;
        const float slot_h = 18.0f; 
        ImGuiWindowFlags child_flags = ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;

        // --- MASTER ---
        ImGui::BeginGroup();
        ImGui::Indent(5);
        ImGui::TextDisabled(" MASTER");
        if (ImGui::BeginChild("MasterChild", ImVec2(channel_width, final_h), true, child_flags)) {
            float fader_h = ImGui::GetWindowHeight() - 260.0f;
            if (fader_h < 100.0f) fader_h = 100.0f;

            ImGui::SetCursorPosX(15); 
            ImGui::VSliderFloat("##master_vol", ImVec2(28, fader_h), &master.volume, 0.0f, 1.5f, "");
            ImGui::SameLine();
            DrawLevelMeter(master.peakLevel, 10.0f, fader_h);

            ImGui::Separator();
            ImGui::TextDisabled(" FX");
            
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 1));
            for (int p = 0; p < 8; p++) {
                ImGui::PushID(p);
                ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(40, 50, 60, 255));
                ImGui::Button(master.pluginSlots[p], ImVec2(channel_width - 15, slot_h));
                ImGui::PopStyleColor();
                ImGui::PopID();
            }
            ImGui::PopStyleVar();
            
            ImGui::SetCursorPosY(ImGui::GetWindowHeight() - 25);
            ImGui::Separator();
            ImGui::Text(" MASTER");
        }
        ImGui::EndChild();
        ImGui::EndGroup();

        ImGui::SameLine();
        ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
        ImGui::SameLine();

        // --- CANALES DE MEZCLA ---
        if (ImGui::BeginChild("ScrollArea", ImVec2(0, final_h), false, ImGuiWindowFlags_HorizontalScrollbar)) {
            for (int i = 0; i < (int)channels.size(); i++) {
                ImGui::PushID(i);
                ImGui::BeginGroup();
                ImGui::TextDisabled("  %02d", i + 1);
                
                if (ImGui::BeginChild("TrackChild", ImVec2(channel_width, -1), true, child_flags)) {
                    
                    char pan_label[16];
                    if (std::abs(channels[i].pan) < 0.05f) sprintf(pan_label, "C");
                    else (channels[i].pan < 0) ? sprintf(pan_label, "L%.0f", std::abs(channels[i].pan)*100) : sprintf(pan_label, "R%.0f", channels[i].pan*100);

                    ImGui::SetNextItemWidth(channel_width - 20);
                    ImGui::SliderFloat("##p", &channels[i].pan, -1.0f, 1.0f, pan_label);

                    float track_fader_h = ImGui::GetWindowHeight() - 280.0f;
                    if (track_fader_h < 100.0f) track_fader_h = 100.0f;

                    ImGui::SetCursorPosX(15);
                    ImGui::VSliderFloat("##v", ImVec2(28, track_fader_h), &channels[i].volume, 0.0f, 1.5f, "");
                    ImGui::SameLine();
                    DrawLevelMeter(channels[i].peakLevel, 8.0f, track_fader_h);

                    float bw = (channel_width - 22) / 2.0f;
                    ImGui::PushStyleColor(ImGuiCol_Button, channels[i].mute ? IM_COL32(200, 40, 40, 255) : IM_COL32(50, 50, 50, 255));
                    if (ImGui::Button("M", ImVec2(bw, 18))) channels[i].mute = !channels[i].mute;
                    ImGui::PopStyleColor();
                    ImGui::SameLine();
                    ImGui::PushStyleColor(ImGuiCol_Button, channels[i].solo ? IM_COL32(200, 200, 40, 255) : IM_COL32(50, 50, 50, 255));
                    if (ImGui::Button("S", ImVec2(bw, 18))) channels[i].solo = !channels[i].solo;
                    ImGui::PopStyleColor();

                    ImGui::Separator();
                    
                    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 1));
                    for (int p = 0; p < 8; p++) {
                        ImGui::PushID(p);
                        ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(45, 45, 48, 255));
                        ImGui::SetWindowFontScale(0.85f);
                        if (ImGui::Button(channels[i].pluginSlots[p], ImVec2(channel_width - 15, slot_h))) {
                            ImGui::OpenPopup("PluginSelector");
                        }
                        if (ImGui::BeginPopup("PluginSelector")) {
                            if (ImGui::Selectable("Compressor")) strncpy(channels[i].pluginSlots[p], "Comp", 32);
                            if (ImGui::Selectable("Equalizer")) strncpy(channels[i].pluginSlots[p], "EQ", 32);
                            if (ImGui::Selectable("Reverb")) strncpy(channels[i].pluginSlots[p], "Verb", 32);
                            if (ImGui::Selectable("Empty")) strncpy(channels[i].pluginSlots[p], "-", 32);
                            ImGui::EndPopup();
                        }
                        ImGui::SetWindowFontScale(1.0f);
                        ImGui::PopStyleColor();
                        ImGui::PopID();
                    }
                    ImGui::PopStyleVar();

                    ImGui::SetCursorPosY(ImGui::GetWindowHeight() - 25);
                    ImGui::Separator();
                    ImGui::Text(" %s", channels[i].name);
                }
                ImGui::EndChild();
                ImGui::EndGroup();
                ImGui::PopID();
                ImGui::SameLine();
            }
        }
        ImGui::EndChild();
    }
    
    ImGui::End();
    ImGui::PopStyleColor();

    if (stylesPushed > 0) ImGui::PopStyleVar(stylesPushed);
}

#endif