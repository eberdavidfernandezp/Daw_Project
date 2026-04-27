#ifndef UI_UTILS_HPP
#define UI_UTILS_HPP

#include <imgui.h>

// Definimos los modos de edición aquí también para que UI_UTILS sepa qué dibujar
enum PlaylistTool {
    TOOL_SELECT,
    TOOL_ADD,      // Lápiz / Draw
    TOOL_ERASE,    // Borrar
    TOOL_CUT,      // Slice / Cortar
    TOOL_MUTE,     // Mutear clips
    TOOL_ZOOM      // Lupa
};

namespace UI
{
    inline void DrawMaximizeIcon(ImVec2 pos, float size, ImU32 color)
    {
        ImDrawList *draw = ImGui::GetWindowDrawList();
        draw->AddRect(pos, ImVec2(pos.x + size, pos.y + size), color, 0.0f, 0, 1.5f);
        draw->AddLine(ImVec2(pos.x, pos.y + 3), ImVec2(pos.x + size, pos.y + 3), color, 1.5f);
    }

    // --- NUEVOS ICONOS DE HERRAMIENTAS ---

    inline void DrawToolIcon(ImVec2 pos, PlaylistTool tool, float size, ImU32 color) {
        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        float h = size;
        float w = size;
        float thickness = 1.5f;

        switch (tool) {
            case TOOL_SELECT: // Cursor de flecha clásico
                draw_list->AddTriangleFilled(
                    pos, 
                    ImVec2(pos.x, pos.y + h), 
                    ImVec2(pos.x + w * 0.75f, pos.y + h * 0.75f), 
                    color
                );
                break;

            case TOOL_ADD: // Icono de Lápiz
                draw_list->AddRect(ImVec2(pos.x + 2, pos.y + 2), ImVec2(pos.x + w - 2, pos.y + h - 6), color, 0, 0, thickness);
                draw_list->AddTriangleFilled(
                    ImVec2(pos.x + 2, pos.y + h - 6), 
                    ImVec2(pos.x + w - 2, pos.y + h - 6), 
                    ImVec2(pos.x + w / 2, pos.y + h), 
                    color
                );
                break;

            case TOOL_ERASE: // Goma de borrar estilizada o una X
                draw_list->AddLine(pos, ImVec2(pos.x + w, pos.y + h), color, thickness + 0.5f);
                draw_list->AddLine(ImVec2(pos.x + w, pos.y), ImVec2(pos.x, pos.y + h), color, thickness + 0.5f);
                break;

            case TOOL_CUT: // Cuchilla (Cutter)
                draw_list->AddLine(ImVec2(pos.x + w, pos.y), ImVec2(pos.x, pos.y + h), color, thickness);
                draw_list->AddLine(ImVec2(pos.x + w * 0.3f, pos.y), ImVec2(pos.x + w, pos.y + h * 0.7f), color, thickness);
                break;

            case TOOL_MUTE: // Altavoz tachado
                draw_list->AddRectFilled(ImVec2(pos.x, pos.y + h * 0.3f), ImVec2(pos.x + w * 0.4f, pos.y + h * 0.7f), color);
                draw_list->AddTriangleFilled(ImVec2(pos.x + w * 0.4f, pos.y + h * 0.3f), ImVec2(pos.x + w * 0.4f, pos.y + h * 0.7f), ImVec2(pos.x + w * 0.8f, pos.y + h), color);
                draw_list->AddTriangleFilled(ImVec2(pos.x + w * 0.4f, pos.y + h * 0.3f), ImVec2(pos.x + w * 0.4f, pos.y + h * 0.7f), ImVec2(pos.x + w * 0.8f, pos.y), color);
                draw_list->AddLine(ImVec2(pos.x, pos.y), ImVec2(pos.x + w, pos.y + h), 0xFF0000FF, 1.0f); // Línea roja de mute
                break;

            case TOOL_ZOOM: // Lupa
                draw_list->AddCircle(ImVec2(pos.x + w * 0.4f, pos.y + h * 0.4f), w * 0.35f, color, 12, thickness);
                draw_list->AddLine(ImVec2(pos.x + w * 0.65f, pos.y + h * 0.65f), ImVec2(pos.x + w, pos.y + h), color, thickness + 1.0f);
                break;
        }
    }

    // --- ICONOS DE TRANSPORTE (EXISTENTES) ---

    inline void DrawPlayIcon(ImVec2 pos, float size, ImU32 color, bool glowing = false)
    {
        ImDrawList *drawList = ImGui::GetWindowDrawList();
        ImVec2 p1 = ImVec2(pos.x, pos.y);
        ImVec2 p2 = ImVec2(pos.x, pos.y + size);
        ImVec2 p3 = ImVec2(pos.x + size * 0.85f, pos.y + size * 0.5f);
        
        if (glowing) 
        { 
            for (int i = 1; i <= 3; i++) {
                drawList->AddTriangle(p1, p2, p3, (color & 0x00FFFFFF) | 0x33000000, 1.5f * i);
            }
        }
        drawList->AddTriangleFilled(p1, p2, p3, color);
    }

    inline void DrawPauseIcon(ImVec2 pos, float size, ImU32 color)
    {
        ImDrawList *drawList = ImGui::GetWindowDrawList();
        float width = size * 0.35f;
        drawList->AddRectFilled(pos, ImVec2(pos.x + width, pos.y + size), color);
        drawList->AddRectFilled(ImVec2(pos.x + size - width, pos.y), ImVec2(pos.x + size, pos.y + size), color);
    }

    inline void DrawStopIcon(ImVec2 pos, float size, ImU32 color)
    {
        ImDrawList *drawList = ImGui::GetWindowDrawList();
        drawList->AddRectFilled(pos, ImVec2(pos.x + size, pos.y + size), color, 2.0f);
    }

    // --- ICONO DE VOLUMEN MAESTRO ---
    inline void DrawMasterVolIcon(ImVec2 pos, float size, ImU32 color)
    {
        ImDrawList *drawList = ImGui::GetWindowDrawList();
        float w = size;
        float h = size;

        // Cuerpo del altavoz
        drawList->AddRectFilled(ImVec2(pos.x, pos.y + h * 0.3f), ImVec2(pos.x + w * 0.35f, pos.y + h * 0.7f), color, 1.0f);
        drawList->AddTriangleFilled(
            ImVec2(pos.x + w * 0.35f, pos.y + h * 0.3f),
            ImVec2(pos.x + w * 0.35f, pos.y + h * 0.7f),
            ImVec2(pos.x + w * 0.7f, pos.y + h),
            color
        );
        drawList->AddTriangleFilled(
            ImVec2(pos.x + w * 0.35f, pos.y + h * 0.3f),
            ImVec2(pos.x + w * 0.35f, pos.y + h * 0.7f),
            ImVec2(pos.x + w * 0.7f, pos.y),
            color
        );

        // Ondas sonoras
        drawList->PathArcTo(ImVec2(pos.x + w * 0.4f, pos.y + h * 0.5f), w * 0.4f, -0.8f, 0.8f, 10);
        drawList->PathStroke(color, false, 1.5f);
        
        drawList->PathArcTo(ImVec2(pos.x + w * 0.4f, pos.y + h * 0.5f), w * 0.65f, -0.8f, 0.8f, 10);
        drawList->PathStroke(color, false, 1.5f);
    }
    inline void DrawMuteLED(ImVec2 pos, bool active, float size = 10.0f) {
        ImDrawList* drawList = ImGui::GetWindowDrawList();
        ImU32 color = active ? IM_COL32(50, 255, 100, 255) : IM_COL32(60, 65, 70, 255);
        
        // Brillo si está activo
        if (active) {
            drawList->AddCircleFilled(pos, size * 0.6f, IM_COL32(50, 255, 100, 50), 12);
        }
        
        drawList->AddCircleFilled(pos, size * 0.4f, color, 12);
        drawList->AddCircle(pos, size * 0.4f, IM_COL32(0, 0, 0, 150), 12, 1.0f);
    }
} // <--- AHORA SÍ CIERRA EL NAMESPACE UI CORRECTAMENTE

#endif