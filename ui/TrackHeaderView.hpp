#ifndef TRACK_HEADER_VIEW_HPP
#define TRACK_HEADER_VIEW_HPP

#include <imgui.h>
#include "../modules/arrangement/TrackData.hpp"
#include "UIUtils.hpp"

inline void DrawTrackHeaderItem(TrackData* track, int idx, ImVec2 pos, float width)
{
    ImDrawList* draw = ImGui::GetWindowDrawList();
    ImGuiIO& io = ImGui::GetIO();
    float h = track->height;
    
    ImVec2 h_min = pos;
    ImVec2 h_max(pos.x + width, pos.y + h);

    // 1. FONDO
    draw->AddRectFilled(h_min, h_max, ImColor(35, 35, 35, 255));
    draw->AddRect(h_min, h_max, ImColor(55, 55, 55, 255));

    // 2. INTERACCIÓN MANUAL (Sin InvisibleButton para evitar conflictos de clicks)
    if (ImGui::IsMouseHoveringRect(h_min, h_max)) 
    {
        float rel_x = io.MousePos.x - h_min.x;

        if (rel_x < 35.0f) { // ZONA LED
            if (ImGui::IsMouseClicked(0)) track->muted = !track->muted;
            if (ImGui::IsMouseClicked(1)) track->muted = false; // Solo
        } 
        else { // ZONA NOMBRE
            if (ImGui::IsMouseClicked(1)) ImGui::OpenPopup("TrackConfigMenu");
        }
    }

    // 3. POPUP DE CONFIGURACIÓN
    if (ImGui::BeginPopup("TrackConfigMenu")) {
        ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "Track Settings");
        ImGui::Separator();
        ImGui::InputText("##rename", track->name, 64);
        if (ImGui::ColorEdit4("##color", (float*)&track->color, ImGuiColorEditFlags_NoInputs)) {
            track->colorAuto = false;
        }
        ImGui::EndPopup();
    }

    // 4. RENDER VISUAL
    ImVec2 led_center(h_min.x + 15, h_min.y + (h * 0.5f));
    UI::DrawMuteLED(led_center, !track->muted);

    ImU32 txtCol = track->muted ? IM_COL32(140, 140, 140, 255) : IM_COL32_WHITE;
    draw->AddText(ImVec2(h_min.x + 40, h_min.y + (h * 0.5f) - 8), txtCol, track->name);

    // --- VU METER ACTIVO ---
    float meter_w = 4.0f;
    float meter_padding = 5.0f;
    ImVec2 v_min(h_max.x - meter_w - 3, h_min.y + meter_padding);
    ImVec2 v_max(h_max.x - 3, h_max.y - meter_padding);

    // Fondo del canal
    draw->AddRectFilled(v_min, v_max, ImColor(15, 15, 15, 255));

    if (!track->muted) {
        // Calculamos la altura basada en el peakLevel (asumiendo 0.0 a 1.0)
        float level = std::clamp(track->peakLevel, 0.0f, 1.0f);
        float total_h = v_max.y - v_min.y;
        float bar_h = total_h * level;

        ImVec2 bar_min(v_min.x, v_max.y - bar_h);
        
        // Color dinámico: Verde -> Amarillo -> Rojo
        ImColor meter_color = ImColor(60, 255, 60, 255);
        if (level > 0.7f) meter_color = ImColor(255, 255, 60, 255);
        if (level > 0.9f) meter_color = ImColor(255, 60, 60, 255);

        draw->AddRectFilled(bar_min, v_max, meter_color);
    }
}

#endif