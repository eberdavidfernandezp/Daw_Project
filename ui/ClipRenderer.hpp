#ifndef CLIP_RENDERER_HPP
#define CLIP_RENDERER_HPP

#include <imgui.h>
#include <string>
#include <vector>
#include <algorithm>
#include "../modules/arrangement/TrackData.hpp"

// Dibuja la forma de onda densa (Estilo Logic)
inline void DrawWaveform(ImDrawList* draw_list, const AudioClip& clip, ImVec2 c_min, ImVec2 c_max, bool muted) {
    if (!clip.data || clip.frames <= 0) return;

    float width = c_max.x - c_min.x;
    float height = c_max.y - c_min.y;
    float mid_y = c_min.y + height * 0.5f;

    ImU32 waveColor = muted ? IM_COL32(160, 160, 160, 70) : IM_COL32(255, 255, 255, 180);
    ImU32 phaseLineColor = IM_COL32(255, 255, 255, 30);

    float samplesPerPixel = (float)clip.frames / width;
    int pixelStep = (samplesPerPixel > 150.0f) ? 2 : 1;

    for (int x = 0; x < (int)width; x += pixelStep) {
        int sampleIdx = (int)(x * samplesPerPixel);
        if (sampleIdx >= clip.frames) break;

        float leftSample = clip.data[sampleIdx * clip.channels];
        float l_y = mid_y - (leftSample * (height * 0.44f));
        float rightSample = (clip.channels == 2) ? clip.data[sampleIdx * clip.channels + 1] : leftSample;
        float r_y = mid_y + (rightSample * (height * 0.44f));

        draw_list->AddLine(ImVec2(c_min.x + x, mid_y), ImVec2(c_min.x + x, l_y), waveColor, 1.0f);
        draw_list->AddLine(ImVec2(c_min.x + x, mid_y), ImVec2(c_min.x + x, r_y), waveColor, 1.0f);
    }
    draw_list->AddLine(ImVec2(c_min.x, mid_y), ImVec2(c_max.x, mid_y), phaseLineColor);
}

// Renderiza el cuerpo del clip con fondo #052326
inline bool RenderAndHandleClip(ImDrawList* draw, AudioClip& clip, ImVec2 c_min, ImVec2 c_max, bool trackMuted) {
    bool deleted = false;
    float rounding = 4.0f;

    // Color base #052326 solicitado
    ImVec4 baseColor4 = ImVec4(0.02f, 0.137f, 0.149f, 1.0f); 
    if (trackMuted) {
        baseColor4.x *= 0.5f; baseColor4.y *= 0.5f; baseColor4.z *= 0.5f; baseColor4.w = 0.6f;
    }

    ImColor solidColor = clip.selected ? 
        ImColor(baseColor4.x + 0.1f, baseColor4.y + 0.1f, baseColor4.z + 0.1f, 1.0f) : 
        ImColor(baseColor4);

    // Fondo y borde
    draw->AddRectFilled(c_min, c_max, solidColor, rounding);
    draw->AddRect(c_min, c_max, ImColor(1.0f, 1.0f, 1.0f, 0.15f), rounding, 0, 1.0f);

    // Contenido (Onda y Texto)
    draw->PushClipRect(c_min, c_max, true);
    DrawWaveform(draw, clip, c_min, c_max, trackMuted);
    
    // Texto con sombra para nitidez
    draw->AddText(ImVec2(c_min.x + 7, c_min.y + 6), IM_COL32(0, 0, 0, 150), clip.name.c_str());
    draw->AddText(ImVec2(c_min.x + 6, c_min.y + 5), IM_COL32(255, 255, 255, 230), clip.name.c_str());
    draw->PopClipRect();

    if (ImGui::IsMouseHoveringRect(c_min, c_max) && ImGui::IsMouseDown(1)) deleted = true;

    return deleted;
}

#endif