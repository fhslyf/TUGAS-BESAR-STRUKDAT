#pragma once

#include <vector>
#include <iostream>
#include <cctype>
#include <string>
#include "EasterEgg.hpp"

/**
 * ============================================================================
 * RED-BLACK TREE (Kelompok 4 - Wibu & Otaku Sanctuary)
 * ============================================================================
 * Dibuat dari nol tanpa std::map / std::set:
 * 1. Struct Node (key, translation, gimmick, color, parent, left, right)
 * 2. Rotasi Kiri & Kanan                          [Orang 1]
 * 3. Insert + Insert Fix-Up (5 properti RBT)       [Orang 2]
 * 4. Search O(log N) case-insensitive              [Orang 1]
 * 5. Destruktor pembersih memori (delete)          [Orang 1]
 */
enum Color {
    RED,
    BLACK
};

struct Node {
    std::string key;
    std::string translation;
    EasterEgg* gimmick;
    Color color;
    Node* parent;
    Node* left;
    Node* right;

    Node(const std::string& k,
         const std::string& tr,
         EasterEgg* gm = nullptr,
         Color c = RED,
         Node* p = nullptr,
         Node* l = nullptr,
         Node* r = nullptr)
        : key(k), translation(tr), gimmick(gm), color(c), parent(p), left(l), right(r) {}
};

class RedBlackTree {
public:
    using Color = ::Color;
    using Node = ::Node;

private:
    Node* root;

    static std::string toLower(const std::string& text) {
        std::string result = text;
        for (char& ch : result) {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }
        return result;
    }

    // ========================================================================
    // [ORANG 1] Post-order traversal untuk membersihkan memori
    // ========================================================================
    void destroyTree(Node* node) {
        if (node == nullptr) {
            return;
        }
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

    // [ORANG 1] Rotasi kiri di sekitar node x
    void leftRotate(Node* x) {
        if (x == nullptr || x->right == nullptr) {
            return;
        }

        Node* y = x->right;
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

    // [ORANG 1] Rotasi kanan di sekitar node y
    void rightRotate(Node* y) {
        if (y == nullptr || y->left == nullptr) {
            return;
        }

        Node* x = y->left;
        y->left = x->right;

        if (x->right != nullptr) {
            x->right->parent = y;
        }

        x->parent = y->parent;

        if (y->parent == nullptr) {
            root = x;
        } else if (y == y->parent->right) {
            y->parent->right = x;
        } else {
            y->parent->left = x;
        }

        x->right = y;
        y->parent = x;
    }

    // ========================================================================
    // [ORANG 2] Insert Fix-Up: menangani Red-Red Violation
    // (Kasus Paman Merah & Paman Hitam)
    // ========================================================================
    void insertFixup(Node* z) {
        while (z != root && z->parent != nullptr && z->parent->color == RED) {
            Node* parent = z->parent;
            Node* grandparent = parent->parent;
            if (!grandparent) break;

            // Kasus A: Parent adalah anak KIRI dari Grandparent
            if (parent == grandparent->left) {
                Node* uncle = grandparent->right;

                // Kasus 1: Paman MERAH -> Recoloring
                if (uncle != nullptr && uncle->color == RED) {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    z = grandparent;
                } else {
                    // Kasus 2: Paman HITAM & z anak KANAN (Zig-Zag / Segitiga)
                    if (z == parent->right) {
                        z = parent;
                        leftRotate(z);
                        if (z->parent != grandparent) {
                            parent = z->parent;
                            grandparent = (parent != nullptr) ? parent->parent : nullptr;
                        }
                    }
                    // Kasus 3: Paman HITAM & z anak KIRI (Garis Lurus)
                    if (parent != nullptr) {
                        parent->color = BLACK;
                    }
                    if (grandparent != nullptr) {
                        grandparent->color = RED;
                        rightRotate(grandparent);
                    }
                }
            }
            // Kasus B: Parent adalah anak KANAN dari Grandparent (Simetris)
            else {
                Node* uncle = grandparent->left;

                // Kasus 1: Paman MERAH -> Recoloring
                if (uncle != nullptr && uncle->color == RED) {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    z = grandparent;
                } else {
                    // Kasus 2: Paman HITAM & z anak KIRI (Zig-Zag / Segitiga)
                    if (z == parent->left) {
                        z = parent;
                        rightRotate(z);
                        if (z->parent != grandparent) {
                            parent = z->parent;
                            grandparent = (parent != nullptr) ? parent->parent : nullptr;
                        }
                    }
                    // Kasus 3: Paman HITAM & z anak KANAN (Garis Lurus)
                    if (parent != nullptr) {
                        parent->color = BLACK;
                    }
                    if (grandparent != nullptr) {
                        grandparent->color = RED;
                        leftRotate(grandparent);
                    }
                }
            }
        }

        // Properti 2 RBT: Root WAJIB selalu HITAM
        if (root != nullptr) {
            root->color = BLACK;
        }
    }

public:
    RedBlackTree() : root(nullptr) {}

    ~RedBlackTree() {
        destroyTree(root);
        root = nullptr;
    }

    Node* getRoot() const {
        return root;
    }

    // ========================================================================
    // [ORANG 2] BST Insert (case-insensitive) + panggil Insert Fix-Up
    // ========================================================================
    bool insert(const std::string& key, const std::string& translation, EasterEgg* gimmick = nullptr) {
        std::string normalizedKey = toLower(key);
        if (normalizedKey.empty()) {
            return false;
        }

        Node* y = nullptr;
        Node* x = root;

        // 1. Cari posisi sisip seperti BST biasa
        while (x != nullptr) {
            y = x;
            std::string currentKey = toLower(x->key);
            if (normalizedKey == currentKey) {
                // Kata sudah ada: perbarui terjemahan & gimmick tanpa duplikasi node
                x->translation = translation;
                if (gimmick != nullptr) {
                    x->gimmick = gimmick;
                }
                return false;
            } else if (normalizedKey < currentKey) {
                x = x->left;
            } else {
                x = x->right;
            }
        }

        // 2. Alokasi node baru (warna awal RED)
        Node* newNode = new Node(normalizedKey, translation, gimmick, RED, y, nullptr, nullptr);

        if (y == nullptr) {
            root = newNode;
        } else if (normalizedKey < toLower(y->key)) {
            y->left = newNode;
        } else {
            y->right = newNode;
        }

        // 3. Seimbangkan pohon
        insertFixup(newNode);
        return true;
    }

    // ========================================================================
    // [ORANG 1] Pencarian O(log N) case-insensitive
    // ========================================================================
    bool search(const std::string& key, std::string& outTranslation, EasterEgg*& outGimmick) {
        std::string targetLower = toLower(key);
        Node* curr = root;

        while (curr != nullptr) {
            std::string currLower = toLower(curr->key);

            if (targetLower == currLower) {
                outTranslation = curr->translation;
                outGimmick = curr->gimmick;
                return true;
            } else if (targetLower < currLower) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }
        return false;
    }
};

// ============================================================================
// [ORANG 2] 21 Kosakata Wibu ke 2 Pohon RBT (Wibu <-> Indo)
// ============================================================================
struct VocabPair {
    const char* wibuKey;
    const char* indoTranslation;
    const char* indoKey;
    const char* wibuTranslation;
};

inline void loadVocabulary(RedBlackTree& wibuToIndo, RedBlackTree& indoToWibu) {
    static const VocabPair vocabList[] = {
        {"isekai",     "Dunia lain / genre anime berpindah ke dunia fantasi",        "dunia lain",       "Isekai (genre berpindah ke dunia fantasi)"},
        {"tsundere",   "Karakter yang bersikap galak/dingin di luar tapi perhatian", "galak tapi sayang","Tsundere (sikap jual mahal tapi peduli)"},
        {"nakama",     "Teman seperjuangan / sahabat dekat yang sudah seperti keluarga", "sahabat",      "Nakama (rekan seperjuangan)"},
        {"chuunibyou", "Sindrom anak SMP yang berkhayal punya kekuatan gelap/super", "halu kekuatan",    "Chuunibyou / Chuu2byou (sindrom delusi kekuatan super)"},
        {"senpai",     "Kakak tingkat / senior yang lebih berpengalaman",            "senior",           "Senpai (kakak kelas / senior)"},
        {"kouhai",     "Adik tingkat / junior",                                      "junior",           "Kouhai (adik kelas / junior)"},
        {"wibu",       "Penggemar berat budaya pop Jepang (anime/manga) secara fanatik", "pecinta anime","Wibu / Weeaboo"},
        {"otaku",      "Orang yang sangat menekuni hobi tertentu (khususnya anime/manga)", "penggemar berat", "Otaku"},
        {"waifu",      "Karakter perempuan anime/manga yang dijadikan istri khayalan", "istri 2d",       "Waifu (karakter perempuan favorit)"},
        {"husbu",      "Karakter laki-laki anime/manga yang dijadikan suami khayalan", "suami 2d",       "Husbu / Husbando (karakter pria favorit)"},
        {"yandere",    "Karakter yang tampak manis namun posesif dan obsesif ekstrem", "posesif ekstrem","Yandere (cinta obsesif berbahaya)"},
        {"kuudere",    "Karakter yang sangat tenang, datar, dan jarang menunjukkan emosi", "sikap dingin","Kuudere (tenang dan ekspresi datar)"},
        {"dandere",    "Karakter pendiam dan pemalu yang hanya terbuka pada orang dekat", "pemalu",      "Dandere (pendiam dan pemalu)"},
        {"mangaka",    "Komikus / pencipta dan penggambar komik Jepang (manga)",     "komikus",          "Mangaka (pembuat manga)"},
        {"seiyuu",     "Pengisi suara karakter anime atau gim Jepang",               "pengisi suara",    "Seiyuu (voice actor Jepang)"},
        {"nani",       "Apa?! (ekspresi terkejut ikonik dalam anime)",               "apa",              "Nani?! (ungkapan kaget anime)"},
        {"filler",     "Episode tambahan anime yang tidak ada di alur cerita asli manga", "episode selingan", "Filler (episode di luar cerita utama manga)"},
        {"opening",    "Lagu dan animasi pembuka di awal episode anime",             "lagu pembuka",     "Opening / OP (lagu pembuka anime)"},
        {"cosplay",    "Hobi menggunakan kostum dan memerankan karakter anime/manga/gim", "kostum karakter", "Cosplay (Costume Play)"},
        {"gacha",      "Sistem undian acak untuk mendapatkan karakter atau item langka", "undian acak",   "Gacha (mekanisme tarikan berhadiah acak)"},
        {"femboy",     "Laki-laki yang secara sengaja mengadopsi penampilan, gaya busana, atau perilaku yang secara tradisional dianggap feminin.", "cowok feminin", "Femboy (laki-laki berpenampilan feminin)"}
    };

    const size_t count = sizeof(vocabList) / sizeof(vocabList[0]);
    for (size_t i = 0; i < count; ++i) {
        if (vocabList[i].wibuKey && vocabList[i].indoTranslation) {
            wibuToIndo.insert(vocabList[i].wibuKey, vocabList[i].indoTranslation, nullptr);
        }
        if (vocabList[i].indoKey && vocabList[i].wibuTranslation) {
            indoToWibu.insert(vocabList[i].indoKey, vocabList[i].wibuTranslation, nullptr);
        }
    }
}
