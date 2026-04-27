#ifndef PLAYLIST_EDITOR_HPP
#define PLAYLIST_EDITOR_HPP

#include <imgui.h>
#include <vector>
#include <algorithm>
#include <cmath>
#include "TrackData.hpp"
#include "../../ui/ClipRenderer.hpp"
#include "../../ui/UIUtils.hpp"

class PlaylistEditor {
public:
    // Asegúrate de que el nombre sea EXACTAMENTE ProcessClips
    static bool ProcessClips(ImDrawList* drawList, TrackData* track, int trackIdx, float gridX, float rowY, 
                            float zoom, float scrollX, float samplesPerBeat, PlaylistTool tool, 
                            int& dragTrack, int& dragClip, bool isShiftDown) 
    {
        bool mouseOverClip = false;
        ImGuiIO& io = ImGui::GetIO();

        for (size_t cIdx = 0; cIdx < track->clips.size(); ++cIdx) {
            auto& clip = track->clips[cIdx];
            
            float cx = (float)clip.position / samplesPerBeat * zoom;
            float cw = (float)clip.frames / samplesPerBeat * zoom;
            ImVec2 c_min(gridX + cx - scrollX, rowY + 5);
            ImVec2 c_max(c_min.x + cw, rowY + track->height - 5);

            // Renderizar el clip usando la función externa
            RenderAndHandleClip(drawList, clip, c_min, c_max, track->muted);

            if (ImGui::IsMouseHoveringRect(c_min, c_max)) {
                mouseOverClip = true;

                // Borrado: Click derecho con Lápiz O Click izquierdo con Borrador
                if ((ImGui::IsMouseClicked(1) && tool == TOOL_ADD) || 
                    (ImGui::IsMouseClicked(0) && tool == TOOL_ERASE)) {
                    track->clips.erase(track->clips.begin() + cIdx);
                    cIdx--;
                    continue;
                }

                // Selección / Drag
                if (ImGui::IsMouseClicked(0) && tool != TOOL_ERASE) {
                    if (!isShiftDown) {
                        // Aquí podrías implementar una limpieza de selección global si fuera necesario
                    }
                    clip.selected = true;
                    dragTrack = trackIdx;
                    dragClip = (int)cIdx;
                }
            }
        }
        return mouseOverClip;
    }

    // Asegúrate de que el nombre sea EXACTAMENTE AddNewClip
    static void AddNewClip(TrackData* track, const AudioClip& base, float gridX, float zoom, 
                           float scrollX, float samplesPerBeat, float snapValue) 
    {
        ImGuiIO& io = ImGui::GetIO();
        float m_rel_x = io.MousePos.x - gridX + scrollX;
        float s_beat = std::floor((m_rel_x / zoom) / snapValue) * snapValue;
        
        AudioClip nc = base;
        nc.position = (long long)(std::max(0.0f, s_beat) * samplesPerBeat);
        nc.selected = false;
        track->clips.push_back(nc);
    }
};

#endif