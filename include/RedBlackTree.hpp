#pragma once

#include <string>
#include "EasterEgg.hpp"

/**
 * ============================================================================
 * SKELETON RED-BLACK TREE (UNTUK KELOMPOK JALUR RBT)
 * ============================================================================
 * Mahasiswa WAJIB mengimplementasikan seluruh algoritma RBT sendiri dari nol:
 * 1. Struct/Class Node (key, translation, pointer EasterEgg, color RED/BLACK, parent, left, right)
 * 2. Operasi Rotasi Kiri (Left Rotation) & Rotasi Kanan (Right Rotation)
 * 3. Prosedur Penyeimbangan Insert (Insert Fix-Up) untuk mematuhi 5 aturan RBT
 * 4. Algoritma Pencarian (Search) dengan efisiensi O(log N)
 * 5. Destruktor untuk membersihkan seluruh node dari memori (delete)
 *
 * DILARANG MENGGUNAKAN std::map / std::set DARI STL!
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
    Node* left;
    Node* right;
    Node* parent;

    Node(const std::string& k, const std::string& t, EasterEgg* g = nullptr)
        : key(k), translation(t), gimmick(g), color(RED),
          left(nullptr), right(nullptr), parent(nullptr) {}
};

class RedBlackTree {
private:
    Node* root;

    // Helper: ubah string menjadi huruf kecil (case-insensitive)
    static std::string toLower(const std::string& s) {
        std::string res = s;
        for (size_t i = 0; i < res.size(); ++i) {
            if (res[i] >= 'A' && res[i] <= 'Z') {
                res[i] = static_cast<char>(res[i] - 'A' + 'a');
            }
        }
        return res;
    }

    // implementasikan leftRotate & rightRotate
    // cuma stub kosong biar kode Orang 2 bisa dicompile
    void leftRotate(Node* x) {
        // TODO [ORANG 1]: Implementasikan rotasi kiri
        (void)x;
    }

    void rightRotate(Node* y) {
        // TODO [ORANG 1]: Implementasikan rotasi kanan
        (void)y;
    }
    
    // (Insert Fix-Up)
    // Menangani Red-Red Violation (Kasus Paman Merah & Paman Hitam)
    void insertFixup(Node* z) {
        while (z != root && z->parent != nullptr && z->parent->color == RED) {
            Node* parent = z->parent;
            Node* grandparent = parent->parent;
            if (!grandparent) break;

            // Kasus A: Parent adalah anak KIRI dari Grandparent
            if (parent == grandparent->left) {
                Node* uncle = grandparent->right;

                // Kasus 1: Paman berwarna MERAH -> Recoloring
                if (uncle != nullptr && uncle->color == RED) {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    z = grandparent;
                } else {
                    // Kasus 2: Paman HITAM & z adalah anak KANAN (Zig-Zag / Segitiga)
                    if (z == parent->right) {
                        z = parent;
                        leftRotate(z);
                        if (z->parent != grandparent) {
                            parent = z->parent;
                            grandparent = (parent != nullptr) ? parent->parent : nullptr;
                        }
                    }
                    // Kasus 3: Paman HITAM & z adalah anak KIRI (Garis Lurus)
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

                // Kasus 1: Paman berwarna MERAH -> Recoloring
                if (uncle != nullptr && uncle->color == RED) {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    z = grandparent;
                } else {
                    // Kasus 2: Paman HITAM & z adalah anak KIRI (Zig-Zag / Segitiga)
                    if (z == parent->left) {
                        z = parent;
                        rightRotate(z);
                        if (z->parent != grandparent) {
                            parent = z->parent;
                            grandparent = (parent != nullptr) ? parent->parent : nullptr;
                        }
                    }
                    // Kasus 3: Paman HITAM & z adalah anak KANAN (Garis Lurus)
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

        // Properti 2 RBT: Root WAJIB selalu berwarna HITAM
        if (root != nullptr) {
            root->color = BLACK;
        }
    }

public:
    RedBlackTree() : root(nullptr) {
        // Inisialisasi tree kosong
    }

    ~RedBlackTree() {
        // Bersihkan seluruh node dengan rekursif / post-order traversal (delete)
    }

    //  BST Insert + Panggilan RBT Insert Fix-Up

    bool insert(const std::string& key, const std::string& translation, EasterEgg* gimmick = nullptr) {
        std::string normalizedKey = toLower(key);
        if (normalizedKey.empty()) {
            return false;
        }

        Node* y = nullptr;
        Node* x = root;

        // 1. Cari posisi sisip seperti Binary Search Tree (BST) biasa
        while (x != nullptr) {
            y = x;
            if (normalizedKey == x->key) {
                // Jika kata sudah ada, perbarui terjemahan & gimmick tanpa duplikasi node
                x->translation = translation;
                if (gimmick != nullptr) {
                    x->gimmick = gimmick;
                }
                return false;
            } else if (normalizedKey < x->key) {
                x = x->left;
            } else {
                x = x->right;
            }
        }

        // 2. Alokasi node baru (warna awal selalu RED)
        Node* newNode = new Node(normalizedKey, translation, gimmick);
        newNode->parent = y;

        if (y == nullptr) {
            root = newNode;
        } else if (normalizedKey < y->key) {
            y->left = newNode;
        } else {
            y->right = newNode;
        }

        // 3. Seimbangkan pohon dengan RBT Insert Fix-Up
        insertFixup(newNode);
        return true;
    }

    // Cari kata pada RBT
    bool search(const std::string& key, std::string& outTranslation, EasterEgg*& outGimmick) {
        // [TUGAS ORANG 1]: Implementasikan pencarian O(log N) case-insensitive
        (void)key; (void)outTranslation; (void)outGimmick;
        return false;
    }
};

// 20 Kosakata Wibu ke 2 Pohon RBT (Wibu Indo)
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
        {"gacha",      "Sistem undian acak untuk mendapatkan karakter atau item langka", "undian acak",   "Gacha (mekanisme tarikan berhadiah acak)"}
    };

    const size_t count = sizeof(vocabList) / sizeof(vocabList[0]);
    for (size_t i = 0; i < count; ++i) {
        wibuToIndo.insert(vocabList[i].wibuKey, vocabList[i].indoTranslation, nullptr);
        indoToWibu.insert(vocabList[i].indoKey, vocabList[i].wibuTranslation, nullptr);
    }
}
