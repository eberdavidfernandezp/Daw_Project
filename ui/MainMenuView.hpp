#ifndef MAIN_MENU_VIEW_HPP
#define MAIN_MENU_VIEW_HPP

#include <imgui.h>
#include <imgui_internal.h>
#include <vector>
#include "../core/Transport.hpp"
#include "UIUtils.hpp"
#include <cmath>
#include <cstdio>
#include <algorithm>

namespace UI
{
    // --- MASTER VOLUME KNOB ---
    inline bool MasterVolKnob(const char* label, float* value, float v_min, float v_max)
    {
        ImGuiIO& io = ImGui::GetIO();
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        ImGuiID id = window->GetID(label);
        
        float radius = 18.0f; 
        ImVec2 pos = ImGui::GetCursorScreenPos();
        ImVec2 center = ImVec2(pos.x + radius, pos.y + radius);
        ImRect bb(pos, ImVec2(pos.x + radius * 2, pos.y + radius * 2));
        
        ImGui::ItemSize(bb);
        if (!ImGui::ItemAdd(bb, id)) return false;

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);

        if (hovered && ImGui::IsMouseDoubleClicked(0)) {
            *value = 1.0f;
            return true;
        }

        if (held)
            *value -= io.MouseDelta.y * ((v_max - v_min) / 150.0f);

        *value = std::clamp(*value, v_min, v_max);

        if (hovered)
            ImGui::SetTooltip("Master Vol: %.0f%%", *value * 100.0f);

        float t = (*value - v_min) / (v_max - v_min);
        float angle = 3.141592f * 0.75f + (3.141592f * 1.5f) * t;

        window->DrawList->AddCircleFilled(center, radius, IM_COL32(30, 32, 38, 255), 32); 
        window->DrawList->AddCircle(center, radius, IM_COL32(100, 100, 110, 255), 32, 1.5f); 
        
        ImVec2 indicator(center.x + cosf(angle) * (radius - 4), center.y + sinf(angle) * (radius - 4));
        window->DrawList->AddLine(center, indicator, IM_COL32(255, 165, 0, 255), 3.5f);
        
        return held;
    }

    // --- PITCH KNOB ---
    inline bool PitchKnob(const char *label, float *value, float v_min, float v_max)
    {
        ImGuiIO &io = ImGui::GetIO();
        ImGuiWindow *window = ImGui::GetCurrentWindow();
        ImGuiID id = window->GetID(label);
        float radius = 12.0f;
        ImVec2 pos = ImGui::GetCursorScreenPos();
        ImVec2 center = ImVec2(pos.x + radius, pos.y + radius);
        ImRect bb(pos, ImVec2(pos.x + radius * 2, pos.y + radius * 2));
        ImGui::ItemSize(bb);
        if (!ImGui::ItemAdd(bb, id)) return false;

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);

        if (pressed) ImGui::OpenPopup("PitchInput");
        if (ImGui::BeginPopup("PitchInput"))
        {
            ImGui::SetNextItemWidth(60);
            if (ImGui::InputFloat("##v", value, 0.0f, 0.0f, "%.2f"))
                *value = std::clamp(*value, v_min, v_max);
            if (ImGui::IsKeyPressed(ImGuiKey_Enter)) ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }

        if (ImGui::IsMouseDoubleClicked(0) && hovered) {
            *value = 1.0f;
            return true;
        }

        if (held) *value -= io.MouseDelta.y * ((v_max - v_min) / 200.0f);
        if (hovered && io.MouseWheel != 0.0f) *value += io.MouseWheel * ((v_max - v_min) / 40.0f);

        *value = std::clamp(*value, v_min, v_max);

        float t = (*value - v_min) / (v_max - v_min);
        float angle = 3.141592f * 0.75f + (3.141592f * 1.5f) * t;
        window->DrawList->AddCircleFilled(center, radius, ImGui::GetColorU32(ImGuiCol_FrameBg), 16);
        window->DrawList->AddCircle(center, radius, ImGui::GetColorU32(ImGuiCol_Border), 16, 1.0f);
        window->DrawList->AddLine(center, ImVec2(center.x + cosf(angle) * (radius - 2), center.y + sinf(angle) * (radius - 2)), ImGui::GetColorU32(ImGuiCol_SliderGrab), 2.5f);
        return held;
    }

    // --- MONITOR DE ONDAS ---
    inline void DrawWaveformMonitor(ImVec2 size, const float *audioBuffer, int bufferSize)
    {
        ImGuiWindow *window = ImGui::GetCurrentWindow();
        ImVec2 pos = ImGui::GetCursorScreenPos();
        ImRect bb(pos, ImVec2(pos.x + size.x, pos.y + size.y));
        ImGui::ItemSize(bb);
        if (!ImGui::ItemAdd(bb, window->GetID("WaveMonitor"))) return;

        window->DrawList->AddRectFilled(bb.Min, bb.Max, IM_COL32(10, 12, 15, 255), 3.0f);
        window->DrawList->AddRect(bb.Min, bb.Max, IM_COL32(60, 65, 75, 255), 3.0f);

        if (!audioBuffer || bufferSize <= 0) {
            window->DrawList->AddLine(ImVec2(bb.Min.x, bb.Min.y + size.y * 0.5f), ImVec2(bb.Max.x, bb.Min.y + size.y * 0.5f), IM_COL32(0, 255, 120, 100), 1.0f);
            return;
        }

        ImVec2 prev_p;
        for (int i = 0; i < bufferSize; i++) {
            float x = (float)i / (float)bufferSize;
            float sample = std::clamp(audioBuffer[i], -1.0f, 1.0f);
            float y = 0.5f + (sample * 0.45f);
            ImVec2 p(bb.Min.x + x * size.x, bb.Min.y + y * size.y);
            if (i > 0) window->DrawList->AddLine(prev_p, p, IM_COL32(0, 255, 150, 255), 1.2f);
            prev_p = p;
        }
    }

    // --- DISPLAY DE TIEMPO ---
    inline void DrawTimeDisplay(Transport &transport, ImVec2 size)
    {
        ImGuiWindow *window = ImGui::GetCurrentWindow();
        ImVec2 pos = ImGui::GetCursorScreenPos();
        ImRect bb(pos, ImVec2(pos.x + size.x, pos.y + size.y));
        ImGui::ItemSize(bb);
        if (!ImGui::ItemAdd(bb, window->GetID("TimeDisplay"))) return;

        window->DrawList->AddRectFilled(bb.Min, bb.Max, IM_COL32(5, 5, 5, 255), 4.0f);
        window->DrawList->AddRect(bb.Min, bb.Max, IM_COL32(40, 40, 45, 255), 4.0f);

        long long current_pos = transport.currentSamplePosition.load();
        float total_seconds = (float)current_pos / 44100.0f;
        int mins = (int)(total_seconds / 60);
        int secs = (int)total_seconds % 60;
        int centis = (int)((total_seconds - (int)total_seconds) * 100);

        char buf[32];
        std::sprintf(buf, "%02d:%02d:%02d", mins, secs, centis);
        // Texto centrado un poco mejor
        window->DrawList->AddText(ImVec2(bb.Min.x + 12, bb.Min.y + (size.y * 0.5f - 7)), IM_COL32(255, 180, 50, 255), buf);
    }
}

inline void DrawMainMenuBar(bool &show_playlist, bool &show_mixer, bool &show_rack, Transport &transport, float &globalPitch, float &masterVolume, float ramUsage, const float *audioBuffer, int bufferSize)
{
    // --- PADDING Y ESPACIADO ---
    // Aumentamos el padding vertical a 16.0f para una barra más gruesa
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(18.0f, 16.0f)); 
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(25.0f, 0.0f)); // Más separación lateral
    
    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("File"))
        {
            if (ImGui::MenuItem("New", "Ctrl+N")) {}
            if (ImGui::MenuItem("Save", "Ctrl+S")) {}
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("View"))
        {
            if (ImGui::MenuItem("Playlist", "F5", show_playlist)) show_playlist = !show_playlist;
            if (ImGui::MenuItem("Channel Rack", "F6", show_rack)) show_rack = !show_rack;
            if (ImGui::MenuItem("Mixer", "F9", show_mixer)) show_mixer = !show_mixer;
            ImGui::EndMenu();
        }

        ImGui::Separator();

        // --- MONITORES (Un poco más grandes para la barra gruesa) ---
        UI::DrawWaveformMonitor(ImVec2(100, 35), audioBuffer, bufferSize);
        UI::DrawTimeDisplay(transport, ImVec2(100, 35));

        ImGui::Separator();

        // --- MASTER VOLUME ---
        ImGui::BeginGroup();
        // Alineación vertical manual para el icono
        ImVec2 mPos = ImGui::GetCursorScreenPos();
        UI::DrawMasterVolIcon(ImVec2(mPos.x, mPos.y + 10), 18.0f, IM_COL32(220, 220, 220, 255));
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 25);
        UI::MasterVolKnob("##master", &masterVolume, 0.0f, 1.2f);
        ImGui::SameLine(0, 8);
        ImGui::AlignTextToFramePadding(); // Alinea el texto al centro del padding
        ImGui::Text("MASTER");
        ImGui::EndGroup();

        ImGui::Separator();

        // --- BPM ---
        ImGui::BeginGroup();
        ImGui::AlignTextToFramePadding();
        ImGui::Text("BPM");
        ImGui::SameLine(0, 8);
        float currentBpm = transport.bpm.load();
        ImGui::SetNextItemWidth(55);
        if (ImGui::DragFloat("##bpm", &currentBpm, 0.5f, 40.0f, 250.0f, "%.0f"))
            transport.bpm.store(currentBpm);
        ImGui::EndGroup();

        // --- PITCH ---
        ImGui::BeginGroup();
        ImGui::AlignTextToFramePadding();
        ImGui::Text("PITCH");
        ImGui::SameLine(0, 8);
        UI::PitchKnob("##pk", &globalPitch, 0.5f, 2.0f);
        ImGui::EndGroup();

        ImGui::Separator();

        // --- TRANSPORTE ---
        bool isPlaying = transport.isPlaying.load();
        ImVec2 pPos = ImGui::GetCursorScreenPos();
        ImGui::PushStyleColor(ImGuiCol_Button, isPlaying ? ImVec4(0.12f, 0.45f, 0.12f, 1.0f) : ImVec4(0.2f, 0.22f, 0.25f, 1.0f));
        if (ImGui::Button("##PlayPause", ImVec2(50, 35))) transport.isPlaying.store(!isPlaying);
        
        if (isPlaying) UI::DrawPauseIcon(ImVec2(pPos.x + 18, pPos.y + 10), 15, IM_COL32(50, 255, 50, 255));
        else UI::DrawPlayIcon(ImVec2(pPos.x + 19, pPos.y + 10), 15, IM_COL32(220, 220, 220, 255));
        ImGui::PopStyleColor();

        ImGui::SameLine(0, 10);
        ImVec2 sPos = ImGui::GetCursorScreenPos();
        if (ImGui::Button("##Stop", ImVec2(50, 35))) {
            transport.isPlaying.store(false);
            transport.currentSamplePosition.store(0);
        }
        UI::DrawStopIcon(ImVec2(sPos.x + 18, sPos.y + 10), 15, IM_COL32(255, 60, 60, 255));

        ImGui::Separator();

        // --- RECURSOS ---
        ImGui::BeginGroup();
        ImGui::AlignTextToFramePadding();
        float cpu = std::max(0.0f, 100.0f - (ImGui::GetIO().Framerate / 60.0f * 100.0f));
        ImGui::TextColored(ImVec4(0.4f, 1.0f, 0.4f, 1.0f), "CPU: %.1f%%", cpu);
        ImGui::SameLine(0, 15);
        ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "RAM: %.0f MB", ramUsage);
        ImGui::EndGroup();

        ImGui::EndMainMenuBar();
    }
    ImGui::PopStyleVar(2);
}

#endif