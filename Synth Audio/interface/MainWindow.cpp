
#include "MainWindow.h"
#include "common/AudioParams.h"
#include <iostream>
#include <thread>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

constexpr float FRAMERATE = 60.0f;
constexpr std::chrono::duration<double, std::milli> TARGET_FRAMETIME(1000.0 / FRAMERATE);

MainWindow::MainWindow(LockedPOD& sharedParams) : params(sharedParams) {}

void MainWindow::init() {

    // Setup SDL
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        SDL_Log("Error: SDL_Init(): %s\n", SDL_GetError());
        return;
    }
    // Create window with SDL_Renderer graphics context
    Uint32 window_flags = SDL_WINDOW_HIDDEN;
    window = SDL_CreateWindow("", 800, 600, window_flags);
    if (nullptr == window) {
        SDL_Log("Error: SDL_CreateWindow(): %s\n", SDL_GetError());
        return;
    }
    renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);
    if (nullptr == renderer) {
        SDL_Log("Error: SDL_CreateRenderer(): %s\n", SDL_GetError());
        return;
    }
    SDL_SetWindowPosition(
            window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    SDL_ShowWindow(window);

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    colors[ImGuiCol_WindowBg]         = ImVec4(1.0f, 0.95f, 0.98f, 1.0f); // Blanc rosé
    colors[ImGuiCol_ChildBg]          = ImVec4(1.0f, 0.94f, 0.97f, 1.0f);
    colors[ImGuiCol_Border]           = ImVec4(1.0f, 0.8f, 0.9f, 1.0f);

    colors[ImGuiCol_TitleBg]          = ImVec4(1.0f, 0.7f, 0.85f, 1.0f);
    colors[ImGuiCol_TitleBgActive]    = ImVec4(1.0f, 0.6f, 0.8f, 1.0f);

    colors[ImGuiCol_Button]           = ImVec4(1.0f, 0.75f, 0.9f, 1.0f);
    colors[ImGuiCol_ButtonHovered]    = ImVec4(1.0f, 0.65f, 0.85f, 1.0f);
    colors[ImGuiCol_ButtonActive]     = ImVec4(1.0f, 0.5f, 0.75f, 1.0f);

    colors[ImGuiCol_SliderGrab]       = ImVec4(1.0f, 0.4f, 0.75f, 1.0f); // rose vif
    colors[ImGuiCol_SliderGrabActive] = ImVec4(1.0f, 0.2f, 0.6f, 1.0f); // rose encore plus intense

    colors[ImGuiCol_FrameBg]          = ImVec4(1.0f, 0.75f, 0.9f, 1.0f); // plus foncé qu'avant
    colors[ImGuiCol_FrameBgHovered]   = ImVec4(1.0f, 0.6f, 0.8f, 1.0f);  // hover = bien visible
    colors[ImGuiCol_FrameBgActive]    = ImVec4(1.0f, 0.5f, 0.75f, 1.0f); // active = très visible


    colors[ImGuiCol_Text]             = ImVec4(0.4f, 0.0f, 0.3f, 1.0f); // Violet foncé

    style.WindowRounding = 10.0f;
    style.FrameRounding = 8.0f;
    style.GrabRounding = 8.0f;
    style.ScrollbarRounding = 10.0f;
    style.TabRounding = 6.0f;

    // Setup Platform/Renderer backends
    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);
}

void MainWindow::run() {
    const auto clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

    bool done { false };
    while (!done){
        auto frameStart = std::chrono::high_resolution_clock::now();

        SDL_Event event;
        while (SDL_PollEvent(&event)){
            ImGui_ImplSDL3_ProcessEvent(&event);
            if (SDL_EVENT_QUIT == event.type)
                done = true;
            if ((SDL_EVENT_WINDOW_CLOSE_REQUESTED == event.type)
                && (SDL_GetWindowID(window) == event.window.windowID))
                done = true;
        }

        // Start the Dear ImGui frame
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        // all the UI code description
        draw();

        // Rendering
        ImGui::Render();
        SDL_SetRenderDrawColorFloat(renderer,
                                    clear_color.x, clear_color.y, clear_color.z, clear_color.w);
        SDL_RenderClear(renderer);
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);

        // Calculate time spent and sleep if needed
        auto frameEnd = std::chrono::high_resolution_clock::now();
        auto frameDuration = frameEnd - frameStart;
        if (frameDuration < TARGET_FRAMETIME) {
            std::this_thread::sleep_for(TARGET_FRAMETIME - frameDuration);
        }
    }

    // Cleanup
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void MainWindow::draw() {

    // Copier les données partagées dans une structure locale
    AudioParameters currentParams = params.getCopy();

    ImGui::Begin("Hodo's Synth :)");

    // OSCILLATORS
    ImGui::Checkbox("OSCILLATOR 1", &currentParams.oscillator1Enabled);
    if (currentParams.oscillator1Enabled)
    {
        ImGui::Combo("Waveform OSC1", &currentParams.oscillator1WaveForm, "SAW\0TRIANGLE\0NOISE\0");
        ImGui::SliderFloat("OSC 1 FREQUENCY OFFSET (Hz)", &currentParams.oscillator1FrequencyOffset, -5.0f, +5.0f);
    }

    ImGui::Checkbox("OSCILLATOR 2", &currentParams.oscillator2Enabled);
    if (currentParams.oscillator2Enabled)
    {
        ImGui::Combo("Waveform OSC2", &currentParams.oscillator2WaveForm, "SAW\0TRIANGLE\0NOISE\0");
        ImGui::SliderFloat("OSC 2 FREQUENCY OFFSET (Hz)", &currentParams.oscillator2FrequencyOffset, -5.0f, +5.0f);
    }
    // OSCILLATOR 3
    ImGui::Checkbox("OSCILLATOR 3", &currentParams.oscillator3Enabled);
    if (currentParams.oscillator3Enabled) {
        ImGui::Combo("Waveform OSC3", &currentParams.oscillator3WaveForm, "SAW\0TRIANGLE\0NOISE\0");
        ImGui::SliderFloat("OSC 3 FREQUENCY OFFSET (Hz)", &currentParams.oscillator3FrequencyOffset, -5.0f, +5.0f);
    }
    ImGui::NewLine();

    ImGui::NewLine();

    // ENVELOPE ADSR
    ImGui::SliderFloat("Attack time (seconds)", &currentParams.attack, 0.0f, 1.0f);
    ImGui::SliderFloat("Release times (seconds)", &currentParams.release, 0.0f, 2.0f);
    ImGui::NewLine();

    // FILTER
    ImGui::Checkbox("FILTER", &currentParams.filterEnabled);
    ImGui::SliderScalar(
        "Filter Cutoff (Hz)",
        ImGuiDataType_Float,
        &currentParams.filterCutOff,
        &AudioConstants::FILTER_CUTOFF_MIN,
        &AudioConstants::FILTER_CUTOFF_MAX,
        "%.0f Hz",
        ImGuiSliderFlags_Logarithmic);    // Displays a logarithmic slider
    ImGui::SliderFloat("Filter Resonnance",
        &currentParams.filterResonance,
        0.0f,
        1.0f);
    ImGui::SliderFloat("Filter auto-variation amount", &currentParams.filterAutoVariationAmount, 0.0f, 1.0f);
    ImGui::SliderFloat("Filter auto-variation frequency (Hz)", &currentParams.filterAutoVariationFrequency, 1.0f, 20.0f);

    ImGui::NewLine();

    ImGui::SeparatorText("OCTAVE");
    ImGui::Text("Octave Control:");

    if (ImGui::Button("-")) {
        if (currentParams.octave > -2) currentParams.octave--;
    }
    ImGui::SameLine();
    ImGui::Text("%d", currentParams.octave);
    ImGui::SameLine();
    if (ImGui::Button("+")) {
        if (currentParams.octave < 1) currentParams.octave++;
    }
    ImGui::NewLine();


    // TRIGGERS (mouse click and keyboard)
    const char* keyLabels[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13" }; // Replaced musical notes by numbers
    ImGuiKey keyCodes[] = {
        ImGuiKey_A, ImGuiKey_Z, ImGuiKey_E, ImGuiKey_R,
        ImGuiKey_T, ImGuiKey_Y, ImGuiKey_U, ImGuiKey_I,
        ImGuiKey_O, ImGuiKey_P, ImGuiKey_Q, ImGuiKey_S,
        ImGuiKey_D
    };

    bool isAnyKeyPressed = false;
    for (int i = 0; i < 13; ++i) {
        ImGui::PushID(i);
        ImGui::Button(keyLabels[i], ImVec2(40, 60));
        ImGui::SameLine();
        if (ImGui::IsItemActive() || ImGui::IsKeyDown(keyCodes[i])) {
            isAnyKeyPressed = true;
            currentParams.notePressed = true;
            currentParams.noteIndex = i;
        }
        ImGui::PopID();
    }
    if (!isAnyKeyPressed) {
        currentParams.notePressed = false;
    }
    ImGui::NewLine();
    ImGui::SliderFloat("Global Volume", &currentParams.volume, 0.0f, 1.0f);


    ImGui::End();

    // SAVE CHANGES TO THE PARAMETERS
    params.setCopy(currentParams);


}
