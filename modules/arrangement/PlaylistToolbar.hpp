#ifndef PLAYLIST_TOOLBAR_HPP
#define PLAYLIST_TOOLBAR_HPP

#include <imgui.h>
#include "../../ui/UIUtils.hpp"

// Ajustamos el struct para que reciba las referencias correctas
struct PlaylistState {
    PlaylistTool& tool;
    int& snapIndex;
    bool& maximized;
};

inline void DrawPlaylistToolbar(ImVec2 window_pos, ImVec2 window_size, float toolbar_h, float titlebar_h, PlaylistState state) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    float fixed_toolbar_y = window_pos.y + titlebar_h;

    // --- 1. FONDO DE LA BARRA ---
    draw_list->AddRectFilled(
        ImVec2(window_pos.x, fixed_toolbar_y), 
        ImVec2(window_pos.x + window_size.x, fixed_toolbar_y + toolbar_h), 
        ImColor(25, 25, 25, 255) // Un poco más oscuro para que resalte el timeline
    );
    draw_list->AddLine(
        ImVec2(window_pos.x, fixed_toolbar_y + toolbar_h),
        ImVec2(window_pos.x + window_size.x, fixed_toolbar_y + toolbar_h),
        ImColor(45, 45, 45, 255)
    );

    // --- 2. POSICIONAMIENTO DE WIDGETS ---
    float widgets_y = fixed_toolbar_y + 7.5f;
    ImGui::SetCursorScreenPos(ImVec2(window_pos.x + 10.0f, widgets_y));

    // Helper para botones de herramienta
    auto ToolButton = [&](const char* id, PlaylistTool toolType, const char* hint) {
        bool active = (state.tool == toolType);
        ImVec2 p = ImGui::GetCursorScreenPos();
        ImGui::PushID(id);
        
        // Estilo visual según estado activo
        ImGui::PushStyleColor(ImGuiCol_Button, active ? ImVec4(0.18f, 0.38f, 0.65f, 1.0f) : ImVec4(0.15f, 0.15f, 0.15f, 0.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.25f, 0.25f, 0.25f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.30f, 0.50f, 0.80f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4.0f);
        
        if (ImGui::Button("##tool", ImVec2(36, 30))) {
            state.tool = toolType;
        }
        
        // El icono se dibuja encima
        UI::DrawToolIcon(ImVec2(p.x + 10, p.y + 7), toolType, 16, active ? ImColor(255, 255, 255) : ImColor(180, 180, 180));
        
        if (ImGui::IsItemHovered()) {
            ImGui::BeginTooltip();
            ImGui::Text("%s", hint);
            ImGui::EndTooltip();
        }
        
        ImGui::PopStyleVar();
        ImGui::PopStyleColor(3);
        ImGui::PopID();
        ImGui::SameLine(0, 4.0f);
    };

    // Herramientas principales
    ToolButton("btn_sel", TOOL_SELECT, "Seleccionar (S)");
    ToolButton("btn_add", TOOL_ADD,    "Lápiz: Pintar (L) / Borrar (R)"); // Clarificamos la función dual
    ToolButton("btn_era", TOOL_ERASE,  "Borrador (D)");
    ToolButton("btn_cut", TOOL_CUT,    "Cuchilla (C)");
    ToolButton("btn_mut", TOOL_MUTE,   "Mute (M)");
    
    // --- 3. SNAP SELECTOR ---
    ImGui::SameLine(0, 20.0f);
    
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 5.0f);
    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), "Snap:");
    ImGui::SameLine(0, 8.0f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() - 5.0f); // Reajuste para alinear con el texto

    const char* snapNamesLocal[] = { "1 Bar", "1/2 Bar", "1/4 Bar", "1/8 Bar" };
    
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 3.0f);
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.12f, 0.12f, 0.12f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.25f, 0.25f, 0.25f, 1.0f));
    ImGui::PushItemWidth(100);
    
    if (ImGui::BeginCombo("##SnapPl", snapNamesLocal[state.snapIndex], ImGuiComboFlags_HeightRegular)) {
        for (int n = 0; n < 4; n++) {
            bool is_selected = (state.snapIndex == n);
            if (ImGui::Selectable(snapNamesLocal[n], is_selected)) {
                state.snapIndex = n;
            }
            if (is_selected) ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }
    
    ImGui::PopItemWidth();
    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar();

    // --- 4. BOTÓN MAXIMIZAR (DERECHA) ---
    float max_btn_x = window_pos.x + window_size.x - 45.0f;
    ImGui::SetCursorScreenPos(ImVec2(max_btn_x, widgets_y + 1.0f));
    
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0,0,0,0));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1,1,1,0.05f));
    if (ImGui::Button("##MaxToggle", ImVec2(32, 32))) {
        state.maximized = !state.maximized;
    }
    ImGui::PopStyleColor(2);
    
    // Icono dinámico según el estado
    UI::DrawMaximizeIcon(ImVec2(max_btn_x + 10, widgets_y + 11.0f), 12, state.maximized ? ImColor(100, 180, 255) : ImColor(160, 160, 160));
}

#endif