#pragma once

#include <string>
#include <vector>
#include <cstddef>
#include <cstdint>
#include <SDL.h>
#include "imgui.h"
#include "EasterEgg.hpp"
#include "RedBlackTree.hpp"
#include "ThemeHelper.hpp"

// ============================================================================
// 1. DEKLARASI KELAS KONKRET POLIMORFISME EASTER EGG (KELOMPOK 4)
// ============================================================================

class SpeedLinesEasterEgg : public EasterEgg {
private:
    std::string onomatopoeiaJp;
    std::string onomatopoeiaId;
    std::string actionCaption;
    ImU32 accentColor;

public:
    SpeedLinesEasterEgg(const std::string& jpText,
                        const std::string& idText,
                        const std::string& caption,
                        ImU32 accent = IM_COL32(218, 28, 41, 255));
    void renderUI(SDL_Renderer* renderer) override;
};

class OnomatopoeiaPopupEasterEgg : public EasterEgg {
private:
    std::string shoutTitle;
    std::string katakanaSub;
    std::string dialogueQuote;
    std::string characterTag;
    bool enableShake;

public:
    OnomatopoeiaPopupEasterEgg(const std::string& title,
                               const std::string& katakana,
                               const std::string& quote,
                               const std::string& tag,
                               bool shake = true);
    void renderUI(SDL_Renderer* renderer) override;
};

class AudioMemeEasterEgg : public EasterEgg {
private:
    std::string wavPath;
    std::string sfxTitle;
    std::string bannerText;
    SDL_AudioSpec wavSpec;
    SDL_AudioDeviceID audioDevice;
    Uint8* wavBuffer;
    Uint32 wavLength;
    bool audioLoaded;
    int lastRenderedFrame;

    void triggerPlayback();

public:
    AudioMemeEasterEgg(const std::string& assetWavPath,
                       const std::string& title,
                       const std::string& banner);
    ~AudioMemeEasterEgg() override;
    void renderUI(SDL_Renderer* renderer) override;
    void stop() override;
};

class MangaCharacterCardEasterEgg : public EasterEgg {
private:
    std::string bmpAssetPath;
    std::string cardHeader;
    std::string reactionLine;
    std::string moodBadge;
    ImU32 auraColor;
    SDL_Texture* loadedTexture;
    int texWidth;
    int texHeight;
    bool textureAttempted;

    void ensureTextureLoaded(SDL_Renderer* renderer);

public:
    MangaCharacterCardEasterEgg(const std::string& assetBmpPath,
                                const std::string& header,
                                const std::string& reaction,
                                const std::string& badge,
                                ImU32 aura = IM_COL32(250, 204, 21, 255));
    ~MangaCharacterCardEasterEgg() override;
    void renderUI(SDL_Renderer* renderer) override;
};

class VideoSequenceEasterEgg : public EasterEgg {
private:
    std::string frameDirectory;
    std::string wavPath;
    std::string headerTitle;
    std::string captionText;
    float fps;

    std::vector<std::string> framePaths;
    bool probedFrames;
    SDL_Texture* currentTexture;
    int texWidth;
    int texHeight;
    int currentFrameIndex;

    double playbackStartTime;
    int lastRenderedFrame;

    SDL_AudioSpec wavSpec;
    SDL_AudioDeviceID audioDevice;
    Uint8* wavBuffer;
    Uint32 wavLength;
    bool audioLoaded;

    void probeFrameFiles();
    void loadFrameTexture(SDL_Renderer* renderer, int index);
    void triggerAudio();

public:
    VideoSequenceEasterEgg(const std::string& frameDir,
                           const std::string& assetWavPath,
                           const std::string& header,
                           const std::string& caption,
                           float targetFps = 24.0f);
    ~VideoSequenceEasterEgg() override;
    void renderUI(SDL_Renderer* renderer) override;
    void stop() override;
};

// ============================================================================
// 2. DEKLARASI STRUKTUR NODE & POHON INSPEKTOR RED-BLACK TREE
// ============================================================================

struct RbtVisualNode {
    std::string key;
    std::string translation;
    EasterEgg* gimmick;
    Color color;
    RbtVisualNode* parent;
    RbtVisualNode* left;
    RbtVisualNode* right;

    RbtVisualNode(const std::string& k, const std::string& trans, EasterEgg* egg = nullptr)
        : key(k),
          translation(trans),
          gimmick(egg),
          color(RED),
          parent(nullptr),
          left(nullptr),
          right(nullptr) {}
};

class RbtInspectorTree {
private:
    RbtVisualNode* root;

    static std::string normalizeKey(const std::string& s);
    void destroySubtree(RbtVisualNode* node);
    void leftRotate(RbtVisualNode* x);
    void rightRotate(RbtVisualNode* y);
    void insertFixup(RbtVisualNode* z);
    void collectPrefixInOrder(RbtVisualNode* node,
                              const std::string& prefix,
                              std::vector<std::string>& outSuggestions,
                              size_t maxResults) const;
    void collectAllInOrder(RbtVisualNode* node,
                           std::vector<const RbtVisualNode*>& outNodes) const;
    int countNodes(RbtVisualNode* node) const;
    int computeBlackHeight(RbtVisualNode* node) const;
    bool checkNoRedRedViolation(RbtVisualNode* node) const;

public:
    RbtInspectorTree();
    ~RbtInspectorTree();

    void insert(const std::string& key, const std::string& translation, EasterEgg* gimmick = nullptr);
    bool search(const std::string& key,
                std::string& outTranslation,
                EasterEgg*& outGimmick,
                Color* outNodeColor = nullptr) const;
    void getAutocompleteSuggestions(const std::string& prefix,
                                    std::vector<std::string>& outSuggestions,
                                    size_t maxResults = 8) const;
    void getAllNodesInOrder(std::vector<const RbtVisualNode*>& outNodes) const;

    const RbtVisualNode* getRoot() const { return root; }
    int getNodeCount() const { return countNodes(root); }
    int getBlackHeight() const { return computeBlackHeight(root); }
    bool isValidRbt() const {
        return (root == nullptr || root->color == BLACK) &&
               computeBlackHeight(root) > 0 &&
               checkNoRedRedViolation(root);
    }
};

// ============================================================================
// 3. DEKLARASI ANTARMUKA UTAMA MANGA UI
// ============================================================================

class MangaUI {
private:
    SDL_Renderer* renderer;
    RedBlackTree wibuToIndoTree;
    RedBlackTree indoToWibuTree;
    RbtInspectorTree inspectorWibuToIndo;
    RbtInspectorTree inspectorIndoToWibu;
    std::vector<EasterEgg*> gimmickPool;

    char searchInput[256];
    std::vector<std::string> autocompleteList;
    std::string activeQueryDisplay;
    std::string activeNormalizedKey;
    std::string currentTranslation;

    bool isWibuToIndo;
    EasterEgg* activeGimmick;
    Color activeNodeColor;
    bool hasSearched;
    bool isFound;
    bool isEmptyInputWarning;
    bool usingFallbackSearch;
    int activeTabIndex;
    int visualizerDirectionIndex;
    float visualizerZoom;

    static std::string trimAndLower(const std::string& raw);
    void initializeDictionaryAndGimmicks();
    void updateAutocomplete();
    void resetSearchState(bool clearInputBox = true);
    void executeSearch(const std::string& rawQuery);
    void drawDynamicSpeedLines(ImDrawList* drawList,
                               ImVec2 panelMin,
                               ImVec2 panelMax,
                               ImVec2 focusCenter,
                               int lineCount,
                               float intensity);
    void renderMangaHeader();
    void renderSearchControlBar();
    void renderLeftDialoguePanel(float width, float height);
    void renderRightGimmickStage(float width, float height);
    void renderDualComicPanels();
    void drawRbtSubtree(ImDrawList* drawList,
                        const RbtVisualNode* node,
                        float x,
                        float y,
                        float horizontalOffset,
                        float levelHeight);
    void renderRbtVisualizerTab();
    void renderCheatSheetTab();

public:
    explicit MangaUI(SDL_Renderer* sdlRenderer);
    ~MangaUI();
    void render();
};