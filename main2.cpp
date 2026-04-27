#include <./glad/include/glad/glad.h>
#include <GLFW/glfw3.h>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <vector>
#include <cmath>
#include <iostream>

// ===================== AUDIO =====================

struct MixerChannel
{
    float volume = 1.0f;
    bool mute = false;

    void process(float *buffer, int numSamples)
    {
        if (mute)
        {
            for (int i = 0; i < numSamples; ++i)
                buffer[i] = 0.0f;
            return;
        }
        for (int i = 0; i < numSamples; ++i)
            buffer[i] *= volume;
    }
};

struct BufferManager
{
    int numChannels, bufferSize;
    std::vector<float> buffers;

    BufferManager(int nc, int bs) : numChannels(nc), bufferSize(bs)
    {
        buffers.resize(nc * bs, 0.0f);
    }

    float *getChannelBuffer(int ch)
    {
        return buffers.data() + ch * bufferSize;
    }
};

struct Mixer
{
    std::vector<MixerChannel> channels;
    BufferManager &bufferManager;

    Mixer(int n, BufferManager &bm) : bufferManager(bm)
    {
        channels.resize(n);
    }

    void processAll(int samples)
    {
        for (int i = 0; i < channels.size(); ++i)
        {
            float *buf = bufferManager.getChannelBuffer(i);
            channels[i].process(buf, samples);
        }
    }

    void mixDown(float *out, int samples)
    {
        std::fill(out, out + samples, 0.0f);

        for (int ch = 0; ch < channels.size(); ++ch)
        {
            float *buf = bufferManager.getChannelBuffer(ch);
            for (int i = 0; i < samples; ++i)
                out[i] += buf[i];
        }
    }

    MixerChannel &getChannel(int i) { return channels[i]; }
};

struct AudioEngine
{
    void generateTestTone(float *buf, int n)
    {
        static float phase = 0;
        for (int i = 0; i < n; ++i)
        {
            buf[i] = sin(phase);
            phase += 0.01f;
        }
    }
};

// ===================== TRANSPORT =====================

struct Transport
{
    int sampleRate;
    long long pos = 0;
    float bpm = 120;
    bool playing = false;

    Transport(int sr) : sampleRate(sr) {}

    void advance(int samples)
    {
        if (playing)
            pos += samples;
    }

    double beats() const
    {
        return pos / (sampleRate * 60.0 / bpm);
    }
};
void SetupAbletonStyle()
{
    ImGuiStyle &style = ImGui::GetStyle();

    // Colores base de Ableton (Grises neutros y oscuros)
    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
    style.Colors[ImGuiCol_Header] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
    style.Colors[ImGuiCol_FrameBg] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
    style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.30f, 0.30f, 0.30f, 1.00f);
    style.Colors[ImGuiCol_Button] = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
    style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.80f, 0.50f, 0.20f, 1.00f); // Acento naranja
    style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.60f, 0.60f, 0.60f, 1.00f);
    style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.80f, 0.50f, 0.20f, 1.00f);

    // Bordes y redondeado para un look moderno
    style.WindowRounding = 4.0f;
    style.FrameRounding = 2.0f;
    style.ItemSpacing = ImVec2(8, 8);
}
#include "imgui_internal.h" // Necesario para algunas funciones de ID

bool Knob(const char *label, float *value, float v_min, float v_max)
{
    ImGuiIO &io = ImGui::GetIO();
    ImGuiStyle &style = ImGui::GetStyle();

    float radius_outer = 20.0f;
    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImVec2 center = ImVec2(pos.x + radius_outer, pos.y + radius_outer);
    ImDrawList *draw_list = ImGui::GetWindowDrawList();

    ImGui::InvisibleButton(label, ImVec2(radius_outer * 2, radius_outer * 2 + ImGui::GetTextLineHeightWithSpacing()));
    bool is_active = ImGui::IsItemActive();
    bool is_hovered = ImGui::IsItemHovered();

    // Lógica de movimiento (Arrastrar hacia arriba/abajo para girar)
    if (is_active && io.MouseDelta.y != 0.0f)
    {
        float step = (v_max - v_min) / 200.0f; // Sensibilidad
        *value -= io.MouseDelta.y * step;
        if (*value < v_min)
            *value = v_min;
        if (*value > v_max)
            *value = v_max;
    }

    // Dibujo del Knob (Círculo base)
    float t = (*value - v_min) / (v_max - v_min);
    float angle_min = 3.14159f * 0.75f;
    float angle_max = 3.14159f * 2.25f;
    float angle = angle_min + (angle_max - angle_min) * t;

    // Fondo del Notch
    draw_list->AddCircleFilled(center, radius_outer, ImColor(style.Colors[ImGuiCol_FrameBg]), 32);
    draw_list->AddCircle(center, radius_outer, ImColor(style.Colors[ImGuiCol_Border]), 32, 1.5f);

    // Indicador (La línea que gira)
    ImVec2 indicator_pos = ImVec2(center.x + cosf(angle) * (radius_outer * 0.8f), center.y + sinf(angle) * (radius_outer * 0.8f));
    draw_list->AddLine(center, indicator_pos, ImColor(style.Colors[ImGuiCol_SliderGrabActive]), 3.0f);

    // Texto del Valor
    char buf[64];
    sprintf(buf, "%.0f", *value);
    draw_list->AddText(ImVec2(pos.x, pos.y + radius_outer * 2 + 2), ImColor(style.Colors[ImGuiCol_Text]), buf);

    return is_active;
}
struct TrackData
{
    char name[64];      // Nombre del track
    ImVec4 color;       // Color del track (RGBA)
    bool isOpen = true; // Para colapsar/expandir el track

    TrackData(int index)
    {
        sprintf(name, "Track %d", index + 1);
        // Color por defecto (Gris azulado tipo Ableton)
        color = ImVec4(0.3f, 0.4f, 0.5f, 1.0f);
    }
};
// ===================== MAIN =====================

int main()
{
    if (!glfwInit())
        return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    GLFWwindow *window = glfwCreateWindow(1200, 800, "MiniDAW", nullptr, nullptr);
    if (!window)
        return -1;

    glfwMakeContextCurrent(window);

    // ✅ Load OpenGL
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to init GLAD\n";
        return -1;
    }

    // Inicialización de ImGu
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    // ✅ LLAMA A LA FUNCIÓN AQUÍ
    SetupAbletonStyle();

    // ... resto de tu código (Audio, Transport, etc.) ...

    // Audio
    const int MAX_TRACKS = 150;
    const int BUFFER = 512;
    const int CHANNELS = MAX_TRACKS;

    BufferManager buffers(MAX_TRACKS, BUFFER);
    Mixer mixer(MAX_TRACKS, buffers);
    AudioEngine engine;
    Transport transport(44100);

    std::vector<float> output(BUFFER);

    // UBICACIÓN: Antes del bucle while
    std::vector<TrackData *> playlistTracks; // Ahora es un vector de punteros
    playlistTracks.reserve(MAX_TRACKS);

    for (int i = 0; i < MAX_TRACKS; i++)
    {
        playlistTracks.push_back(new TrackData(i)); // Creamos cada track en el Heap
    }
    // ===================== BUCLE PRINCIPAL =====================
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        // 1. Iniciar el frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // ========================================================
        // 2. BARRA DE TRANSPORTE (CABECERA)
        // ========================================================
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImVec2(ImGui::GetIO().DisplaySize.x, 70));
        ImGui::Begin("Transport Bar", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);

        ImGui::BeginGroup();
        Knob("##BPM", &transport.bpm, 60.0f, 200.0f);
        ImGui::SameLine();
        ImGui::Text("BPM");
        ImGui::EndGroup();

        ImGui::SameLine(200);

        if (ImGui::Button(transport.playing ? "PAUSE" : "PLAY", ImVec2(80, 40)))
            transport.playing = !transport.playing;
        ImGui::SameLine();
        if (ImGui::Button("STOP", ImVec2(80, 40)))
        {
            transport.playing = false;
            transport.pos = 0;
        }

        ImGui::SameLine();
        ImGui::BeginGroup();
        ImGui::Text("BEATS: %.2f", transport.beats());
        ImGui::Text("POSITION: %lld", transport.pos);
        ImGui::EndGroup();

        ImGui::End();

        // ========================================================
        // 3. PLAYLIST (CUERPO PRINCIPAL)
        // ========================================================
        ImGui::SetNextWindowPos(ImVec2(0, 70));
        ImGui::SetNextWindowSize(ImVec2(ImGui::GetIO().DisplaySize.x, ImGui::GetIO().DisplaySize.y - 70));
        ImGui::Begin("PlaylistView", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_HorizontalScrollbar);

        ImDrawList *draw_list = ImGui::GetWindowDrawList();
        ImVec2 start_pos = ImGui::GetCursorScreenPos();

        // Dibujar Regla de Tiempo
        for (int i = 0; i < 32; i++)
        {
            float x = start_pos.x + 150 + (i * 100);
            draw_list->AddLine(ImVec2(x, start_pos.y), ImVec2(x, start_pos.y + ImGui::GetWindowHeight()), ImColor(0.3f, 0.3f, 0.3f, 0.5f));
            char m[8];
            sprintf(m, "%d", i + 1);
            draw_list->AddText(ImVec2(x + 5, start_pos.y), ImColor(0.7f, 0.7f, 0.7f, 1.0f), m);
        }

        // --- AQUÍ MOVí EL BUCLE DE LOS 150 TRACKS ---
        // UBICACIÓN: Dentro de Begin("PlaylistView")
        ImGuiListClipper clipper;
        clipper.Begin(MAX_TRACKS, 80.0f); // 80.0f es la altura de cada track

        while (clipper.Step())
        {
            for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
            {
                ImGui::PushID(i);

                // Acceso seguro con puntero
                ImGui::PushStyleColor(ImGuiCol_ChildBg, playlistTracks[i]->color);

                char label[32];
                sprintf(label, "Lane_%d", i);
                if (ImGui::BeginChild(label, ImVec2(0, 80), true))
                {
                    ImGui::Text("Track: %s", playlistTracks[i]->name);
                }
                ImGui::EndChild();

                ImGui::PopStyleColor();
                ImGui::PopID();
            }
        }
        // Playhead (Línea roja)
        // UBICACIÓN: Justo antes del ImGui::End() de "PlaylistView"

        // 1. Calculamos la posición X (Igual que antes)
        float playhead_x = start_pos.x + 150 + (transport.beats() * 25.0f);

        // 2. Usamos el ForegroundDrawList para que se dibuje por ENCIMA de todos los tracks
        ImDrawList *fg_draw_list = ImGui::GetForegroundDrawList();

        // 3. Obtenemos los límites de la ventana para que la línea no se salga hacia la barra de transporte
        ImVec2 clip_min = ImGui::GetWindowPos();
        ImVec2 clip_max = ImVec2(clip_min.x + ImGui::GetWindowWidth(), clip_min.y + ImGui::GetWindowHeight());

        // 4. Dibujamos la línea roja
        // Solo la dibujamos si está dentro del área visible de la playlist
        if (playhead_x >= clip_min.x && playhead_x <= clip_max.x)
        {
            fg_draw_list->AddLine(
                ImVec2(playhead_x, clip_min.y + 20), // Empezamos un poco abajo de la regla
                ImVec2(playhead_x, clip_max.y),
                ImColor(1.0f, 0.2f, 0.2f, 1.0f), // Rojo brillante
                2.5f                             // Grosor un poco más notable
            );
        }
        ImGui::End();

        // ========================================================
        // 4. MOTOR DE AUDIO
        // ========================================================
        if (transport.playing)
        {
            for (int ch = 0; ch < CHANNELS; ch++)
            {
                float *buf = buffers.getChannelBuffer(ch);
                engine.generateTestTone(buf, BUFFER);
            }
            mixer.processAll(BUFFER);
            mixer.mixDown(output.data(), BUFFER);
            transport.advance(BUFFER);
        }

        // Renderizado
        ImGui::Render();
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }
    // Nota: Si transport.playing es false (porque pulsamos STOP),
    // este bloque no se ejecuta y 'pos' se queda en 0.
    glfwTerminate();
}
