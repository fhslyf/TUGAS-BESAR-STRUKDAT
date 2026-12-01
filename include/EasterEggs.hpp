
#pragma once

#include "EasterEgg.hpp"
#include <SDL.h>
#include <string>

// Class untuk menampilkan gambar meme anime
class ImageMemeEgg : public EasterEgg {
private:
    SDL_Texture* texture;
    std::string imagePath;
    std::string errorMessage;

public:
    explicit ImageMemeEgg(const char* path = "assets/meme.png");
    ~ImageMemeEgg();

    void renderUI(SDL_Renderer* renderer) override;
    void shutdown();
};

// Class untuk membuat garis kecepatan anime
class SpeedLinesEgg : public EasterEgg {
private:
    float animationTime;

public:
    SpeedLinesEgg();

    void renderUI(SDL_Renderer* renderer) override;
};

// Class untuk memutar efek suara
class AudioEgg : public EasterEgg {
private:
    SDL_AudioDeviceID audioDevice;
    SDL_AudioSpec audioSpec;
    Uint8* audioBuffer;
    Uint32 audioLength;
    std::string errorMessage;

public:
    explicit AudioEgg(const char* path = "assets/nani.wav");
    ~AudioEgg();

    void renderUI(SDL_Renderer* renderer) override;
    void shutdown();
};
