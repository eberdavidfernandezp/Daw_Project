#include <imgui.h>
#include <vector>
#include "../modules/arrangement/PickerItem.hpp"

namespace UI {
    inline void DrawPickerPanel(std::vector<PickerItem>& items, int& selectedIdx) {
        ImGui::BeginChild("PickerPanel", ImVec2(200, 0), true);
        ImGui::Text("PICKER");
        ImGui::Separator();

        if (ImGui::BeginTabBar("PickerTabs")) {
            if (ImGui::BeginTabItem("All")) {
                for (int i = 0; i < items.size(); i++) {
                    ImGui::PushStyleColor(ImGuiCol_Text, items[i].color);
                    
                    if (ImGui::Selectable(items[i].name.c_str(), selectedIdx == i)) {
                        selectedIdx = i;
                    }

                    // Lógica de Drag & Drop (Para llevar a la Playlist después)
                    if (ImGui::BeginDragDropSource()) {
                        ImGui::SetDragDropPayload("PICKER_ITEM", &i, sizeof(int));
                        ImGui::Text("Añadiendo %s...", items[i].name.c_str());
                        ImGui::EndDragDropSource();
                    }
                    
                    ImGui::PopStyleColor();
                }
                ImGui::EndTabItem();
            }
            // Aquí podrías añadir pestañas específicas para filtrado rápido
            if (ImGui::BeginTabItem("Audio")) { /* Filtrar solo PickerType::Audio */ ImGui::EndTabItem(); }
            ImGui::EndTabBar();
        }
        ImGui::EndChild();
    }
}