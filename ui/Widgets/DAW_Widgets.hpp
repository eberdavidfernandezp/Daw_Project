#ifndef DAW_WIDGETS_HPP
#define DAW_WIDGETS_HPP

#include <imgui.h>

// 1. Asegúrate de que NO haya un ";" después de los paréntesis ()
// 2. Asegúrate de abrir la llave "{" justo después
inline void SetupAbletonStyle() 
{
    ImGuiStyle &style = ImGui::GetStyle();

    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
    style.Colors[ImGuiCol_Header] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
    style.Colors[ImGuiCol_FrameBg] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
    style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.30f, 0.30f, 0.30f, 1.00f);
    style.Colors[ImGuiCol_Button] = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
    style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.80f, 0.50f, 0.20f, 1.00f); 
    style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.60f, 0.60f, 0.60f, 1.00f);
    style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.80f, 0.50f, 0.20f, 1.00f);

    style.WindowRounding = 4.0f;
    style.FrameRounding = 2.0f;
    style.ItemSpacing = ImVec2(8, 8);
} // Asegúrate de cerrar la llave aquí

#endif