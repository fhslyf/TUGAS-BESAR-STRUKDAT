
#include "EasterEggs.hpp"

#include "../libs/imgui/imgui.h"

#include <cstdint>
#include <cmath>
#include <algorithm>

// Implementasi stb_image hanya boleh ada di satu file .cpp
#define STB_IMAGE_IMPLEMENTATION
#include "../libs/stb_image.h"

// ============================================================
// IMAGE MEME EGG
// ============================================================

ImageMemeEgg::ImageMemeEgg(const char* path)
    : texture(nullptr),
      imagePath(path),
      errorMessage("") {
}

ImageMemeEgg::~ImageMemeEgg() {
    shutdown();
}

void ImageMemeEgg::shutdown() {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }
}

void ImageMemeEgg::renderUI(SDL_Renderer* renderer) {
    ImGui::Begin("Anime Meme Easter Egg");

    if (texture == nullptr && errorMessage.empty()) {
        int width, height, channels;

        unsigned char* pixels = stbi_load(
            imagePath.c_str(),
            &width,
            &height,
            &channels,
            4
        );

        if (pixels != nullptr) {
            texture = SDL_CreateTexture(
                renderer,
                SDL_PIXELFORMAT_RGBA32,
                SDL_TEXTUREACCESS_STATIC,
                width,
                height
            );

            if (texture != nullptr) {
                SDL_UpdateTexture(
                    texture,
                    nullptr,
                    pixels,
                    width * 4
                );
            } else {
                errorMessage = SDL_GetError();
            }

            stbi_image_free(pixels);
        } else {
            errorMessage = stbi_failure_reason();
        }
    }

    if (texture != nullptr) {
        ImGui::Text("Meme anime berhasil dimuat!");

        ImVec2 imageSize(400, 300);

        ImGui::Image(
            (ImTextureID)(intptr_t)texture,
            imageSize
        );
    } else {
        ImGui::Text("Gambar belum dapat ditampilkan.");
        ImGui::TextWrapped("%s", errorMessage.c_str());
    }

    ImGui::End();
}

// ============================================================
// SPEED LINES EGG
// ============================================================

SpeedLinesEgg::SpeedLinesEgg()
    : animationTime(0.0f) {
}

void SpeedLinesEgg::renderUI(SDL_Renderer* renderer) {
    (void)renderer;

    ImGui::Begin("Anime Speed Lines");

    ImGui::Text("Efek garis kecepatan anime!");

    animationTime += ImGui::GetIO().DeltaTime;

    const ImVec2 area = ImVec2(500, 300);
    ImVec2 position = ImGui::GetCursorScreenPos();

    ImDrawList* drawList = ImGui::GetWindowDrawList();

    drawList->AddRectFilled(
        position,
        ImVec2(position.x + area.x, position.y + area.y),
        IM_COL32(20, 20, 30, 255)
    );

    float centerX = position.x + area.x / 2.0f;
    float centerY = position.y + area.y / 2.0f;

    for (int i = 0; i < 40; i++) {
        float angle =
            (6.28318f * i / 40.0f) +
            animationTime * 1.5f;

        float innerRadius = 25.0f;
        float outerRadius = 170.0f;

        float x1 = centerX + cosf(angle) * innerRadius;
        float y1 = centerY + sinf(angle) * innerRadius;

        float x2 = centerX + cosf(angle) * outerRadius;
        float y2 = centerY + sinf(angle) * outerRadius;

        drawList->AddLine(
            ImVec2(x1, y1),
            ImVec2(x2, y2),
            IM_COL32(255, 255, 255, 200),
            2.0f
        );
    }

    ImGui::Dummy(area);

    ImGui::End();
}

// ============================================================
// AUDIO EGG
// ============================================================

AudioEgg::AudioEgg(const char* path)
    : audioDevice(0),
      audioSpec{},
      audioBuffer(nullptr),
      audioLength(0),
      errorMessage("") {

    if (SDL_LoadWAV(
        path,
        &audioSpec,
        &audioBuffer,
        &audioLength
    ) == nullptr) {
        errorMessage = SDL_GetError();
        return;
    }

    audioDevice = SDL_OpenAudioDevice(
        nullptr,
        0,
        &audioSpec,
        nullptr,
        0
    );

    if (audioDevice == 0) {
        errorMessage = SDL_GetError();
    }
}

AudioEgg::~AudioEgg() {
    shutdown();
}

void AudioEgg::shutdown() {
    if (audioDevice != 0) {
        SDL_ClearQueuedAudio(audioDevice);
        SDL_CloseAudioDevice(audioDevice);
        audioDevice = 0;
    }

    if (audioBuffer != nullptr) {
        SDL_FreeWAV(audioBuffer);
        audioBuffer = nullptr;
    }
}

void AudioEgg::renderUI(SDL_Renderer* renderer) {
    (void)renderer;

    ImGui::Begin("Audio Easter Egg");

    ImGui::Text("Efek suara anime");

    if (audioDevice != 0 && audioBuffer != nullptr) {
        if (ImGui::Button("Putar Suara Nani?!")) {
            SDL_ClearQueuedAudio(audioDevice);

            SDL_QueueAudio(
                audioDevice,
                audioBuffer,
                audioLength
            );

            SDL_PauseAudioDevice(audioDevice, 0);
        }

        ImGui::SameLine();

        if (ImGui::Button("Stop")) {
            SDL_ClearQueuedAudio(audioDevice);
        }
    } else {
        ImGui::Text("Audio belum dapat dimuat.");
        ImGui::TextWrapped("%s", errorMessage.c_str());
    }

    ImGui::End();
}
