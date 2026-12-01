#include <iostream>
#include <fstream>
#include <SDL.h>
#include "EasterEgg.hpp"
#include "../libs/imgui/imgui.h"
#include "../libs/imgui/imgui_impl_sdl2.h"
#include "../libs/imgui/imgui_impl_sdlrenderer2.h"
#include "../include/ThemeHelper.hpp"
#include "../include/MangaUI.hpp"

namespace {
    // Cek ketersediaan file font kustom di folder assets/ sebelum dimuat
    bool fileExists(const char* path) {
        std::ifstream file(path, std::ios::binary);
        return file.good();
    }
}

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    // 1. Inisialisasi SDL2 beserta subsistem Audio untuk gimmick efek suara (.wav)
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER | SDL_INIT_GAMECONTROLLER | SDL_INIT_AUDIO) != 0) {
        std::cerr << "Error SDL_Init: " << SDL_GetError() << std::endl;
        return -1;
    }

    SDL_WindowFlags window_flags = static_cast<SDL_WindowFlags>(
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI
    );
    SDL_Window* window = SDL_CreateWindow(
        "Kamus Gimmick Wibu & Otaku Sanctuary - Kelompok 4 (Red-Black Tree)",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1200, 760, window_flags
    );

    if (!window) {
        std::cerr << "Error SDL_CreateWindow: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return -1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_ACCELERATED
    );
    if (!renderer) {
        std::cerr << "Error SDL_CreateRenderer: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    // 2. Inisialisasi Konteks Dear ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // Konfigurasi skala font HiDPI agar teks tajam & mudah dibaca di layar resolusi tinggi
    int winW = 0, winH = 0;
    int drawW = 0, drawH = 0;
    SDL_GetWindowSize(window, &winW, &winH);
    SDL_GetRendererOutputSize(renderer, &drawW, &drawH);

    float dpiScale = 1.0f;
    if (winW > 0 && drawW > 0) {
        dpiScale = static_cast<float>(drawW) / static_cast<float>(winW);
        if (dpiScale < 1.0f) dpiScale = 1.0f;
    }

    const char* candidateFonts[] = {
        "assets/manga.ttf",
        "assets/NotoSansJP-Bold.ttf",
        "assets/font.ttf"
    };
    bool customFontLoaded = false;
    for (size_t i = 0; i < sizeof(candidateFonts) / sizeof(candidateFonts[0]); ++i) {
        if (fileExists(candidateFonts[i])) {
            if (io.Fonts->AddFontFromFileTTF(candidateFonts[i], 18.0f * dpiScale) != nullptr) {
                customFontLoaded = true;
                break;
            }
        }
    }

    if (!customFontLoaded) {
        io.Fonts->AddFontDefault();
        io.FontGlobalScale = 1.25f * dpiScale;
    } else {
        io.FontGlobalScale = 1.0f;
    }

    // Terapkan tema panel manga Jepang khusus Kelompok 4
    ThemeHelper::applyMangaTheme();

    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);

    // 3. Inisialisasi Modul Utama Antarmuka Kamus Manga
    MangaUI mangaApp(renderer);

    // 4. Main Loop Aplikasi
    bool done = false;
    while (!done) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL2_ProcessEvent(&event);
            if (event.type == SDL_QUIT) {
                done = true;
            }
            if (event.type == SDL_WINDOWEVENT &&
                event.window.event == SDL_WINDOWEVENT_CLOSE &&
                event.window.windowID == SDL_GetWindowID(window)) {
                done = true;
            }
        }

        ImGui_ImplSDLRenderer2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();

        // Jendela utama memenuhi seluruh viewport dengan bingkai manga tegas
        ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
        ImGui::SetNextWindowSize(io.DisplaySize);
        ImGuiWindowFlags hostFlags =
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoBringToFrontOnFocus;

        ImGui::Begin("WibuOtakuSanctuaryHost", nullptr, hostFlags);
        mangaApp.render();
        ImGui::End();

        // Rendering ke Layar (Latar kertas manga putih keabuan)
        ImGui::Render();
        SDL_SetRenderDrawColor(renderer, 243, 240, 231, 255);
        SDL_RenderClear(renderer);
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);
    }

    // 5. Cleanup Easter Egg
    imageMeme.shutdown();
    audioEgg.shutdown();

    // 6. Cleanup Memori & Subsistem
    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();

    // 7. Cleanup SDL
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}