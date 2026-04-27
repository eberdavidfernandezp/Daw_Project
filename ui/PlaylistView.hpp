#ifndef PLAYLIST_VIEW_HPP
#define PLAYLIST_VIEW_HPP

#include <imgui.h>
#include <imgui_internal.h>
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>

#include "../modules/arrangement/TrackData.hpp"
#include "../core/Transport.hpp"
#include "../modules/arrangement/PickerItem.hpp"
#include "UIUtils.hpp"
#include "TrackHeaderView.hpp"
#include "../modules/arrangement/PlaylistToolbar.hpp"
#include "../modules/arrangement/AudioLoader.hpp"
#include "ClipRenderer.hpp"
#include "../core/NativePlatform.hpp"

static bool isPlaylistMaximized = true;
static PlaylistTool currentTool = TOOL_ADD;
static int currentSnapIndex = 2;
static const float snapValues[] = {4.0f, 2.0f, 1.0f, 0.5f}; 
static int dragTrackIdx = -1;
static int dragClipIdx = -1;
static int resizingTrackIdx = -1;
static double dragOffsetBeats = 0.0; 

inline void DrawPlaylist(bool *open, std::vector<TrackData *> &tracks, Transport &transport, float &zoom, std::vector<PickerItem> &pickerItems, int &selectedPickerIndex)
{
    if (!*open) return;

    // --- CARGA DE ARCHIVOS EXTERNOS ---
    if (NativePlatform::HasFiles()) {
        auto dropped = NativePlatform::GetDroppedFiles();
        for (const auto &path : dropped) {
            size_t lastSlash = path.find_last_of("/\\");
            std::string fileName = (lastSlash == std::string::npos) ? path : path.substr(lastSlash + 1);
            PickerItem newItem(fileName, PickerType::Audio, ImVec4(0.4f, 0.8f, 0.4f, 1.0f), path);
            if (AudioLoader::LoadFileToClip(path, newItem.audioData)) {
                newItem.isLoaded = true;
                pickerItems.push_back(newItem);
            }
        }
        NativePlatform::Clear();
    }

    ImGuiIO &io = ImGui::GetIO();
    if (ImGui::IsKeyPressed(ImGuiKey_P)) currentTool = TOOL_ADD;
    if (ImGui::IsKeyPressed(ImGuiKey_D)) currentTool = TOOL_ERASE;

    int stylesPushed = 0;
    if (isPlaylistMaximized) {
        ImGui::SetNextWindowPos(ImGui::GetMainViewport()->WorkPos);
        ImGui::SetNextWindowSize(ImGui::GetMainViewport()->WorkSize);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        stylesPushed = 2;
    }

    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.09f, 0.09f, 0.09f, 1.00f));
    
    ImGuiWindowFlags window_flags = (isPlaylistMaximized ? ImGuiWindowFlags_NoDecoration : 0) | ImGuiWindowFlags_NoScrollbar;
    if (ImGui::Begin("Playlist", open, window_flags))
    {
        ImVec2 win_pos = ImGui::GetWindowPos();
        ImVec2 win_size = ImGui::GetWindowSize();
        float toolbar_h = 45.0f, rule_h = 28.0f, picker_w = 210.0f, header_w = 160.0f;
        float title_h = (isPlaylistMaximized) ? 0.0f : ImGui::GetFrameHeight();
        float content_y = win_pos.y + title_h + toolbar_h;
        float available_h = win_size.y - (toolbar_h + title_h);

        DrawPlaylistToolbar(win_pos, win_size, toolbar_h, title_h, {currentTool, currentSnapIndex, isPlaylistMaximized});

        // --- PICKER REGION ---
        ImGui::SetCursorScreenPos(ImVec2(win_pos.x, content_y));
        ImGui::BeginChild("PickerRegion", ImVec2(picker_w, available_h), true);
        for (int i = 0; i < (int)pickerItems.size(); i++) {
            ImGui::PushStyleColor(ImGuiCol_Text, pickerItems[i].color);
            if (ImGui::Selectable(pickerItems[i].name.c_str(), selectedPickerIndex == i)) selectedPickerIndex = i;
            if (ImGui::BeginDragDropSource(ImGuiDragDropFlags_None)) {
                ImGui::SetDragDropPayload("PICKER_TO_PARIS", &i, sizeof(int));
                ImGui::Text("Añadir: %s", pickerItems[i].name.c_str());
                ImGui::EndDragDropSource();
            }
            ImGui::PopStyleColor();
        }
        ImGui::EndChild();

        ImGui::SameLine(0, 0);

        // --- TIMELINE REGION ---
        ImGui::BeginChild("TimelineRegion", ImVec2(0, available_h), false, ImGuiWindowFlags_HorizontalScrollbar);
        
        float scroll_x = ImGui::GetScrollX();
        float view_width = ImGui::GetWindowWidth();
        float view_right_edge = scroll_x + view_width;
        float view_top_y = ImGui::GetWindowPos().y;
        float view_bottom_y = view_top_y + ImGui::GetWindowHeight();

        if (ImGui::IsWindowHovered() && io.KeyCtrl && std::abs(io.MouseWheel) > 0.01f) {
            float old_zoom = zoom;
            zoom = std::clamp(zoom * (io.MouseWheel > 0 ? 1.15f : 0.85f), 10.0f, 1000.0f);
            if (old_zoom != zoom) {
                float mouse_rel_x = io.MousePos.x - ImGui::GetWindowPos().x + scroll_x;
                ImGui::SetScrollX(mouse_rel_x * (zoom / old_zoom) - (io.MousePos.x - ImGui::GetWindowPos().x));
            }
        }

        ImDrawList *g_draw = ImGui::GetWindowDrawList();
        ImVec2 scroll_origin = ImGui::GetCursorScreenPos(); 
        float zoom_f = zoom; 
        float beat_px = zoom_f;
        float bar_px = beat_px * 4.0f;
        double samples_per_beat = (44100.0 * 60.0) / (double)transport.bpm.load();
        
        float total_tracks_h = 0;
        for(auto* t : tracks) total_tracks_h += t->height; 
        ImGui::Dummy(ImVec2((1024.0f * bar_px) + header_w, total_tracks_h + rule_h + 20.0f));

        float grid_y_base = scroll_origin.y + rule_h;
        float grid_x_start = scroll_origin.x + header_w;

        // --- 1. REJILLA OPTIMIZADA (LOD + CULLING HORIZONTAL) ---
        float step_px = beat_px / 4.0f;
        int startStep = (int)(scroll_x / step_px);
        int endStep = (int)(view_right_edge / step_px) + 2;

        for (int step = std::max(0, startStep); step <= endStep; step++) {
            float lx = grid_x_start + (step * step_px) - scroll_x;
            
            ImColor col(0,0,0,0);
            if (step % 16 == 0) col = ImColor(70, 70, 70, 255);      // Barra
            else if (step % 4 == 0) col = ImColor(45, 45, 45, 255);  // Beat
            else if (zoom_f > 150.0f) col = ImColor(30, 30, 30, 150); // Step (Solo si hay mucho zoom)

            if (col.Value.w > 0)
                g_draw->AddLine(ImVec2(lx, grid_y_base), ImVec2(lx, grid_y_base + total_tracks_h), col);
        }

        // --- 2. TRACKS Y CLIPS (CULLING VERTICAL Y HORIZONTAL) ---
        float current_row_y = grid_y_base;
        for (int i = 0; i < (int)tracks.size(); i++)
        {
            float track_h = tracks[i]->height;

            // CULLING VERTICAL: Saltamos el track si no está en pantalla
            if (current_row_y + track_h < view_top_y || current_row_y > view_bottom_y) {
                current_row_y += track_h;
                continue; 
            }

            ImGui::PushID(i);
            g_draw->AddRectFilled(ImVec2(grid_x_start, current_row_y), ImVec2(win_pos.x + win_size.x, current_row_y + track_h), 
                                 (i % 2 == 0) ? ImColor(20, 20, 20, 150) : ImColor(25, 25, 25, 150));

            ImGui::SetCursorScreenPos(ImVec2(grid_x_start, current_row_y));
            ImGui::InvisibleButton("##grid_int", ImVec2(1024 * bar_px, track_h));

            // Drag and Drop (Interno)
            if (ImGui::BeginDragDropTarget()) {
                if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("PICKER_TO_PARIS")) {
                    int pIdx = *(const int*)payload->Data;
                    float m_rel_x = io.MousePos.x - grid_x_start + scroll_x;
                    float s_beat = std::floor((m_rel_x / zoom_f) / snapValues[currentSnapIndex]) * snapValues[currentSnapIndex];
                    AudioClip nc = pickerItems[pIdx].audioData; 
                    nc.position = (long long)(s_beat * samples_per_beat);
                    tracks[i]->clips.push_back(nc);
                }
                ImGui::EndDragDropTarget();
            }

            bool mouseOverAnyClip = false;
            for (size_t cIdx = 0; cIdx < tracks[i]->clips.size(); ++cIdx) {
                auto &clip = tracks[i]->clips[cIdx];
                float cx = (float)clip.position / (float)samples_per_beat * zoom_f;
                float cw = (float)clip.frames / (float)samples_per_beat * zoom_f;
                
                // CULLING HORIZONTAL: Solo renderizar clips visibles
                if (cx + cw < scroll_x || cx > view_right_edge) continue;

                ImVec2 c_min(grid_x_start + cx - scroll_x, current_row_y + 4);
                ImVec2 c_max(c_min.x + cw, current_row_y + track_h - 4);

                RenderAndHandleClip(g_draw, clip, c_min, c_max, tracks[i]->muted);

                if (ImGui::IsMouseHoveringRect(c_min, c_max)) {
                    mouseOverAnyClip = true;
                    if ((ImGui::IsMouseClicked(0) && currentTool == TOOL_ERASE) || (ImGui::IsMouseDown(1) && currentTool == TOOL_ADD)) {
                        tracks[i]->clips.erase(tracks[i]->clips.begin() + cIdx);
                        cIdx--; continue; 
                    }
                    if (ImGui::IsMouseClicked(0) && currentTool == TOOL_ADD) {
                        if (!io.KeyShift) for (auto *t : tracks) for (auto &c : t->clips) c.selected = false;
                        clip.selected = true; 
                        dragTrackIdx = i; dragClipIdx = (int)cIdx;
                        dragOffsetBeats = ((double)(io.MousePos.x - grid_x_start + scroll_x) / (double)zoom_f) - ((double)clip.position / samples_per_beat);
                    }
                }
            }

            if (ImGui::IsItemClicked(0) && currentTool == TOOL_ADD && !mouseOverAnyClip && selectedPickerIndex != -1) {
                float m_rel_x = io.MousePos.x - grid_x_start + scroll_x;
                float s_beat = std::floor((m_rel_x / zoom_f) / snapValues[currentSnapIndex]) * snapValues[currentSnapIndex];
                AudioClip nc = pickerItems[selectedPickerIndex].audioData;
                nc.position = (long long)(s_beat * samples_per_beat);
                tracks[i]->clips.push_back(nc);
            }

            // --- RESIZE VERTICAL ---
            ImVec2 resize_min(win_pos.x + picker_w, current_row_y + track_h - 4);
            ImVec2 resize_max(win_pos.x + win_size.x, current_row_y + track_h + 4);
            if (ImGui::IsMouseHoveringRect(resize_min, resize_max)) {
                ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeNS);
                if (ImGui::IsMouseClicked(0)) resizingTrackIdx = i;
            }

            if (resizingTrackIdx == i) {
                if (ImGui::IsMouseDown(0)) tracks[i]->height = std::clamp(tracks[i]->height + io.MouseDelta.y, 30.0f, 600.0f);
                else resizingTrackIdx = -1;
            }

            DrawTrackHeaderItem(tracks[i], i, ImVec2(win_pos.x + picker_w, current_row_y), header_w);
            current_row_y += track_h;
            ImGui::PopID();
        }

        // --- 3. MOVIMIENTO DE CLIPS ---
        if (dragTrackIdx != -1 && dragClipIdx != -1 && ImGui::IsMouseDown(0)) {
            double targetBeat = ((double)(io.MousePos.x - grid_x_start + scroll_x) / (double)zoom_f) - dragOffsetBeats;
            double snappedBeat = std::floor(targetBeat / (double)snapValues[currentSnapIndex]) * (double)snapValues[currentSnapIndex];
            tracks[dragTrackIdx]->clips[dragClipIdx].position = (long long)(std::max(0.0, snappedBeat) * samples_per_beat);

            int targetT = -1; float cy = grid_y_base;
            for (int t = 0; t < (int)tracks.size(); t++) {
                if (io.MousePos.y >= cy && io.MousePos.y < cy + tracks[t]->height) { targetT = t; break; }
                cy += tracks[t]->height;
            }
            if (targetT != -1 && targetT != dragTrackIdx) {
                tracks[targetT]->clips.push_back(tracks[dragTrackIdx]->clips[dragClipIdx]);
                tracks[dragTrackIdx]->clips.erase(tracks[dragTrackIdx]->clips.begin() + dragClipIdx);
                dragTrackIdx = targetT; dragClipIdx = (int)tracks[targetT]->clips.size() - 1;
            }
        } else { dragTrackIdx = -1; dragClipIdx = -1; }

        // --- 4. REGLA (CULLING HORIZONTAL) ---
        g_draw->AddRectFilled(ImVec2(win_pos.x + picker_w, win_pos.y + title_h + toolbar_h), ImVec2(win_pos.x + win_size.x, win_pos.y + title_h + toolbar_h + rule_h), ImColor(35, 35, 35, 255));
        
        int startBar = (int)(scroll_x / bar_px);
        int endBar = (int)(view_right_edge / bar_px) + 2;

        for (int b = std::max(0, startBar); b <= std::min(1024, endBar); b++) {
            float lx = grid_x_start + (b * bar_px) - scroll_x;
            char buf[16]; sprintf(buf, "%d", b + 1);
            g_draw->AddText(ImVec2(lx + 6, win_pos.y + title_h + toolbar_h + 4), ImColor(180, 180, 180), buf);
            g_draw->AddLine(ImVec2(lx, win_pos.y + title_h + toolbar_h + 18), ImVec2(lx, win_pos.y + title_h + toolbar_h + rule_h), ImColor(100, 100, 100));
        }

        // Playhead (Solo si es visible)
        float ph_x = grid_x_start + (transport.beats() * zoom_f) - scroll_x;
        if (ph_x >= grid_x_start && ph_x <= win_pos.x + win_size.x) 
            g_draw->AddLine(ImVec2(ph_x, grid_y_base), ImVec2(ph_x, win_pos.y + win_size.y), ImColor(255, 40, 40, 255), 2.0f);

        ImGui::EndChild();
    }
    ImGui::End();
    ImGui::PopStyleColor();
    if (stylesPushed > 0) ImGui::PopStyleVar(stylesPushed);
}
#endif