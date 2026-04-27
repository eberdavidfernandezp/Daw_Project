#include <iostream>
#include <vector>
#include <cmath>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "core/BufferManager.hpp"
#include "core/AudioEngine.hpp"
#include "core/Transport.hpp"
#include "modules/mixer/Mixer.hpp"
#include "modules/automation/Automation.hpp"

int main() {
// 1. Inicializar GLFW
    if (!glfwInit()) {
        std::cerr << "Error: No se pudo inicializar GLFW" << std::endl;
        return 1;
    }

    // --- HINTS DE MÁXIMA COMPATIBILIDAD ---
    // Eliminamos perfiles específicos para que GLFW elija el más estable disponible
    glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "MiDAW Studio", NULL, NULL);
    if (!window) {
        std::cerr << "Error: No se pudo crear la ventana. Intentando versión básica..." << std::endl;
        // Re-intento sin hints
        glfwDefaultWindowHints();
        window = glfwCreateWindow(1280, 720, "MiDAW Studio (Safe Mode)", NULL, NULL);
        if (!window) return 1;
    }
    
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); 

    // 2. Inicialización de GLEW (ESTO ES LO QUE ESTÁ FALLANDO)
    // En algunas distros de Debian, glewExperimental debe estar en FALSE o TRUE según el driver
    glewExperimental = GL_TRUE; 
    
    GLenum err = glewInit();
    if (err != GLEW_OK) {
        // Si falló con TRUE, intentamos con FALSE antes de rendirnos
        std::cout << "Reintentando GLEW en modo estándar..." << std::endl;
        glewExperimental = GL_FALSE;
        err = glewInit();
        if (err != GLEW_OK) {
            std::cerr << "Error fatal de GLEW: " << glewGetErrorString(err) << std::endl;
            return 1;
        }
    }

    // Limpiar errores residuales de GLEW (común en Linux)
    glGetError(); 

    std::cout << "Ventana lista. OpenGL: " << glGetString(GL_VERSION) << std::endl;
    
    // 3. Configuración de ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130"); // Versión estable para Debian
    ImGui::StyleColorsDark();

    // --- SETUP MOTOR ---
    const int SAMPLE_RATE = 44100;
    const int BUFFER_SIZE = 512;
    const int MAX_CHANNELS = 8;

    BufferManager bufferPool(MAX_CHANNELS, BUFFER_SIZE);
    AudioEngine engine(SAMPLE_RATE, BUFFER_SIZE, bufferPool);
    Transport transport(SAMPLE_RATE);
    Mixer mixer(MAX_CHANNELS, bufferPool);
    
    AutomationCurve masterFade;
    masterFade.addPoint(0, 0.0f);
    masterFade.addPoint(SAMPLE_RATE * 3, 1.0f);

    float phase = 0.0f; 
    transport.togglePlay();

    // --- LOOP PRINCIPAL ---
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents(); // Procesa eventos de mouse/teclado

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // UI
        ImGui::Begin("MiDAW | Master Console");
        ImGui::Text("Estado: %s", transport.isPlaying() ? "REPRODUCIENDO" : "STOP");
        ImGui::Text("Pos: %lld", transport.getSamplePos());
        
        if (ImGui::Button("PLAY/STOP")) transport.togglePlay();
        ImGui::SameLine();
        if (ImGui::Button("RESET")) { transport.seek(0); phase = 0; }

        ImGui::Separator();
        for (int i = 0; i < 4; ++i) {
            ImGui::PushID(i);
            MixerChannel& chan = mixer.getChannel(i);
            ImGui::BeginGroup();
            ImGui::VSliderFloat("##v", ImVec2(40, 150), &chan.volume, 0.0f, 1.0f, "");
            ImGui::Text("Ch %d", i + 1);
            ImGui::EndGroup();
            ImGui::SameLine();
            ImGui::PopID();
        }
        ImGui::End();

        // AUDIO
        if (transport.isPlaying()) {
            engine.setMasterVolume(masterFade.getValueAt(transport.getSamplePos()));
            float* chan0 = bufferPool.getChannelBuffer(0);
            if (chan0) {
                for (int i = 0; i < BUFFER_SIZE; ++i) {
                    chan0[i] = std::sin(phase) * 0.5f;
                    phase += 2.0f * M_PI * 440.0f / SAMPLE_RATE;
                    if (phase > 2.0f * M_PI) phase -= 2.0f * M_PI;
                }
            }
            mixer.processAllChannels(BUFFER_SIZE);
            transport.advance(BUFFER_SIZE);
        }

        // RENDER
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        
        glfwSwapBuffers(window);
    }

    // LIMPIEZA
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}