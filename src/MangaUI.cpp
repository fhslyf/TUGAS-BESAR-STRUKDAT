#include "../include/MangaUI.hpp"
#include <cmath>
#include <cstring>
#include <cstdio>

namespace {
    // Helper warna internal bertema manga Jepang
    constexpr ImU32 COL_INK_BLACK     = IM_COL32(15, 15, 18, 255);
    constexpr ImU32 COL_PAPER_WHITE   = IM_COL32(252, 252, 249, 255);
    constexpr ImU32 COL_PAPER_CREAM   = IM_COL32(243, 240, 231, 255);
    constexpr ImU32 COL_ANIME_RED     = IM_COL32(218, 28, 41, 255);
    constexpr ImU32 COL_ANIME_YELLOW  = IM_COL32(250, 204, 21, 255);
    constexpr ImU32 COL_HALFTONE_DOT  = IM_COL32(25, 25, 30, 38);
    constexpr ImU32 COL_SPEED_DARK    = IM_COL32(15, 15, 18, 175);
    constexpr ImU32 COL_SPEED_ACCENT  = IM_COL32(218, 28, 41, 130);

    // Menggambar pola titik halftone ala kertas komik Jepang
    void drawHalftonePattern(ImDrawList* drawList, ImVec2 minPt, ImVec2 maxPt, float spacing, float radius, ImU32 color) {
        if (spacing <= 2.0f) return;
        for (float y = minPt.y + spacing * 0.5f; y < maxPt.y; y += spacing) {
            int rowIndex = static_cast<int>((y - minPt.y) / spacing);
            float rowOffset = (rowIndex % 2 == 0) ? 0.0f : spacing * 0.5f;
            for (float x = minPt.x + spacing * 0.5f + rowOffset; x < maxPt.x; x += spacing) {
                drawList->AddCircleFilled(ImVec2(x, y), radius, color, 8);
            }
        }
    }

    // Menggambar kotak panel komik dengan bayangan tinta tegas
    void drawComicCardBox(ImDrawList* drawList, ImVec2 minPt, ImVec2 maxPt, ImU32 fillCol, ImU32 borderCol, float borderThickness = 3.0f) {
        // Bayangan solid hitam offset khas manga cetak
        drawList->AddRectFilled(
            ImVec2(minPt.x + 5.0f, minPt.y + 5.0f),
            ImVec2(maxPt.x + 5.0f, maxPt.y + 5.0f),
            COL_INK_BLACK
        );
        drawList->AddRectFilled(minPt, maxPt, fillCol);
        drawList->AddRect(minPt, maxPt, borderCol, 0.0f, 0, borderThickness);
    }
}

// ============================================================================
// 1. IMPLEMENTASI KONKRET POLIMORFISME EASTER EGG (KELOMPOK 4)
// ============================================================================

SpeedLinesEasterEgg::SpeedLinesEasterEgg(const std::string& jpText,
                                         const std::string& idText,
                                         const std::string& caption,
                                         ImU32 accent)
    : onomatopoeiaJp(jpText),
      onomatopoeiaId(idText),
      actionCaption(caption),
      accentColor(accent) {}

void SpeedLinesEasterEgg::renderUI(SDL_Renderer* renderer) {
    (void)renderer;

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 pMin = ImGui::GetWindowPos();
    ImVec2 pSize = ImGui::GetWindowSize();
    ImVec2 center(pMin.x + pSize.x * 0.5f, pMin.y + pSize.y * 0.48f);

    float t = static_cast<float>(ImGui::GetTime());
    float pulse = 1.0f + 0.07f * std::sin(t * 9.0f);

    // Ledakan starburst manga di pusat panggung
    const int spikes = 16;
    float outerR = (pSize.x < pSize.y ? pSize.x : pSize.y) * 0.30f * pulse;
    float innerR = outerR * 0.56f;
    for (int i = 0; i < spikes; ++i) {
        float a0 = (static_cast<float>(i) / static_cast<float>(spikes)) * 6.2831853f + t * 0.8f;
        float aMid = a0 + (3.1415926f / static_cast<float>(spikes));
        float a1 = a0 + (6.2831853f / static_cast<float>(spikes));

        ImVec2 pt0(center.x + std::cos(a0) * innerR, center.y + std::sin(a0) * innerR);
        ImVec2 ptTip(center.x + std::cos(aMid) * outerR, center.y + std::sin(aMid) * outerR);
        ImVec2 pt1(center.x + std::cos(a1) * innerR, center.y + std::sin(a1) * innerR);

        drawList->AddTriangleFilled(center, pt0, ptTip, accentColor);
        drawList->AddTriangleFilled(center, ptTip, pt1, COL_ANIME_YELLOW);
        drawList->AddLine(pt0, ptTip, COL_INK_BLACK, 2.5f);
        drawList->AddLine(ptTip, pt1, COL_INK_BLACK, 2.5f);
    }

    // Lingkaran dialog utama di tengah ledakan
    float badgeHalfW = pSize.x * 0.36f;
    if (badgeHalfW < 130.0f) badgeHalfW = 130.0f;
    if (badgeHalfW > 230.0f) badgeHalfW = 230.0f;
    float badgeHalfH = 54.0f;

    ImVec2 boxMin(center.x - badgeHalfW, center.y - badgeHalfH);
    ImVec2 boxMax(center.x + badgeHalfW, center.y + badgeHalfH);
    drawComicCardBox(drawList, boxMin, boxMax, COL_PAPER_WHITE, COL_INK_BLACK, 3.5f);

    // Teks onomatope Jepang & Indonesia
    ImGui::SetCursorScreenPos(ImVec2(boxMin.x + 14.0f, boxMin.y + 12.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
    ImGui::TextWrapped("%s", onomatopoeiaJp.c_str());
    ImGui::PopStyleColor();

    ImGui::SetCursorScreenPos(ImVec2(boxMin.x + 14.0f, boxMin.y + 38.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::mangaInk());
    ImGui::TextWrapped("%s", onomatopoeiaId.c_str());
    ImGui::PopStyleColor();

    // Narasi panel bagian bawah panggung
    ImVec2 capMin(pMin.x + 18.0f, pMin.y + pSize.y - 84.0f);
    ImVec2 capMax(pMin.x + pSize.x - 22.0f, pMin.y + pSize.y - 18.0f);
    drawComicCardBox(drawList, capMin, capMax, COL_ANIME_YELLOW, COL_INK_BLACK, 2.5f);

    ImGui::SetCursorScreenPos(ImVec2(capMin.x + 12.0f, capMin.y + 10.0f));
    ImGui::PushTextWrapPos(capMax.x - 12.0f);
    ImGui::TextUnformatted(actionCaption.c_str());
    ImGui::PopTextWrapPos();
}



// ----------------------------------------------------------------------------

OnomatopoeiaPopupEasterEgg::OnomatopoeiaPopupEasterEgg(const std::string& title,
                                                       const std::string& katakana,
                                                       const std::string& quote,
                                                       const std::string& tag,
                                                       bool shake)
    : shoutTitle(title),
      katakanaSub(katakana),
      dialogueQuote(quote),
      characterTag(tag),
      enableShake(shake) {}

void OnomatopoeiaPopupEasterEgg::renderUI(SDL_Renderer* renderer) {
    (void)renderer;

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 pMin = ImGui::GetWindowPos();
    ImVec2 pSize = ImGui::GetWindowSize();

    float t = static_cast<float>(ImGui::GetTime());
    float shakeX = enableShake ? std::sin(t * 42.0f) * 3.5f : 0.0f;
    float shakeY = enableShake ? std::cos(t * 37.0f) * 2.5f : 0.0f;

    // Header badge karakter/trope di pojok kiri atas panggung
    ImVec2 tagMin(pMin.x + 18.0f, pMin.y + 42.0f);
    ImVec2 tagMax(pMin.x + pSize.x - 24.0f, pMin.y + 78.0f);
    drawComicCardBox(drawList, tagMin, tagMax, COL_INK_BLACK, COL_INK_BLACK, 2.0f);

    ImGui::SetCursorScreenPos(ImVec2(tagMin.x + 12.0f, tagMin.y + 8.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeYellow());
    ImGui::TextUnformatted(characterTag.c_str());
    ImGui::PopStyleColor();

    // Gelembung teriakan onomatope bergaya komik dengan efek getar
    ImVec2 popMin(pMin.x + 26.0f + shakeX, pMin.y + 98.0f + shakeY);
    ImVec2 popMax(pMin.x + pSize.x - 30.0f + shakeX, pMin.y + pSize.y - 115.0f + shakeY);
    if (popMax.y < popMin.y + 95.0f) {
        popMax.y = popMin.y + 95.0f;
    }

    drawComicCardBox(drawList, popMin, popMax, COL_PAPER_WHITE, COL_ANIME_RED, 4.0f);
    drawHalftonePattern(drawList,
                        ImVec2(popMin.x + 6.0f, popMin.y + 6.0f),
                        ImVec2(popMax.x - 6.0f, popMax.y - 6.0f),
                        16.0f, 1.8f, COL_HALFTONE_DOT);

    // Ekor gelembung dialog (speech bubble tail) mengarah ke bawah kiri
    ImVec2 tailA(popMin.x + 48.0f, popMax.y - 1.0f);
    ImVec2 tailB(popMin.x + 82.0f, popMax.y - 1.0f);
    ImVec2 tailTip(popMin.x + 28.0f, popMax.y + 24.0f);
    drawList->AddTriangleFilled(tailA, tailB, tailTip, COL_PAPER_WHITE);
    drawList->AddLine(tailA, tailTip, COL_ANIME_RED, 3.0f);
    drawList->AddLine(tailB, tailTip, COL_ANIME_RED, 3.0f);

    ImGui::SetCursorScreenPos(ImVec2(popMin.x + 16.0f, popMin.y + 14.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
    ImGui::TextWrapped("%s  [%s]", shoutTitle.c_str(), katakanaSub.c_str());
    ImGui::PopStyleColor();

    ImGui::SetCursorScreenPos(ImVec2(popMin.x + 16.0f, popMin.y + 48.0f));
    ImGui::PushTextWrapPos(popMax.x - 16.0f);
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::mangaInk());
    ImGui::TextUnformatted(dialogueQuote.c_str());
    ImGui::PopStyleColor();
    ImGui::PopTextWrapPos();

    // Footer peringatan reaksi
    ImVec2 footMin(pMin.x + 18.0f, pMin.y + pSize.y - 68.0f);
    ImVec2 footMax(pMin.x + pSize.x - 22.0f, pMin.y + pSize.y - 18.0f);
    drawComicCardBox(drawList, footMin, footMax, COL_ANIME_YELLOW, COL_INK_BLACK, 2.5f);
    ImGui::SetCursorScreenPos(ImVec2(footMin.x + 12.0f, footMin.y + 12.0f));
    ImGui::TextUnformatted("EFEK PANEL: Pop-Up Onomatope Manga Aktif!");
}

// ----------------------------------------------------------------------------

AudioMemeEasterEgg::AudioMemeEasterEgg(const std::string& assetWavPath,
                                       const std::string& title,
                                       const std::string& banner)
    : wavPath(assetWavPath),
      sfxTitle(title),
      bannerText(banner),
      audioDevice(0),
      wavBuffer(nullptr),
      wavLength(0),
      audioLoaded(false),
      lastRenderedFrame(-100) {
    std::memset(&wavSpec, 0, sizeof(wavSpec));

    // Muat file .wav secara aman; jika file belum ada di assets/, tidak crash
    if (SDL_LoadWAV(wavPath.c_str(), &wavSpec, &wavBuffer, &wavLength) != nullptr) {
        audioDevice = SDL_OpenAudioDevice(nullptr, 0, &wavSpec, nullptr, 0);
        if (audioDevice != 0) {
            audioLoaded = true;
        } else {
            SDL_FreeWAV(wavBuffer);
            wavBuffer = nullptr;
            wavLength = 0;
        }
    }
}

AudioMemeEasterEgg::~AudioMemeEasterEgg() {
    if (audioDevice != 0) {
        SDL_CloseAudioDevice(audioDevice);
        audioDevice = 0;
    }
    if (wavBuffer != nullptr) {
        SDL_FreeWAV(wavBuffer);
        wavBuffer = nullptr;
    }
}

void AudioMemeEasterEgg::triggerPlayback() {
    if (!audioLoaded || audioDevice == 0 || wavBuffer == nullptr || wavLength == 0) {
        return;
    }
    SDL_ClearQueuedAudio(audioDevice);
    SDL_QueueAudio(audioDevice, wavBuffer, wavLength);
    SDL_PauseAudioDevice(audioDevice, 0);
}

void AudioMemeEasterEgg::renderUI(SDL_Renderer* renderer) {
    (void)renderer;

    int currentFrame = ImGui::GetFrameCount();
    if (currentFrame > lastRenderedFrame + 1) {
        triggerPlayback();
    }
    lastRenderedFrame = currentFrame;

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 pMin = ImGui::GetWindowPos();
    ImVec2 pSize = ImGui::GetWindowSize();
    float t = static_cast<float>(ImGui::GetTime());

    // Kartu utama SFX Anime
    ImVec2 cardMin(pMin.x + 20.0f, pMin.y + 44.0f);
    ImVec2 cardMax(pMin.x + pSize.x - 24.0f, pMin.y + 186.0f);
    drawComicCardBox(drawList, cardMin, cardMax, COL_PAPER_WHITE, COL_INK_BLACK, 3.0f);

    ImGui::SetCursorScreenPos(ImVec2(cardMin.x + 14.0f, cardMin.y + 12.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
    ImGui::Text("SOUND EFFECT GIMMICK: %s", sfxTitle.c_str());
    ImGui::PopStyleColor();

    // Visualizer gelombang suara anime (18 batang equalizer dinamis)
    float barAreaLeft = cardMin.x + 16.0f;
    float barAreaBottom = cardMax.y - 16.0f;
    float barAreaWidth = (cardMax.x - cardMin.x) - 32.0f;
    const int numBars = 18;
    float barStep = barAreaWidth / static_cast<float>(numBars);

    for (int i = 0; i < numBars; ++i) {
        float phase = t * 7.5f + static_cast<float>(i) * 0.55f;
        float h = 14.0f + 38.0f * std::fabs(std::sin(phase));
        ImVec2 bMin(barAreaLeft + static_cast<float>(i) * barStep + 2.0f, barAreaBottom - h);
        ImVec2 bMax(barAreaLeft + static_cast<float>(i + 1) * barStep - 2.0f, barAreaBottom);
        ImU32 barCol = (i % 2 == 0) ? COL_ANIME_RED : COL_ANIME_YELLOW;
        drawList->AddRectFilled(bMin, bMax, barCol);
        drawList->AddRect(bMin, bMax, COL_INK_BLACK, 0.0f, 0, 1.5f);
    }

    // Tombol kontrol putar ulang audio + indikator status file .wav
    ImGui::SetCursorScreenPos(ImVec2(pMin.x + 20.0f, cardMax.y + 14.0f));
    if (ImGui::Button("PUTAR ULANG SFX (.WAV)", ImVec2(220.0f, 36.0f))) {
        triggerPlayback();
    }

    ImGui::SetCursorScreenPos(ImVec2(pMin.x + 20.0f, cardMax.y + 58.0f));
    if (audioLoaded) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.05f, 0.45f, 0.12f, 1.00f));
        ImGui::TextWrapped("[AUDIO READY] Memutar aset: %s", wavPath.c_str());
        ImGui::PopStyleColor();
    } else {
        ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
        ImGui::TextWrapped("[SAFE FALLBACK] File '%s' belum ada di folder assets/. Simulasi visual aktif tanpa error!", wavPath.c_str());
        ImGui::PopStyleColor();
    }

    // Banner meme ikonik "<= To Be Continued" di bagian bawah panggung
    ImVec2 banMin(pMin.x + 20.0f, pMin.y + pSize.y - 76.0f);
    ImVec2 banMax(pMin.x + pSize.x - 24.0f, pMin.y + pSize.y - 20.0f);
    drawComicCardBox(drawList, banMin, banMax, COL_ANIME_YELLOW, COL_INK_BLACK, 3.0f);

    // Panah retro JoJo di dalam banner
    float arrowY = (banMin.y + banMax.y) * 0.5f;
    drawList->AddTriangleFilled(
        ImVec2(banMin.x + 14.0f, arrowY),
        ImVec2(banMin.x + 34.0f, arrowY - 12.0f),
        ImVec2(banMin.x + 34.0f, arrowY + 12.0f),
        COL_INK_BLACK
    );
    drawList->AddRectFilled(
        ImVec2(banMin.x + 34.0f, arrowY - 5.0f),
        ImVec2(banMin.x + 62.0f, arrowY + 5.0f),
        COL_INK_BLACK
    );

    ImGui::SetCursorScreenPos(ImVec2(banMin.x + 74.0f, banMin.y + 15.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::mangaInk());
    ImGui::TextUnformatted(bannerText.c_str());
    ImGui::PopStyleColor();
}

void AudioMemeEasterEgg::stop() {
    if (audioLoaded && audioDevice != 0) {
        SDL_PauseAudioDevice(audioDevice, 1);
        SDL_ClearQueuedAudio(audioDevice);
    }
    lastRenderedFrame = -100;
}
// ----------------------------------------------------------------------------

MangaCharacterCardEasterEgg::MangaCharacterCardEasterEgg(const std::string& assetBmpPath,
                                                         const std::string& header,
                                                         const std::string& reaction,
                                                         const std::string& badge,
                                                         ImU32 aura)
    : bmpAssetPath(assetBmpPath),
      cardHeader(header),
      reactionLine(reaction),
      moodBadge(badge),
      auraColor(aura),
      loadedTexture(nullptr),
      texWidth(0),
      texHeight(0),
      textureAttempted(false) {}

MangaCharacterCardEasterEgg::~MangaCharacterCardEasterEgg() {
    if (loadedTexture != nullptr) {
        SDL_DestroyTexture(loadedTexture);
        loadedTexture = nullptr;
    }
}

void MangaCharacterCardEasterEgg::ensureTextureLoaded(SDL_Renderer* renderer) {
    if (textureAttempted || renderer == nullptr || bmpAssetPath.empty()) {
        return;
    }
    textureAttempted = true;

    SDL_Surface* surface = SDL_LoadBMP(bmpAssetPath.c_str());
    if (surface != nullptr) {
        texWidth = surface->w;
        texHeight = surface->h;
        loadedTexture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }
}

void MangaCharacterCardEasterEgg::renderUI(SDL_Renderer* renderer) {
    ensureTextureLoaded(renderer);

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 pMin = ImGui::GetWindowPos();
    ImVec2 pSize = ImGui::GetWindowSize();
    float t = static_cast<float>(ImGui::GetTime());

    // Header badge karakter
    ImVec2 headMin(pMin.x + 20.0f, pMin.y + 42.0f);
    ImVec2 headMax(pMin.x + pSize.x - 24.0f, pMin.y + 80.0f);
    drawComicCardBox(drawList, headMin, headMax, auraColor, COL_INK_BLACK, 3.0f);

    ImGui::SetCursorScreenPos(ImVec2(headMin.x + 12.0f, headMin.y + 9.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::mangaInk());
    ImGui::Text("%s  |  %s", cardHeader.c_str(), moodBadge.c_str());
    ImGui::PopStyleColor();

    // Bingkai potret karakter manga di tengah panggung
    ImVec2 frameMin(pMin.x + 36.0f, pMin.y + 96.0f);
    ImVec2 frameMax(pMin.x + pSize.x - 40.0f, pMin.y + pSize.y - 106.0f);
    if (frameMax.y < frameMin.y + 120.0f) {
        frameMax.y = frameMin.y + 120.0f;
    }
    drawComicCardBox(drawList, frameMin, frameMax, COL_PAPER_WHITE, COL_INK_BLACK, 3.0f);

    if (loadedTexture != nullptr && texWidth > 0 && texHeight > 0) {
        float availW = (frameMax.x - frameMin.x) - 20.0f;
        float availH = (frameMax.y - frameMin.y) - 20.0f;
        float scaleX = availW / static_cast<float>(texWidth);
        float scaleY = availH / static_cast<float>(texHeight);
        float scale = (scaleX < scaleY) ? scaleX : scaleY;
        float drawW = static_cast<float>(texWidth) * scale;
        float drawH = static_cast<float>(texHeight) * scale;

        ImVec2 imgPos(
            frameMin.x + ((frameMax.x - frameMin.x) - drawW) * 0.5f,
            frameMin.y + ((frameMax.y - frameMin.y) - drawH) * 0.5f
        );
        ImGui::SetCursorScreenPos(imgPos);
        ImGui::Image((ImTextureID)(uintptr_t)loadedTexture, ImVec2(drawW, drawH));
    } else {
        // Ilustrasi vektor Chibi Manga Otaku/Waifu ekspresif menggunakan ImDrawList
        ImVec2 c((frameMin.x + frameMax.x) * 0.5f, (frameMin.y + frameMax.y) * 0.5f + 4.0f);
        float bob = std::sin(t * 4.5f) * 3.0f;
        c.y += bob;

        // Aura lingkaran di belakang kepala chibi
        drawList->AddCircleFilled(c, 56.0f, auraColor, 24);
        drawList->AddCircle(c, 56.0f, COL_INK_BLACK, 24, 2.5f);

        // Siluet rambut anime runcing
        drawList->AddTriangleFilled(
            ImVec2(c.x - 44.0f, c.y - 6.0f),
            ImVec2(c.x - 22.0f, c.y - 54.0f),
            ImVec2(c.x - 4.0f, c.y - 26.0f),
            COL_INK_BLACK
        );
        drawList->AddTriangleFilled(
            ImVec2(c.x - 12.0f, c.y - 28.0f),
            ImVec2(c.x + 2.0f, c.y - 62.0f),
            ImVec2(c.x + 18.0f, c.y - 28.0f),
            COL_INK_BLACK
        );
        drawList->AddTriangleFilled(
            ImVec2(c.x + 8.0f, c.y - 26.0f),
            ImVec2(c.x + 28.0f, c.y - 52.0f),
            ImVec2(c.x + 44.0f, c.y - 6.0f),
            COL_INK_BLACK
        );

        // Wajah chibi putih kertas manga
        drawList->AddCircleFilled(ImVec2(c.x, c.y + 4.0f), 34.0f, COL_PAPER_WHITE, 24);
        drawList->AddCircle(ImVec2(c.x, c.y + 4.0f), 34.0f, COL_INK_BLACK, 24, 2.5f);

        // Mata anime ekspresif (> <)
        drawList->AddLine(ImVec2(c.x - 20.0f, c.y - 4.0f), ImVec2(c.x - 10.0f, c.y + 2.0f), COL_INK_BLACK, 3.0f);
        drawList->AddLine(ImVec2(c.x - 20.0f, c.y + 8.0f), ImVec2(c.x - 10.0f, c.y + 2.0f), COL_INK_BLACK, 3.0f);

        drawList->AddLine(ImVec2(c.x + 20.0f, c.y - 4.0f), ImVec2(c.x + 10.0f, c.y + 2.0f), COL_INK_BLACK, 3.0f);
        drawList->AddLine(ImVec2(c.x + 20.0f, c.y + 8.0f), ImVec2(c.x + 10.0f, c.y + 2.0f), COL_INK_BLACK, 3.0f);

        // Rona pipi merah anime
        drawList->AddLine(ImVec2(c.x - 24.0f, c.y + 12.0f), ImVec2(c.x - 18.0f, c.y + 16.0f), COL_ANIME_RED, 2.0f);
        drawList->AddLine(ImVec2(c.x - 18.0f, c.y + 12.0f), ImVec2(c.x - 12.0f, c.y + 16.0f), COL_ANIME_RED, 2.0f);
        drawList->AddLine(ImVec2(c.x + 12.0f, c.y + 12.0f), ImVec2(c.x + 18.0f, c.y + 16.0f), COL_ANIME_RED, 2.0f);
        drawList->AddLine(ImVec2(c.x + 18.0f, c.y + 12.0f), ImVec2(c.x + 24.0f, c.y + 16.0f), COL_ANIME_RED, 2.0f);

        // Mulut kucing chibi ('w')
        drawList->AddCircle(ImVec2(c.x - 4.0f, c.y + 17.0f), 4.0f, COL_INK_BLACK, 12, 2.0f);
        drawList->AddCircle(ImVec2(c.x + 4.0f, c.y + 17.0f), 4.0f, COL_INK_BLACK, 12, 2.0f);
    }

    // Kotak dialog reaksi di bagian bawah panggung
    ImVec2 botMin(pMin.x + 20.0f, pMin.y + pSize.y - 92.0f);
    ImVec2 botMax(pMin.x + pSize.x - 24.0f, pMin.y + pSize.y - 18.0f);
    drawComicCardBox(drawList, botMin, botMax, COL_PAPER_CREAM, COL_INK_BLACK, 2.5f);

    ImGui::SetCursorScreenPos(ImVec2(botMin.x + 12.0f, botMin.y + 10.0f));
    ImGui::PushTextWrapPos(botMax.x - 12.0f);
    ImGui::TextUnformatted(reactionLine.c_str());
    ImGui::PopTextWrapPos();
}

VideoSequenceEasterEgg::VideoSequenceEasterEgg(const std::string& frameDir,
                                               const std::string& assetWavPath,
                                               const std::string& header,
                                               const std::string& caption,
                                               float targetFps)
    : frameDirectory(frameDir),
      wavPath(assetWavPath),
      headerTitle(header),
      captionText(caption),
      fps(targetFps > 0.0f ? targetFps : 24.0f),
      probedFrames(false),
      currentTexture(nullptr),
      texWidth(0),
      texHeight(0),
      currentFrameIndex(-1),
      playbackStartTime(0.0),
      lastRenderedFrame(-100),
      audioDevice(0),
      wavBuffer(nullptr),
      wavLength(0),
      audioLoaded(false) {
    std::memset(&wavSpec, 0, sizeof(wavSpec));

    if (!wavPath.empty() &&
        SDL_LoadWAV(wavPath.c_str(), &wavSpec, &wavBuffer, &wavLength) != nullptr) {
        audioDevice = SDL_OpenAudioDevice(nullptr, 0, &wavSpec, nullptr, 0);
        if (audioDevice != 0) {
            audioLoaded = true;
        } else {
            SDL_FreeWAV(wavBuffer);
            wavBuffer = nullptr;
            wavLength = 0;
        }
    }
}

VideoSequenceEasterEgg::~VideoSequenceEasterEgg() {
    if (currentTexture != nullptr) {
        SDL_DestroyTexture(currentTexture);
        currentTexture = nullptr;
    }
    if (audioDevice != 0) {
        SDL_CloseAudioDevice(audioDevice);
        audioDevice = 0;
    }
    if (wavBuffer != nullptr) {
        SDL_FreeWAV(wavBuffer);
        wavBuffer = nullptr;
    }
}

void VideoSequenceEasterEgg::probeFrameFiles() {
    if (probedFrames) return;
    probedFrames = true;

    char pathBuf[512];
    for (int i = 1; i <= 1500; ++i) {
        std::snprintf(pathBuf, sizeof(pathBuf), "%s/frame_%04d.bmp", frameDirectory.c_str(), i);
        FILE* f = std::fopen(pathBuf, "rb");
        if (f == nullptr) {
            break;
        }
        std::fclose(f);
        framePaths.emplace_back(pathBuf);
    }
}

void VideoSequenceEasterEgg::loadFrameTexture(SDL_Renderer* renderer, int index) {
    if (renderer == nullptr || index < 0 || static_cast<size_t>(index) >= framePaths.size()) {
        return;
    }
    if (index == currentFrameIndex && currentTexture != nullptr) {
        return;
    }

    SDL_Surface* surface = SDL_LoadBMP(framePaths[index].c_str());
    if (surface != nullptr) {
        if (currentTexture != nullptr) {
            SDL_DestroyTexture(currentTexture);
            currentTexture = nullptr;
        }
        texWidth = surface->w;
        texHeight = surface->h;
        currentTexture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
        currentFrameIndex = index;
    }
}

void VideoSequenceEasterEgg::triggerAudio() {
    if (!audioLoaded || audioDevice == 0 || wavBuffer == nullptr || wavLength == 0) {
        return;
    }
    SDL_ClearQueuedAudio(audioDevice);
    SDL_QueueAudio(audioDevice, wavBuffer, wavLength);
    SDL_PauseAudioDevice(audioDevice, 0);
}

void VideoSequenceEasterEgg::renderUI(SDL_Renderer* renderer) {
    probeFrameFiles();

    int imFrame = ImGui::GetFrameCount();
    double now = ImGui::GetTime();
    if (imFrame > lastRenderedFrame + 1) {
        playbackStartTime = now;
        currentFrameIndex = -1;
        triggerAudio();
    }
    lastRenderedFrame = imFrame;

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 pMin = ImGui::GetWindowPos();
    ImVec2 pSize = ImGui::GetWindowSize();

    // Header badge Opening
    ImVec2 headMin(pMin.x + 20.0f, pMin.y + 42.0f);
    ImVec2 headMax(pMin.x + pSize.x - 24.0f, pMin.y + 80.0f);
    drawComicCardBox(drawList, headMin, headMax, COL_ANIME_YELLOW, COL_INK_BLACK, 3.0f);

    ImGui::SetCursorScreenPos(ImVec2(headMin.x + 12.0f, headMin.y + 9.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::mangaInk());
    ImGui::Text("%s  |  %d FPS", headerTitle.c_str(), static_cast<int>(fps));
    ImGui::PopStyleColor();

    // Bingkai layar pemutar video
    ImVec2 frameMin(pMin.x + 28.0f, pMin.y + 94.0f);
    ImVec2 frameMax(pMin.x + pSize.x - 32.0f, pMin.y + pSize.y - 98.0f);
    if (frameMax.y < frameMin.y + 130.0f) {
        frameMax.y = frameMin.y + 130.0f;
    }
    drawComicCardBox(drawList, frameMin, frameMax, COL_INK_BLACK, COL_INK_BLACK, 3.0f);

    if (!framePaths.empty()) {
        double elapsed = now - playbackStartTime;
        if (elapsed < 0.0) elapsed = 0.0;
        int targetIdx = static_cast<int>(elapsed * static_cast<double>(fps)) % static_cast<int>(framePaths.size());
        loadFrameTexture(renderer, targetIdx);

        if (currentTexture != nullptr && texWidth > 0 && texHeight > 0) {
            float availW = (frameMax.x - frameMin.x) - 12.0f;
            float availH = (frameMax.y - frameMin.y) - 12.0f;
            float scaleX = availW / static_cast<float>(texWidth);
            float scaleY = availH / static_cast<float>(texHeight);
            float scale = (scaleX < scaleY) ? scaleX : scaleY;
            float drawW = static_cast<float>(texWidth) * scale;
            float drawH = static_cast<float>(texHeight) * scale;

            ImVec2 imgPos(
                frameMin.x + ((frameMax.x - frameMin.x) - drawW) * 0.5f,
                frameMin.y + ((frameMax.y - frameMin.y) - drawH) * 0.5f
            );
            ImGui::SetCursorScreenPos(imgPos);
            ImGui::Image((ImTextureID)(uintptr_t)currentTexture, ImVec2(drawW, drawH));
        }
    } else {
        ImGui::SetCursorScreenPos(ImVec2(frameMin.x + 16.0f, frameMin.y + 20.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        ImGui::PushTextWrapPos(frameMax.x - 16.0f);
        ImGui::Text("Belum ada frame di '%s/frame_0001.bmp'.\nEkstrak video dengan ffmpeg -vf fps=24 terlebih dahulu!",
                    frameDirectory.c_str());
        ImGui::PopTextWrapPos();
        ImGui::PopStyleColor();
    }

    // Narasi bawah
    ImVec2 capMin(pMin.x + 20.0f, pMin.y + pSize.y - 84.0f);
    ImVec2 capMax(pMin.x + pSize.x - 24.0f, pMin.y + pSize.y - 18.0f);
    drawComicCardBox(drawList, capMin, capMax, COL_PAPER_WHITE, COL_INK_BLACK, 2.5f);

    ImGui::SetCursorScreenPos(ImVec2(capMin.x + 12.0f, capMin.y + 10.0f));
    ImGui::PushTextWrapPos(capMax.x - 12.0f);
    ImGui::TextUnformatted(captionText.c_str());
    ImGui::PopTextWrapPos();
}

void VideoSequenceEasterEgg::stop() {
    if (audioLoaded && audioDevice != 0) {
        SDL_PauseAudioDevice(audioDevice, 1);
        SDL_ClearQueuedAudio(audioDevice);
    }
    lastRenderedFrame = -100;
}
// ============================================================================
// 2. IMPLEMENTASI RED-BLACK TREE MANDIRI (FALLBACK, AUTOCOMPLETE & VISUALIZER)
// ============================================================================

std::string RbtInspectorTree::normalizeKey(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\n' || s[start] == '\r')) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\n' || s[end - 1] == '\r')) {
        --end;
    }
    std::string out;
    out.reserve(end - start);
    for (size_t i = start; i < end; ++i) {
        char c = s[i];
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
        out.push_back(c);
    }
    return out;
}

RbtInspectorTree::RbtInspectorTree() : root(nullptr) {}

RbtInspectorTree::~RbtInspectorTree() {
    destroySubtree(root);
    root = nullptr;
}

void RbtInspectorTree::destroySubtree(RbtVisualNode* node) {
    if (node == nullptr) return;
    destroySubtree(node->left);
    destroySubtree(node->right);
    delete node;
}

void RbtInspectorTree::leftRotate(RbtVisualNode* x) {
    if (x == nullptr || x->right == nullptr) return;
    RbtVisualNode* y = x->right;
    x->right = y->left;
    if (y->left != nullptr) {
        y->left->parent = x;
    }
    y->parent = x->parent;
    if (x->parent == nullptr) {
        root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    y->left = x;
    x->parent = y;
}

void RbtInspectorTree::rightRotate(RbtVisualNode* y) {
    if (y == nullptr || y->left == nullptr) return;
    RbtVisualNode* x = y->left;
    y->left = x->right;
    if (x->right != nullptr) {
        x->right->parent = y;
    }
    x->parent = y->parent;
    if (y->parent == nullptr) {
        root = x;
    } else if (y == y->parent->left) {
        y->parent->left = x;
    } else {
        y->parent->right = x;
    }
    x->right = y;
    y->parent = x;
}

void RbtInspectorTree::insertFixup(RbtVisualNode* z) {
    while (z != root && z->parent != nullptr && z->parent->color == RED) {
        RbtVisualNode* parent = z->parent;
        RbtVisualNode* grandparent = parent->parent;
        if (grandparent == nullptr) break;

        if (parent == grandparent->left) {
            RbtVisualNode* uncle = grandparent->right;
            if (uncle != nullptr && uncle->color == RED) {
                parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                z = grandparent;
            } else {
                if (z == parent->right) {
                    z = parent;
                    leftRotate(z);
                    parent = z->parent;
                    grandparent = (parent != nullptr) ? parent->parent : nullptr;
                }
                if (parent != nullptr) parent->color = BLACK;
                if (grandparent != nullptr) {
                    grandparent->color = RED;
                    rightRotate(grandparent);
                }
            }
        } else {
            RbtVisualNode* uncle = grandparent->left;
            if (uncle != nullptr && uncle->color == RED) {
                parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                z = grandparent;
            } else {
                if (z == parent->left) {
                    z = parent;
                    rightRotate(z);
                    parent = z->parent;
                    grandparent = (parent != nullptr) ? parent->parent : nullptr;
                }
                if (parent != nullptr) parent->color = BLACK;
                if (grandparent != nullptr) {
                    grandparent->color = RED;
                    leftRotate(grandparent);
                }
            }
        }
    }
    if (root != nullptr) {
        root->color = BLACK;
    }
}

void RbtInspectorTree::insert(const std::string& key, const std::string& translation, EasterEgg* gimmick) {
    std::string norm = normalizeKey(key);
    if (norm.empty()) return;

    RbtVisualNode* parent = nullptr;
    RbtVisualNode* curr = root;
    while (curr != nullptr) {
        parent = curr;
        if (norm == curr->key) {
            curr->translation = translation;
            if (gimmick != nullptr) {
                curr->gimmick = gimmick;
            }
            return;
        } else if (norm < curr->key) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }

    RbtVisualNode* node = new RbtVisualNode(norm, translation, gimmick);
    node->parent = parent;
    if (parent == nullptr) {
        root = node;
    } else if (norm < parent->key) {
        parent->left = node;
    } else {
        parent->right = node;
    }

    insertFixup(node);
}

bool RbtInspectorTree::search(const std::string& key,
                              std::string& outTranslation,
                              EasterEgg*& outGimmick,
                              Color* outNodeColor) const {
    std::string norm = normalizeKey(key);
    if (norm.empty()) return false;

    RbtVisualNode* curr = root;
    while (curr != nullptr) {
        if (norm == curr->key) {
            outTranslation = curr->translation;
            outGimmick = curr->gimmick;
            if (outNodeColor != nullptr) {
                *outNodeColor = curr->color;
            }
            return true;
        } else if (norm < curr->key) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return false;
}

void RbtInspectorTree::collectPrefixInOrder(RbtVisualNode* node,
                                            const std::string& prefix,
                                            std::vector<std::string>& outSuggestions,
                                            size_t maxResults) const {
    if (node == nullptr || outSuggestions.size() >= maxResults) return;

    collectPrefixInOrder(node->left, prefix, outSuggestions, maxResults);
    if (outSuggestions.size() >= maxResults) return;

    if (node->key.size() >= prefix.size() && node->key.compare(0, prefix.size(), prefix) == 0) {
        outSuggestions.push_back(node->key);
    }

    collectPrefixInOrder(node->right, prefix, outSuggestions, maxResults);
}

void RbtInspectorTree::getAutocompleteSuggestions(const std::string& prefix,
                                                  std::vector<std::string>& outSuggestions,
                                                  size_t maxResults) const {
    outSuggestions.clear();
    std::string normPrefix = normalizeKey(prefix);
    if (normPrefix.empty()) return;
    collectPrefixInOrder(root, normPrefix, outSuggestions, maxResults);
}

void RbtInspectorTree::collectAllInOrder(RbtVisualNode* node,
                                         std::vector<const RbtVisualNode*>& outNodes) const {
    if (node == nullptr) return;
    collectAllInOrder(node->left, outNodes);
    outNodes.push_back(node);
    collectAllInOrder(node->right, outNodes);
}

void RbtInspectorTree::getAllNodesInOrder(std::vector<const RbtVisualNode*>& outNodes) const {
    outNodes.clear();
    collectAllInOrder(root, outNodes);
}

int RbtInspectorTree::countNodes(RbtVisualNode* node) const {
    if (node == nullptr) return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

int RbtInspectorTree::computeBlackHeight(RbtVisualNode* node) const {
    if (node == nullptr) return 1; // Daun NIL dihitung 1 node hitam
    int leftBH = computeBlackHeight(node->left);
    int rightBH = computeBlackHeight(node->right);
    if (leftBH == 0 || rightBH == 0 || leftBH != rightBH) {
        return 0;
    }
    return leftBH + (node->color == BLACK ? 1 : 0);
}

bool RbtInspectorTree::checkNoRedRedViolation(RbtVisualNode* node) const {
    if (node == nullptr) return true;
    if (node->color == RED) {
        if ((node->left != nullptr && node->left->color == RED) ||
            (node->right != nullptr && node->right->color == RED)) {
            return false;
        }
    }
    return checkNoRedRedViolation(node->left) && checkNoRedRedViolation(node->right);
}

// ============================================================================
// 3. IMPLEMENTASI MANGA UI (KELOMPOK 4: WIBU & OTAKU SANCTUARY)
// ============================================================================

MangaUI::MangaUI(SDL_Renderer* sdlRenderer)
    : renderer(sdlRenderer),
      isWibuToIndo(true),
      activeGimmick(nullptr),
      activeNodeColor(BLACK),
      hasSearched(false),
      isFound(false),
      isEmptyInputWarning(false),
      usingFallbackSearch(false),
      activeTabIndex(0),
      visualizerDirectionIndex(0),
      visualizerZoom(1.0f) {
    std::memset(searchInput, 0, sizeof(searchInput));
    initializeDictionaryAndGimmicks();
}

MangaUI::~MangaUI() {
    activeGimmick = nullptr;
    for (size_t i = 0; i < gimmickPool.size(); ++i) {
        delete gimmickPool[i];
    }
    gimmickPool.clear();
}

std::string MangaUI::trimAndLower(const std::string& raw) {
    size_t start = 0;
    while (start < raw.size() && (raw[start] == ' ' || raw[start] == '\t' || raw[start] == '\n' || raw[start] == '\r')) {
        ++start;
    }
    size_t end = raw.size();
    while (end > start && (raw[end - 1] == ' ' || raw[end - 1] == '\t' || raw[end - 1] == '\n' || raw[end - 1] == '\r')) {
        --end;
    }
    std::string result;
    result.reserve(end - start);
    for (size_t i = start; i < end; ++i) {
        char c = raw[i];
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
        result.push_back(c);
    }
    return result;
}

void MangaUI::initializeDictionaryAndGimmicks() {
    // 1. Muat kosakata dasar ke pohon RedBlackTree bawaan repositori
    loadVocabulary(wibuToIndoTree, indoToWibuTree);

    // 2. Bangun instance polimorfik EasterEgg* untuk masing-masing kategori kosakata
    EasterEgg* eggIsekai = new SpeedLinesEasterEgg(
        "TRUCK-KUN INCOMING!!  (ドゴォォォン!!)",
        "PORTAL DUNIA LAIN TERBUKA!",
        "Kamu bereinkarnasi di dunia pedang & sihir dengan status Cheat Level 999!"
    );
    EasterEgg* eggTsundere = new OnomatopoeiaPopupEasterEgg(
        "B-BAKA!! JANGAN SALAH PAHAM!",
        "ツンデレ発動",
        "\"Aku cuma kebetulan lewat dan bawa bekal lebih! Bukan berarti aku peduli padamu, tahu!!\"",
        "ARCHETYPE: TSUNDERE CLASSIC",
        true
    );
    EasterEgg* eggNakama = new SpeedLinesEasterEgg(
        "ORE-TACHI WA NAKAMA DA!! (仲間だ!!)",
        "IKATAN PERSAHABATAN SEJATI!",
        "Kekuatan persahabatan membalikkan keadaan di babak klimaks pertarungan!"
    );
    EasterEgg* eggChuuni = new OnomatopoeiaPopupEasterEgg(
        "DARK FLAME MASTER AWAKENS!!",
        "邪王真眼・発動!",
        "\"Perban di tangan kananku ini menyegel naga kegelapan yang tertidur sejak era kuno!\"",
        "SYNDROME: CHUUNIBYOU LEVEL MAX",
        true
    );
    EasterEgg* eggSenpai = new SpeedLinesEasterEgg(
        "SENPAI NOTICE ME!! (先輩!!)",
        "AURA KAKAK TINGKAT KARISMATIK!",
        "Senpai menoleh dengan kilauan bunga sakura dan efek angin musim semi."
    );
    EasterEgg* eggKouhai = new MangaCharacterCardEasterEgg(
        "assets/kouhai.bmp",
        "KOUHAI SANCTUARY",
        "\"Senpai, tolong ajari aku cara menyeimbangkan Red-Black Tree hari ini ya!\"",
        "ROLE: ADIK TINGKAT",
        COL_ANIME_YELLOW
    );
    EasterEgg* eggWibu = new MangaCharacterCardEasterEgg(
        "assets/wibu.bmp",
        "ULTIMATE WIBU ARCHIVE",
        "Koleksi figure rapi, playlist lagu anime hafal di luar kepala, dan siap maraton 24 episode!",
        "STATUS: CITIZEN OF AKIHABARA",
        COL_ANIME_YELLOW
    );
    EasterEgg* eggOtaku = new MangaCharacterCardEasterEgg(
        "assets/otaku.bmp",
        "OTAKU LORE ENCYCLOPEDIA",
        "Dedikasi tingkat tinggi menganalisis detail frame manga, seiyuu, dan studio animasi.",
        "STATUS: VETERAN COLLECTOR",
        COL_ANIME_YELLOW
    );
    EasterEgg* eggWaifu = new MangaCharacterCardEasterEgg(
        "assets/waifu.bmp",
        "WAIFU HALL OF FAME",
        "Karakter favorit sepanjang masa telah dipilih! Hati-hati jangan sampai ganti setiap musim!",
        "2D DEVOTION: 100%",
        IM_COL32(255, 182, 193, 255)
    );
    EasterEgg* eggHusbu = new MangaCharacterCardEasterEgg(
        "assets/husbu.bmp",
        "HUSBU HALL OF FAME",
        "Aura karakter pria ikonik bersinar terang lengkap dengan efek kelopak mawar di latar!",
        "CHARISMA: SSS+",
        IM_COL32(173, 216, 230, 255)
    );
    EasterEgg* eggNani = new AudioMemeEasterEgg(
        "assets/nani.wav",
        "\"NANI?!\" (OMAE WA MOU SHINDEIRU)",
        "TO BE CONTINUED...  ==>  [NANI?!]"
    );
    EasterEgg* eggJojo = new AudioMemeEasterEgg(
        "assets/to_be_continued.wav",
        "ROUNDABOUT - CLIFFHANGER EPISODE",
        "<=  To Be Continued  |  KELOMPOK 4"
    );
    EasterEgg* eggYandere = new OnomatopoeiaPopupEasterEgg(
        "NE~ KIMI WA WATASHI DAKE NO MONO...",
        "ヤンデレモード",
        "\"Kamu tidak perlu bicara dengan siapa pun lagi selain aku, kan? Hehehe...\"",
        "WARNING: YANDERE OBSESSION",
        true
    );
    EasterEgg* eggKuudere = new OnomatopoeiaPopupEasterEgg(
        "...SOUKA. (BEGITU YA.)",
        "クーデレ・冷静",
        "Ekspresi wajah tetap datar 0%, namun diam-diam selalu membantu dari belakang layar.",
        "ARCHETYPE: KUUDERE ICE",
        false
    );
    EasterEgg* eggDandere = new OnomatopoeiaPopupEasterEgg(
        "A-ANO... ETO...",
        "ダンデレ・照れ",
        "Suara nyaris tak terdengar di keramaian, tetapi sangat hangat saat berdua.",
        "ARCHETYPE: DANDERE SHY",
        false
    );
    EasterEgg* eggGacha = new AudioMemeEasterEgg(
        "assets/gacha.wav",
        "SSR RAINBOW PULL! (GACHA BLESSING)",
        "RATE-UP IS REAL!  ==>  [SSR PULL]"
    );
    EasterEgg* eggMangaka = new MangaCharacterCardEasterEgg(
        "assets/mangaka.bmp",
        "MANGAKA STUDIO DESK",
        "Kejar deadline naskah mingguan dengan pena G-Pen, tinta hitam, dan kopi hitam pekat!",
        "CREATOR: MANGA ARTIST",
        COL_ANIME_YELLOW
    );
    EasterEgg* eggSeiyuu = new MangaCharacterCardEasterEgg(
        "assets/seiyuu.bmp",
        "SEIYUU RECORDING BOOTH",
        "Menghidupkan jiwa setiap karakter anime lewat modulasi vokal dan emosi luar biasa.",
        "VOICE: JAPANESE VA",
        COL_ANIME_YELLOW
    );
    EasterEgg* eggCosplay = new MangaCharacterCardEasterEgg(
        "assets/cosplay.bmp",
        "COSPLAY STAGE SPOTLIGHT",
        "Kostum, wig, dan prop detail siap tampil memukau di panggung event Jejepangan!",
        "CRAFT: COSTUME PLAY",
        COL_ANIME_YELLOW
    );
    EasterEgg* eggOpening = new VideoSequenceEasterEgg(
        "assets/opening",
        "assets/opening/audio.wav",
        "ANIME OPENING 90 SECONDS!! (主題歌!!)",
        "Semua karakter berlari ke arah matahari terbit sambil menampilkan bocoran arc baru!",
        24.0f
    );
    // Simpan seluruh pointer ke pool agar dibersihkan rapi pada destruktor
    gimmickPool.push_back(eggIsekai);
    gimmickPool.push_back(eggTsundere);
    gimmickPool.push_back(eggNakama);
    gimmickPool.push_back(eggChuuni);
    gimmickPool.push_back(eggSenpai);
    gimmickPool.push_back(eggKouhai);
    gimmickPool.push_back(eggWibu);
    gimmickPool.push_back(eggOtaku);
    gimmickPool.push_back(eggWaifu);
    gimmickPool.push_back(eggHusbu);
    gimmickPool.push_back(eggNani);
    gimmickPool.push_back(eggJojo);
    gimmickPool.push_back(eggYandere);
    gimmickPool.push_back(eggKuudere);
    gimmickPool.push_back(eggDandere);
    gimmickPool.push_back(eggGacha);
    gimmickPool.push_back(eggMangaka);
    gimmickPool.push_back(eggSeiyuu);
    gimmickPool.push_back(eggCosplay);
    gimmickPool.push_back(eggOpening);

    struct DictEntryInit {
        const char* wibuKey;
        const char* indoMeaning;
        const char* indoKey;
        const char* wibuMeaning;
        EasterEgg* gimmick;
    };

    const DictEntryInit entries[] = {
        {"isekai",     "Dunia lain / genre anime berpindah ke dunia fantasi",             "dunia lain",        "Isekai (genre berpindah ke dunia fantasi)",              eggIsekai},
        {"tsundere",   "Karakter yang bersikap galak/dingin di luar tapi perhatian",      "galak tapi sayang", "Tsundere (sikap jual mahal tapi peduli)",                eggTsundere},
        {"nakama",     "Teman seperjuangan / sahabat dekat yang sudah seperti keluarga",  "sahabat",           "Nakama (rekan seperjuangan)",                            eggNakama},
        {"chuunibyou", "Sindrom anak SMP yang berkhayal punya kekuatan gelap/super",      "halu kekuatan",     "Chuunibyou / Chuu2byou (sindrom delusi kekuatan super)", eggChuuni},
        {"senpai",     "Kakak tingkat / senior yang lebih berpengalaman",                 "senior",            "Senpai (kakak kelas / senior)",                          eggSenpai},
        {"kouhai",     "Adik tingkat / junior",                                           "junior",            "Kouhai (adik kelas / junior)",                           eggKouhai},
        {"wibu",       "Penggemar berat budaya pop Jepang (anime/manga) secara fanatik",  "pecinta anime",     "Wibu / Weeaboo",                                         eggWibu},
        {"otaku",      "Orang yang sangat menekuni hobi tertentu (khususnya anime/manga)","penggemar berat",   "Otaku",                                                  eggOtaku},
        {"waifu",      "Karakter perempuan anime/manga yang dijadikan istri khayalan",    "istri 2d",          "Waifu (karakter perempuan favorit)",                     eggWaifu},
        {"husbu",      "Karakter laki-laki anime/manga yang dijadikan suami khayalan",    "suami 2d",          "Husbu / Husbando (karakter pria favorit)",               eggHusbu},
        {"yandere",    "Karakter yang tampak manis namun posesif dan obsesif ekstrem",    "posesif ekstrem",   "Yandere (cinta obsesif berbahaya)",                        eggYandere},
        {"kuudere",    "Karakter yang sangat tenang, datar, dan jarang menunjukkan emosi","sikap dingin",      "Kuudere (tenang dan ekspresi datar)",                    eggKuudere},
        {"dandere",    "Karakter pendiam dan pemalu yang hanya terbuka pada orang dekat", "pemalu",            "Dandere (pendiam dan pemalu)",                           eggDandere},
        {"mangaka",    "Komikus / pencipta dan penggambar komik Jepang (manga)",          "komikus",           "Mangaka (pembuat manga)",                                eggMangaka},
        {"seiyuu",     "Pengisi suara karakter anime atau gim Jepang",                    "pengisi suara",     "Seiyuu (voice actor Jepang)",                            eggSeiyuu},
        {"nani",       "Apa?! (ekspresi terkejut ikonik dalam anime)",                    "apa",               "Nani?! (ungkapan kaget anime)",                          eggNani},
        {"filler",     "Episode tambahan anime yang tidak ada di alur cerita asli manga", "episode selingan",  "Filler (episode di luar cerita utama manga)",             eggJojo},
        {"opening",    "Lagu dan animasi pembuka di awal episode anime",                  "lagu pembuka",      "Opening / OP (lagu pembuka anime)",                      eggOpening},
        {"cosplay",    "Hobi menggunakan kostum dan memerankan karakter anime/manga/gim", "kostum karakter",   "Cosplay (Costume Play)",                                 eggCosplay},
        {"gacha",      "Sistem undian acak untuk mendapatkan karakter atau item langka",  "undian acak",       "Gacha (mekanisme tarikan berhadiah acak)",               eggGacha}
    };

    const size_t total = sizeof(entries) / sizeof(entries[0]);
    for (size_t i = 0; i < total; ++i) {
        // Perbarui pointer EasterEgg* di pohon RedBlackTree utama & inspektor RBT
        wibuToIndoTree.insert(entries[i].wibuKey, entries[i].indoMeaning, entries[i].gimmick);
        indoToWibuTree.insert(entries[i].indoKey, entries[i].wibuMeaning, entries[i].gimmick);

        inspectorWibuToIndo.insert(entries[i].wibuKey, entries[i].indoMeaning, entries[i].gimmick);
        inspectorIndoToWibu.insert(entries[i].indoKey, entries[i].wibuMeaning, entries[i].gimmick);
    }
}

void MangaUI::updateAutocomplete() {
    const RbtInspectorTree& activeInspector = isWibuToIndo ? inspectorWibuToIndo : inspectorIndoToWibu;
    activeInspector.getAutocompleteSuggestions(searchInput, autocompleteList, 8);
}

void MangaUI::resetSearchState(bool clearInputBox) {
    if (clearInputBox) {
        std::memset(searchInput, 0, sizeof(searchInput));
        autocompleteList.clear();
    }
    activeQueryDisplay.clear();
    activeNormalizedKey.clear();
    currentTranslation.clear();
    activeGimmick = nullptr;
    activeNodeColor = BLACK;
    hasSearched = false;
    isFound = false;
    isEmptyInputWarning = false;
    usingFallbackSearch = false;
}

void MangaUI::executeSearch(const std::string& rawQuery) {
    std::string normalized = trimAndLower(rawQuery);
    activeQueryDisplay = rawQuery;
    activeNormalizedKey = normalized;

    // Penanganan aman jika input kosong atau hanya spasi
    if (normalized.empty()) {
        currentTranslation.clear();
        activeGimmick = nullptr;
        hasSearched = false;
        isFound = false;
        isEmptyInputWarning = true;
        usingFallbackSearch = false;
        return;
    }

    isEmptyInputWarning = false;
    hasSearched = true;

    RedBlackTree& primaryTree = isWibuToIndo ? wibuToIndoTree : indoToWibuTree;
    const RbtInspectorTree& inspectorTree = isWibuToIndo ? inspectorWibuToIndo : inspectorIndoToWibu;

    std::string foundTranslation;
    EasterEgg* foundGimmick = nullptr;
    Color foundColor = BLACK;

    // 1. Coba cari melalui RedBlackTree::search() utama terlebih dahulu
    if (primaryTree.search(normalized, foundTranslation, foundGimmick)) {
        usingFallbackSearch = false;
        std::string dummyTrans;
        EasterEgg* fallbackEgg = nullptr;
        if (inspectorTree.search(normalized, dummyTrans, fallbackEgg, &foundColor)) {
            if (foundGimmick == nullptr) {
                foundGimmick = fallbackEgg;
            }
        }
        isFound = true;
        currentTranslation = foundTranslation;
        activeGimmick = foundGimmick;
        activeNodeColor = foundColor;
        return;
    }

    // 2. Pencarian cadangan sementara (fallback) berbasis RBT apabila RedBlackTree::search()
    //    belum selesai diimplementasikan di header rekan tim
    if (inspectorTree.search(normalized, foundTranslation, foundGimmick, &foundColor)) {
        usingFallbackSearch = true;
        isFound = true;
        currentTranslation = foundTranslation;
        activeGimmick = foundGimmick;
        activeNodeColor = foundColor;
        return;
    }

    // 3. Kata tidak ditemukan -> aman tanpa dereferensi nullptr
    usingFallbackSearch = false;
    isFound = false;
    currentTranslation.clear();
    activeGimmick = nullptr;
    activeNodeColor = BLACK;
}

void MangaUI::drawDynamicSpeedLines(ImDrawList* drawList,
                                    ImVec2 panelMin,
                                    ImVec2 panelMax,
                                    ImVec2 focusCenter,
                                    int lineCount,
                                    float intensity) {
    float width = panelMax.x - panelMin.x;
    float height = panelMax.y - panelMin.y;
    if (width <= 10.0f || height <= 10.0f || lineCount <= 0) return;

    float t = static_cast<float>(ImGui::GetTime());
    float halfW = width * 0.5f;
    float halfH = height * 0.5f;

    for (int i = 0; i < lineCount; ++i) {
        float baseAngle = (static_cast<float>(i) / static_cast<float>(lineCount)) * 6.2831853f;
        float jitter = 0.018f * std::sin(t * 14.0f + static_cast<float>(i) * 1.7f);
        float angle = baseAngle + jitter;

        float dx = std::cos(angle);
        float dy = std::sin(angle);

        // Hitung titik perpotongan sinar dengan tepi kotak panel komik
        float tx = (std::fabs(dx) > 0.0001f) ? (halfW / std::fabs(dx)) : 1e6f;
        float ty = (std::fabs(dy) > 0.0001f) ? (halfH / std::fabs(dy)) : 1e6f;
        float tEdge = (tx < ty) ? tx : ty;

        ImVec2 edgePt(focusCenter.x + dx * tEdge, focusCenter.y + dy * tEdge);

        // Titik dalam berhenti sebelum pusat fokus agar konten gimmick tetap terbaca tajam
        float innerRatio = 0.42f + 0.16f * std::fabs(std::sin(t * 9.0f + static_cast<float>(i) * 2.3f));
        float tInner = tEdge * innerRatio;
        ImVec2 innerPt(focusCenter.x + dx * tInner, focusCenter.y + dy * tInner);

        float thickness = (1.3f + 1.4f * std::fabs(std::cos(static_cast<float>(i) * 1.9f))) * intensity;
        ImU32 lineCol = (i % 5 == 0) ? COL_SPEED_ACCENT : COL_SPEED_DARK;

        drawList->AddLine(edgePt, innerPt, lineCol, thickness);
    }
}

void MangaUI::renderMangaHeader() {
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 pMin = ImGui::GetCursorScreenPos();
    float availWidth = ImGui::GetContentRegionAvail().x;
    float bannerHeight = 86.0f;
    ImVec2 pMax(pMin.x + availWidth, pMin.y + bannerHeight);

    drawComicCardBox(drawList, pMin, pMax, COL_PAPER_WHITE, COL_INK_BLACK, 3.0f);
    drawHalftonePattern(drawList,
                        ImVec2(pMin.x + 4.0f, pMin.y + 4.0f),
                        ImVec2(pMax.x - 4.0f, pMax.y - 4.0f),
                        14.0f, 1.5f, COL_HALFTONE_DOT);

    // Blok badge merah "KELOMPOK 4" di pojok kiri header
    ImVec2 badgeMax(pMin.x + 178.0f, pMin.y + 34.0f);
    drawList->AddRectFilled(pMin, badgeMax, COL_ANIME_RED);
    drawList->AddRect(pMin, badgeMax, COL_INK_BLACK, 0.0f, 0, 2.5f);

    ImGui::SetCursorScreenPos(ImVec2(pMin.x + 14.0f, pMin.y + 8.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
    ImGui::TextUnformatted("KELOMPOK 4 // RBT");
    ImGui::PopStyleColor();

    // Judul utama Manga Sanctuary
    ImGui::SetCursorScreenPos(ImVec2(pMin.x + 192.0f, pMin.y + 8.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::mangaInk());
    ImGui::TextUnformatted("WIBU & OTAKU SANCTUARY - KAMUS GIMMICK DWIBAHASA");
    ImGui::PopStyleColor();

    // Sub-header mode struktur data & status pohon
    const RbtInspectorTree& activeInspector = isWibuToIndo ? inspectorWibuToIndo : inspectorIndoToWibu;
    ImGui::SetCursorScreenPos(ImVec2(pMin.x + 14.0f, pMin.y + 46.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
    ImGui::Text("MODE AKTIF: %s", isWibuToIndo ? "WIBU -> INDONESIA" : "INDONESIA -> WIBU");
    ImGui::PopStyleColor();

    ImGui::SameLine();
    ImGui::Text(" |  Pohon Red-Black Tree: %d Node (Black-Height = %d)",
                activeInspector.getNodeCount(),
                activeInspector.getBlackHeight());

    // Majukan kursor melewati banner header
    ImGui::SetCursorScreenPos(ImVec2(pMin.x, pMax.y + 12.0f));

    // Navigasi Tab Gaya Panel Komik
    const char* tabLabels[3] = {
        "[1] PANEL KOMIK UTAMA (KAMUS & GIMMICK)",
        "[2] VISUALIZER STRUKTUR RED-BLACK TREE",
        "[3] CHEAT SHEET 20 KOSAKATA WIBU"
    };

    for (int i = 0; i < 3; ++i) {
        if (i > 0) ImGui::SameLine();
        bool selected = (activeTabIndex == i);
        if (selected) {
            ImGui::PushStyleColor(ImGuiCol_Button, ThemeHelper::animeRed());
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        } else {
            ImGui::PushStyleColor(ImGuiCol_Button, ThemeHelper::screentoneGray());
            ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::mangaInk());
        }

        if (ImGui::Button(tabLabels[i])) {
            activeTabIndex = i;
        }
        ImGui::PopStyleColor(2);
    }

    ImGui::Spacing();
}

void MangaUI::renderSearchControlBar() {
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 boxMin = ImGui::GetCursorScreenPos();
    float availWidth = ImGui::GetContentRegionAvail().x;
    float barHeight = autocompleteList.empty() ? 66.0f : 106.0f;
    ImVec2 boxMax(boxMin.x + availWidth, boxMin.y + barHeight);

    drawComicCardBox(drawList, boxMin, boxMax, COL_PAPER_WHITE, COL_INK_BLACK, 3.0f);

    ImGui::SetCursorScreenPos(ImVec2(boxMin.x + 12.0f, boxMin.y + 14.0f));

    // Tombol Switch Arah Terjemahan (Wibu <-> Indo / ID <-> EN)
    const char* switchLabel = isWibuToIndo ? "ARAH: WIBU -> INDO [SWITCH]" : "ARAH: INDO -> WIBU [SWITCH]";
    ImGui::PushStyleColor(ImGuiCol_Button, ThemeHelper::animeYellow());
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::mangaInk());
    if (ImGui::Button(switchLabel, ImVec2(245.0f, 36.0f))) {
        isWibuToIndo = !isWibuToIndo;
        visualizerDirectionIndex = isWibuToIndo ? 0 : 1;
        // Bersihkan hasil pencarian sebelumnya secara presisi saat berpindah pohon RBT
        resetSearchState(true);
    }
    ImGui::PopStyleColor(2);

    ImGui::SameLine();

    // Kotak Input Pencarian Interaktif (Enter atau klik tombol Cari)
    const char* hintText = isWibuToIndo
        ? "Ketik kata wibu (isekai, tsundere, nakama, chuunibyou, senpai, nani)..."
        : "Ketik kata Indonesia (dunia lain, sahabat, senior, istri 2d, apa)...";

    float searchBtnWidth = 135.0f;
    float clearBtnWidth = 85.0f;
    float inputWidth = availWidth - 245.0f - searchBtnWidth - clearBtnWidth - 54.0f;
    if (inputWidth < 160.0f) inputWidth = 160.0f;

    ImGui::SetNextItemWidth(inputWidth);
    bool pressedEnter = ImGui::InputTextWithHint(
        "##KamusSearchInput",
        hintText,
        searchInput,
        sizeof(searchInput),
        ImGuiInputTextFlags_EnterReturnsTrue
    );

    if (ImGui::IsItemEdited()) {
        updateAutocomplete();
    }

    if (pressedEnter) {
        executeSearch(searchInput);
    }

    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
    if (ImGui::Button("CARI / SEARCH!", ImVec2(searchBtnWidth, 36.0f))) {
        executeSearch(searchInput);
    }
    ImGui::PopStyleColor();

    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, ThemeHelper::screentoneGray());
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::mangaInk());
    if (ImGui::Button("RESET", ImVec2(clearBtnWidth, 36.0f))) {
        resetSearchState(true);
    }
    ImGui::PopStyleColor(2);

    // Fitur Bonus: Daftar Saran Kata Otomatis (Autocomplete) berbasis penelusuran pohon RBT
    if (!autocompleteList.empty()) {
        ImGui::SetCursorScreenPos(ImVec2(boxMin.x + 12.0f, boxMin.y + 60.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
        ImGui::TextUnformatted("SARAN RBT:");
        ImGui::PopStyleColor();

        for (size_t i = 0; i < autocompleteList.size(); ++i) {
            ImGui::SameLine();
            std::string btnLabel = autocompleteList[i] + "##ac_" + std::to_string(i);
            ImGui::PushStyleColor(ImGuiCol_Button, ThemeHelper::animeYellow());
            ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::mangaInk());
            if (ImGui::SmallButton(btnLabel.c_str())) {
                std::snprintf(searchInput, sizeof(searchInput), "%s", autocompleteList[i].c_str());
                autocompleteList.clear();
                executeSearch(searchInput);
            }
            ImGui::PopStyleColor(2);
        }
    }

    ImGui::SetCursorScreenPos(ImVec2(boxMin.x, boxMax.y + 12.0f));
}

void MangaUI::renderLeftDialoguePanel(float width, float height) {
    ImGui::BeginChild("LeftMangaDialoguePanel", ImVec2(width, height), true);

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 pMin = ImGui::GetWindowPos();
    ImVec2 pSize = ImGui::GetWindowSize();

    // Header bar hitam khas judul bab manga
    ImVec2 topBarMax(pMin.x + pSize.x, pMin.y + 34.0f);
    drawList->AddRectFilled(pMin, topBarMax, COL_INK_BLACK);
    ImGui::SetCursorScreenPos(ImVec2(pMin.x + 12.0f, pMin.y + 8.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeYellow());
    ImGui::TextUnformatted("PANEL 01 // KOTAK DIALOG TERJEMAHAN");
    ImGui::PopStyleColor();

    ImGui::SetCursorScreenPos(ImVec2(pMin.x + 14.0f, pMin.y + 46.0f));

    if (isEmptyInputWarning) {
        // Peringatan input kosong bergaya panel komik
        ImVec2 warnMin(pMin.x + 14.0f, pMin.y + 48.0f);
        ImVec2 warnMax(pMin.x + pSize.x - 18.0f, pMin.y + 168.0f);
        drawComicCardBox(drawList, warnMin, warnMax, COL_ANIME_YELLOW, COL_ANIME_RED, 3.0f);

        ImGui::SetCursorScreenPos(ImVec2(warnMin.x + 14.0f, warnMin.y + 12.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
        ImGui::TextUnformatted("CHOTTO MATTE!! (INPUT MASIH KOSONG)");
        ImGui::PopStyleColor();

        ImGui::SetCursorScreenPos(ImVec2(warnMin.x + 14.0f, warnMin.y + 42.0f));
        ImGui::PushTextWrapPos(warnMax.x - 14.0f);
        ImGui::TextUnformatted("Masukkan minimal satu kata kunci terlebih dahulu atau pilih kosakata cepat di bawah ini!");
        ImGui::PopTextWrapPos();
    } else if (hasSearched && !isFound) {
        // Penanganan aman kata tidak ditemukan (tanpa crash / tanpa nullptr dereference)
        ImVec2 errMin(pMin.x + 14.0f, pMin.y + 48.0f);
        ImVec2 errMax(pMin.x + pSize.x - 18.0f, pMin.y + 190.0f);
        drawComicCardBox(drawList, errMin, errMax, COL_PAPER_CREAM, COL_ANIME_RED, 3.0f);

        ImGui::SetCursorScreenPos(ImVec2(errMin.x + 14.0f, errMin.y + 12.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
        ImGui::TextUnformatted("MASAKA?! KATA TIDAK TERDAFTAR!");
        ImGui::PopStyleColor();

        ImGui::SetCursorScreenPos(ImVec2(errMin.x + 14.0f, errMin.y + 44.0f));
        ImGui::PushTextWrapPos(errMax.x - 14.0f);
        ImGui::Text("Kata \"%s\" tidak ditemukan di pohon %s.\nPastikan arah bahasa sudah sesuai atau coba kata lain dari daftar di bawah.",
                    activeQueryDisplay.c_str(),
                    isWibuToIndo ? "Wibu -> Indo" : "Indo -> Wibu");
        ImGui::PopTextWrapPos();
    } else if (hasSearched && isFound) {
        // Kartu kata kunci + warna node Red-Black Tree
        ImVec2 keyBoxMin(pMin.x + 14.0f, pMin.y + 48.0f);
        ImVec2 keyBoxMax(pMin.x + pSize.x - 18.0f, pMin.y + 106.0f);
        drawComicCardBox(drawList, keyBoxMin, keyBoxMax, COL_ANIME_YELLOW, COL_INK_BLACK, 3.0f);

        ImGui::SetCursorScreenPos(ImVec2(keyBoxMin.x + 12.0f, keyBoxMin.y + 10.0f));
        ImGui::Text("KATA KUNCI: %s", activeNormalizedKey.c_str());

        ImGui::SetCursorScreenPos(ImVec2(keyBoxMin.x + 12.0f, keyBoxMin.y + 32.0f));
        if (activeNodeColor == RED) {
            ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
            ImGui::TextUnformatted("RBT NODE COLOR: [RED]");
            ImGui::PopStyleColor();
        } else {
            ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::mangaInk());
            ImGui::TextUnformatted("RBT NODE COLOR: [BLACK]");
            ImGui::PopStyleColor();
        }

        // Gelembung dialog manga utama untuk hasil terjemahan
        ImVec2 bubbleMin(pMin.x + 14.0f, pMin.y + 124.0f);
        ImVec2 bubbleMax(pMin.x + pSize.x - 18.0f, pMin.y + 275.0f);
        drawComicCardBox(drawList, bubbleMin, bubbleMax, COL_PAPER_WHITE, COL_INK_BLACK, 3.0f);

        // Ekor gelembung dialog mengarah ke panel panggung sebelah kanan
        float midY = (bubbleMin.y + bubbleMax.y) * 0.5f;
        ImVec2 t1(bubbleMax.x, midY - 12.0f);
        ImVec2 t2(bubbleMax.x, midY + 12.0f);
        ImVec2 tTip(bubbleMax.x + 14.0f, midY);
        drawList->AddTriangleFilled(t1, t2, tTip, COL_PAPER_WHITE);
        drawList->AddLine(t1, tTip, COL_INK_BLACK, 2.5f);
        drawList->AddLine(t2, tTip, COL_INK_BLACK, 2.5f);

        ImGui::SetCursorScreenPos(ImVec2(bubbleMin.x + 14.0f, bubbleMin.y + 12.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
        ImGui::TextUnformatted(isWibuToIndo ? "ARTI BAHASA INDONESIA:" : "ISTILAH WIBU / OTAKU:");
        ImGui::PopStyleColor();

        ImGui::SetCursorScreenPos(ImVec2(bubbleMin.x + 14.0f, bubbleMin.y + 42.0f));
        ImGui::PushTextWrapPos(bubbleMax.x - 16.0f);
        ImGui::TextUnformatted(currentTranslation.c_str());
        ImGui::PopTextWrapPos();

        ImGui::SetCursorScreenPos(ImVec2(bubbleMin.x + 14.0f, bubbleMax.y - 30.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.35f, 0.35f, 0.38f, 1.00f));
        ImGui::Text("Mode Pencarian: %s",
                    usingFallbackSearch ? "RBT Fallback Engine" : "RedBlackTree::search()");
        ImGui::PopStyleColor();
    } else {
        // State awal sebelum pengguna melakukan pencarian
        ImVec2 introMin(pMin.x + 14.0f, pMin.y + 48.0f);
        ImVec2 introMax(pMin.x + pSize.x - 18.0f, pMin.y + 185.0f);
        drawComicCardBox(drawList, introMin, introMax, COL_PAPER_CREAM, COL_INK_BLACK, 2.5f);

        ImGui::SetCursorScreenPos(ImVec2(introMin.x + 14.0f, introMin.y + 12.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
        ImGui::TextUnformatted("IRASSHAIMASE, SENPAI!");
        ImGui::PopStyleColor();

        ImGui::SetCursorScreenPos(ImVec2(introMin.x + 14.0f, introMin.y + 42.0f));
        ImGui::PushTextWrapPos(introMax.x - 14.0f);
        ImGui::TextUnformatted("Ketik kosakata anime/manga pada bilah pencarian di atas lalu tekan ENTER untuk memicu terjemahan & Easter Egg visual!");
        ImGui::PopTextWrapPos();
    }

    // Tombol Uji Cepat Kosakata Wibu di bagian bawah panel kiri
    float quickStartY = pMin.y + pSize.y - 125.0f;
    if (quickStartY < pMin.y + 290.0f) quickStartY = pMin.y + 290.0f;
    ImGui::SetCursorScreenPos(ImVec2(pMin.x + 14.0f, quickStartY));
    ImGui::Separator();
    ImGui::SetCursorScreenPos(ImVec2(pMin.x + 14.0f, quickStartY + 8.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
    ImGui::TextUnformatted(isWibuToIndo ? "COBA KATA POPULER (WIBU):" : "COBA KATA POPULER (INDO):");
    ImGui::PopStyleColor();

    const char* sampleWibu[10] = {
        "isekai", "tsundere", "nakama", "chuunibyou", "senpai",
        "kouhai", "wibu", "otaku", "waifu", "nani"
    };
    const char* sampleIndo[10] = {
        "dunia lain", "galak tapi sayang", "sahabat", "halu kekuatan", "senior",
        "junior", "pecinta anime", "penggemar berat", "istri 2d", "apa"
    };

    ImGui::SetCursorScreenPos(ImVec2(pMin.x + 14.0f, quickStartY + 34.0f));
    float cursorX = pMin.x + 14.0f;
    float maxRight = pMin.x + pSize.x - 18.0f;

    for (int i = 0; i < 10; ++i) {
        const char* word = isWibuToIndo ? sampleWibu[i] : sampleIndo[i];
        float btnW = ImGui::CalcTextSize(word).x + 18.0f;
        if (cursorX + btnW > maxRight) {
            ImGui::NewLine();
            cursorX = pMin.x + 14.0f;
            ImGui::SetCursorScreenPos(ImVec2(cursorX, ImGui::GetCursorScreenPos().y));
        } else if (i > 0) {
            ImGui::SameLine();
        }

        ImGui::PushStyleColor(ImGuiCol_Button, ThemeHelper::animeYellow());
        ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::mangaInk());
        if (ImGui::SmallButton(word)) {
            std::snprintf(searchInput, sizeof(searchInput), "%s", word);
            autocompleteList.clear();
            executeSearch(word);
        }
        ImGui::PopStyleColor(2);
        cursorX = ImGui::GetItemRectMax().x + 8.0f;
    }

    ImGui::EndChild();
}

void MangaUI::renderRightGimmickStage(float width, float height) {
    ImGui::BeginChild("RightMangaGimmickStage", ImVec2(width, height), true);

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 pMin = ImGui::GetWindowPos();
    ImVec2 pSize = ImGui::GetWindowSize();
    ImVec2 pMax(pMin.x + pSize.x, pMin.y + pSize.y);

    // Header bar panel kanan
    ImVec2 topBarMax(pMax.x, pMin.y + 34.0f);
    drawList->AddRectFilled(pMin, topBarMax, COL_INK_BLACK);
    ImGui::SetCursorScreenPos(ImVec2(pMin.x + 12.0f, pMin.y + 8.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeYellow());
    ImGui::TextUnformatted("PANEL 02 // PANGGUNG GIMMICK VISUAL & SPEED LINES");
    ImGui::PopStyleColor();

    ImVec2 canvasMin(pMin.x, pMin.y + 34.0f);
    ImVec2 focusCenter(pMin.x + pSize.x * 0.5f, pMin.y + pSize.y * 0.52f);

    if (hasSearched && isFound) {
        // Gambar animasi latar garis kecepatan (speed lines) dinamis dari tepi bingkai
        // menuju titik fokus tengah ketika kata kunci ditemukan
        drawDynamicSpeedLines(drawList, canvasMin, pMax, focusCenter, 64, 1.15f);

        // Penerapan Polimorfisme OOP C++ murni: memanggil activeGimmick->renderUI(renderer)
        // langsung tanpa tumpukan percabangan if-else berdasarkan nama kata
        if (activeGimmick != nullptr) {
            activeGimmick->renderUI(renderer);
        }
    } else {
        // Latar halftone manga saat panggung dalam keadaan siaga
        drawHalftonePattern(drawList, canvasMin, pMax, 18.0f, 1.8f, COL_HALFTONE_DOT);
        drawDynamicSpeedLines(drawList, canvasMin, pMax, focusCenter, 24, 0.45f);

        ImVec2 idleMin(pMin.x + 34.0f, focusCenter.y - 68.0f);
        ImVec2 idleMax(pMax.x - 34.0f, focusCenter.y + 68.0f);
        drawComicCardBox(drawList, idleMin, idleMax, COL_PAPER_WHITE, COL_INK_BLACK, 3.0f);

        ImGui::SetCursorScreenPos(ImVec2(idleMin.x + 16.0f, idleMin.y + 18.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
        ImGui::TextUnformatted("[ GIMMICK STAGE STANDBY ]");
        ImGui::PopStyleColor();

        ImGui::SetCursorScreenPos(ImVec2(idleMin.x + 16.0f, idleMin.y + 50.0f));
        ImGui::PushTextWrapPos(idleMax.x - 16.0f);
        ImGui::TextUnformatted("Cari salah satu kosakata wibu untuk mengaktifkan animasi speed lines penuh, pop-up onomatope manga, atau efek suara anime!");
        ImGui::PopTextWrapPos();
    }

    ImGui::EndChild();
}

void MangaUI::renderDualComicPanels() {
    ImVec2 avail = ImGui::GetContentRegionAvail();
    float totalWidth = avail.x;
    float panelHeight = avail.y;
    if (panelHeight < 360.0f) panelHeight = 360.0f;

    float leftWidth = totalWidth * 0.46f;
    float rightWidth = totalWidth - leftWidth - 10.0f;

    renderLeftDialoguePanel(leftWidth, panelHeight);
    ImGui::SameLine();
    renderRightGimmickStage(rightWidth, panelHeight);
}

void MangaUI::drawRbtSubtree(ImDrawList* drawList,
                             const RbtVisualNode* node,
                             float x,
                             float y,
                             float horizontalOffset,
                             float levelHeight) {
    if (node == nullptr) return;

    float childY = y + levelHeight;
    float nextOffset = horizontalOffset * 0.52f;
    if (nextOffset < 36.0f) nextOffset = 36.0f;

    // Gambar garis penghubung parent -> left & parent -> right
    if (node->left != nullptr) {
        float lx = x - horizontalOffset;
        drawList->AddLine(ImVec2(x, y + 16.0f), ImVec2(lx, childY - 16.0f), COL_INK_BLACK, 2.5f);
        drawRbtSubtree(drawList, node->left, lx, childY, nextOffset, levelHeight);
    }
    if (node->right != nullptr) {
        float rx = x + horizontalOffset;
        drawList->AddLine(ImVec2(x, y + 16.0f), ImVec2(rx, childY - 16.0f), COL_INK_BLACK, 2.5f);
        drawRbtSubtree(drawList, node->right, rx, childY, nextOffset, levelHeight);
    }

    // Gambar kotak node RBT berwarna RED atau BLACK
    std::string label = node->key + (node->color == RED ? " [R]" : " [B]");
    ImVec2 textSz = ImGui::CalcTextSize(label.c_str());
    float halfW = (textSz.x * 0.5f) + 10.0f;
    float halfH = 16.0f;

    ImVec2 nMin(x - halfW, y - halfH);
    ImVec2 nMax(x + halfW, y + halfH);

    bool isHighlighted = (hasSearched && isFound && node->key == activeNormalizedKey);
    if (isHighlighted) {
        drawList->AddRectFilled(
            ImVec2(nMin.x - 5.0f, nMin.y - 5.0f),
            ImVec2(nMax.x + 5.0f, nMax.y + 5.0f),
            COL_ANIME_YELLOW
        );
    }

    ImU32 fillCol = (node->color == RED) ? COL_ANIME_RED : COL_INK_BLACK;
    drawList->AddRectFilled(nMin, nMax, fillCol);
    drawList->AddRect(nMin, nMax, isHighlighted ? COL_ANIME_RED : COL_PAPER_WHITE, 0.0f, 0, 2.0f);

    drawList->AddText(
        ImVec2(x - textSz.x * 0.5f, y - textSz.y * 0.5f),
        COL_PAPER_WHITE,
        label.c_str()
    );

    // Interaksi klik pada node visualizer untuk langsung menguji terjemahan & gimmick-nya
    ImGui::SetCursorScreenPos(nMin);
    std::string invisibleId = "##node_btn_" + node->key;
    if (ImGui::InvisibleButton(invisibleId.c_str(), ImVec2(halfW * 2.0f, halfH * 2.0f))) {
        isWibuToIndo = (visualizerDirectionIndex == 0);
        std::snprintf(searchInput, sizeof(searchInput), "%s", node->key.c_str());
        autocompleteList.clear();
        executeSearch(node->key);
        activeTabIndex = 0;
    }
    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Key: %s\nWarna: %s\nArti: %s\n(Klik untuk memicu Gimmick)",
                          node->key.c_str(),
                          node->color == RED ? "RED" : "BLACK",
                          node->translation.c_str());
    }
}

void MangaUI::renderRbtVisualizerTab() {
    const RbtInspectorTree& tree = (visualizerDirectionIndex == 0) ? inspectorWibuToIndo : inspectorIndoToWibu;

    ImGui::BeginChild("RbtVisualizerWrapper", ImVec2(0.0f, 0.0f), true);

    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
    ImGui::TextUnformatted("VISUALIZER STRUKTUR DATA RED-BLACK TREE (KELOMPOK 4)");
    ImGui::PopStyleColor();

    if (ImGui::Button("Pohon 1: Wibu -> Indo")) {
        visualizerDirectionIndex = 0;
    }
    ImGui::SameLine();
    if (ImGui::Button("Pohon 2: Indo -> Wibu")) {
        visualizerDirectionIndex = 1;
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(180.0f);
    ImGui::SliderFloat("Zoom Pohon", &visualizerZoom, 0.70f, 1.50f, "%.2fx");

    ImGui::Text("Total Node: %d  |  Black-Height: %d  |  Status 5 Properti RBT: %s  |  (Klik node untuk uji kata)",
                tree.getNodeCount(),
                tree.getBlackHeight(),
                tree.isValidRbt() ? "VALID & SEIMBANG" : "PERLU CEK");

    ImGui::Separator();

    // Kanvas pohon RBT yang dapat digulir secara horizontal & vertikal
    ImGui::BeginChild("RbtTreeCanvas", ImVec2(0.0f, 0.0f), true, ImGuiWindowFlags_HorizontalScrollbar);
    float canvasWidth = 1180.0f * visualizerZoom;
    float canvasHeight = 460.0f * visualizerZoom;
    ImGui::Dummy(ImVec2(canvasWidth, canvasHeight));

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 cMin = ImGui::GetItemRectMin();
    ImVec2 cMax = ImGui::GetItemRectMax();
    drawHalftonePattern(drawList, cMin, cMax, 20.0f, 1.4f, COL_HALFTONE_DOT);

    // Legenda warna RED & BLACK
    drawList->AddRectFilled(ImVec2(cMin.x + 14.0f, cMin.y + 12.0f), ImVec2(cMin.x + 34.0f, cMin.y + 30.0f), COL_ANIME_RED);
    drawList->AddText(ImVec2(cMin.x + 42.0f, cMin.y + 13.0f), COL_INK_BLACK, "= Node RED");

    drawList->AddRectFilled(ImVec2(cMin.x + 140.0f, cMin.y + 12.0f), ImVec2(cMin.x + 160.0f, cMin.y + 30.0f), COL_INK_BLACK);
    drawList->AddText(ImVec2(cMin.x + 168.0f, cMin.y + 13.0f), COL_INK_BLACK, "= Node BLACK (Root selalu BLACK)");

    if (tree.getRoot() != nullptr) {
        float startX = cMin.x + canvasWidth * 0.5f;
        float startY = cMin.y + 62.0f;
        float initSpread = 255.0f * visualizerZoom;
        float levelStep = 76.0f * visualizerZoom;
        drawRbtSubtree(drawList, tree.getRoot(), startX, startY, initSpread, levelStep);
    }

    ImGui::EndChild();
    ImGui::EndChild();
}

void MangaUI::renderCheatSheetTab() {
    ImGui::BeginChild("CheatSheetPanel", ImVec2(0.0f, 0.0f), true);

    ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
    ImGui::TextUnformatted("DAFTAR 20 KOSAKATA WIBU & CHEAT SHEET EASTER EGG (KELOMPOK 4)");
    ImGui::PopStyleColor();
    ImGui::TextUnformatted("Klik tombol [UJI GIMMICK] pada baris mana pun untuk langsung memicu terjemahan dan efek visualnya.");
    ImGui::Separator();

    std::vector<const RbtVisualNode*> wibuNodes;
    inspectorWibuToIndo.getAllNodesInOrder(wibuNodes);

    if (ImGui::BeginTable("WibuCheatSheetTable", 4,
                          ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY)) {
        ImGui::TableSetupColumn("No", ImGuiTableColumnFlags_WidthFixed, 42.0f);
        ImGui::TableSetupColumn("Kata Kunci Wibu", ImGuiTableColumnFlags_WidthFixed, 145.0f);
        ImGui::TableSetupColumn("Arti Bahasa Indonesia", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Aksi Demo", ImGuiTableColumnFlags_WidthFixed, 130.0f);

        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        ImGui::TableHeadersRow();
        ImGui::PopStyleColor();

        for (size_t i = 0; i < wibuNodes.size(); ++i) {
            const RbtVisualNode* node = wibuNodes[i];
            ImGui::TableNextRow();

            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%zu", i + 1);

            ImGui::TableSetColumnIndex(1);
            ImGui::PushStyleColor(ImGuiCol_Text, ThemeHelper::animeRed());
            ImGui::TextUnformatted(node->key.c_str());
            ImGui::PopStyleColor();

            ImGui::TableSetColumnIndex(2);
            ImGui::TextWrapped("%s", node->translation.c_str());

            ImGui::TableSetColumnIndex(3);
            std::string btnId = "UJI GIMMICK##cs_" + std::to_string(i);
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
            if (ImGui::SmallButton(btnId.c_str())) {
                isWibuToIndo = true;
                std::snprintf(searchInput, sizeof(searchInput), "%s", node->key.c_str());
                autocompleteList.clear();
                executeSearch(node->key);
                activeTabIndex = 0;
            }
            ImGui::PopStyleColor();
        }

        ImGui::EndTable();
    }

    ImGui::EndChild();
}

void MangaUI::render() {
    renderMangaHeader();

    if (activeTabIndex == 0) {
        renderSearchControlBar();
        renderDualComicPanels();
    } else if (activeTabIndex == 1) {
        renderRbtVisualizerTab();
    } else {
        renderCheatSheetTab();
    }
}