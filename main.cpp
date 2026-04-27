#include <iostream>
#include <thread>
#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "core/AudioEngine.hpp"
#include "core/Transport.hpp"
#include "core/NativePlatform.hpp" // <-- AGREGADO: Nueva estructura separada
#include "modules/mixer/MixerChannel.hpp"
#include "modules/arrangement/TrackData.hpp"
#include "ui/Widgets/DAW_Widgets.hpp"
#include "ui/PlaylistView.hpp"
#include "ui/MixerView.hpp"
#include "ui/UIUtils.hpp"
#include "ui/ChannelRackView.hpp"
#include "ui/MainMenuView.hpp" 
#include "core/AudioAnalyzer.hpp"
#include "modules/arrangement/PickerItem.hpp" 
#include "modules/arrangement/AudioLoader.hpp"

#include <fstream>
#include <unistd.h>
#include <cstring>
#include <atomic>

// --- UTILIDADES DE SISTEMA ---
float GetRAMUsage() {
    std::ifstream file("/proc/self/status");
    std::string line;
    while (std::getline(file, line)) {
        if (line.compare(0, 6, "VmRSS:") == 0) {
            size_t start = line.find_first_of("0123456789");
            size_t end = line.find_last_of("0123456789");
            if (start != std::string::npos && end != std::string::npos) {
                return std::stof(line.substr(start, end - start + 1)) / 1024.0f;
            }
        }
    }
    return 0.0f;
}

bool FileExists(const char *path) { return access(path, F_OK) != -1; }

std::atomic<bool> g_Running{true};

// --- CALLBACK DE ARRASTRE (OS -> DAW) ---
// Ahora usa la estructura global e independiente en core/NativePlatform.hpp
void window_drop_callback(GLFWwindow* window, int count, const char** paths) {
    for (int i = 0; i < count; i++) {
        // Almacenamos las rutas para que PlaylistView las procese en su siguiente frame
        NativePlatform::GetDroppedFiles().push_back(paths[i]);
    }
}

int main() {
    // 1. INICIALIZACIÓN DE CORE
    Transport transport(44100);
    AudioAnalyzer masterAnalyzer;
    MixerChannel masterChannel;
    
    strncpy(masterChannel.name, "MASTER", 64);
    masterChannel.volume = 0.7f;
    masterChannel.pan = 0.0f;

    // 2. ESTADOS DE LA INTERFAZ
    bool show_playlist = true;
    bool show_mixer = false;
    bool show_channel_rack = false;
    float playlist_zoom = 25.0f;

    // 3. DATOS DEL PICKER (LISTA DE SONIDOS)
    std::vector<PickerItem> pickerItems;
    
    // Items iniciales
    pickerItems.push_back(PickerItem("Melody Pattern", PickerType::Pattern, ImVec4(0.2f, 0.6f, 1.0f, 1.0f)));
    pickerItems.push_back(PickerItem("Filter Cutoff", PickerType::Automation, ImVec4(0.3f, 0.9f, 0.3f, 1.0f)));
    int selectedPickerItem = -1;

    // 4. CONFIGURACIÓN DE VENTANA
    if (!glfwInit()) return -1;
    GLFWwindow *window = glfwCreateWindow(1400, 900, " DAW Pro - Build 2026", nullptr, nullptr);
    if (!window) return -1;
    
    // Configurar el callback de Drop inmediatamente
    glfwSetDropCallback(window, window_drop_callback);
    
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); 
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    // 5. CONFIGURACIÓN DE IMGUI
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.IniFilename = nullptr; 

    const char *fontPath = "/home/python/Documents/DAW_PROJECT/assets/fonts/Quicksand-Regular.ttf";
    if (FileExists(fontPath)) io.Fonts->AddFontFromFileTTF(fontPath, 16.0f);
    else io.Fonts->AddFontDefault();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    SetupAbletonStyle();

    // 6. INICIALIZACIÓN DE TRACKS Y MOTOR
    AudioEngine engine;
    std::vector<MixerChannel> mixerChannels(150);
    std::vector<TrackData *> tracks;
    for (int i = 0; i < 150; i++) {
        std::string nameStr = "Track " + std::to_string(i + 1);
        tracks.push_back(new TrackData(nameStr.c_str()));
        snprintf(mixerChannels[i].name, sizeof(mixerChannels[i].name), "Track %d", i + 1);
        mixerChannels[i].volume = 0.8f;
    }

    if (engine.Init()) {
        engine.SetProjectData(&tracks, &transport, &masterAnalyzer);
        engine.Start();
    }

    static bool spaceWasPressed = false;

    // 7. BUCLE PRINCIPAL
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        if (!io.WantCaptureKeyboard) {
            bool spaceIsDown = ImGui::IsKeyDown(ImGuiKey_Space);
            if (spaceIsDown && !spaceWasPressed) {
                transport.isPlaying.store(!transport.isPlaying.load());
            }
            spaceWasPressed = spaceIsDown;
            if (ImGui::IsKeyPressed(ImGuiKey_F5)) show_playlist = !show_playlist;
            if (ImGui::IsKeyPressed(ImGuiKey_F6)) show_channel_rack = !show_channel_rack;
            if (ImGui::IsKeyPressed(ImGuiKey_F9)) show_mixer = !show_mixer;
        }

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        DrawMainMenuBar(
            show_playlist, show_mixer, show_channel_rack, transport, 
            engine.globalPitch, engine.masterVolume, GetRAMUsage(), 
            masterAnalyzer.getBuffer(), masterAnalyzer.getBufferSize()
        );

        if (show_playlist) {
            // DrawPlaylist internamente ya debe consultar NativePlatform::HasFiles() 
            // y limpiar con NativePlatform::Clear()
            DrawPlaylist(&show_playlist, tracks, transport, playlist_zoom, pickerItems, selectedPickerItem);
        }

        if (show_mixer) {
            DrawMixer(&show_mixer, masterChannel, mixerChannels);
        }

        // Renderizado
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.05f, 0.05f, 0.05f, 1.00f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    // 8. CIERRE
    g_Running.store(false);
    engine.Stop(); 
    for(auto& item : pickerItems) item.FreeData();
    for (auto t : tracks) delete t;

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    
    return 0;
}