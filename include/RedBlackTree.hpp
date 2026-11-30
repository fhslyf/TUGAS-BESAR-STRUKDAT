#pragma once

#include <iostream>
#include <cctype>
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
class RedBlackTree {
public:
enum class Color {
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
             Color c = Color::RED,
             Node* p = nullptr,
             Node* l = nullptr,
             Node* r = nullptr)
            : key(k), translation(tr), gimmick(gm), color(c), parent(p), left(l), right(r) {}
    };

private:
    Node* root;

    static std::string toLower(const std::string& text) {
        std::string result = text;
        for (char& ch : result) {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }
        return result;
    }

    // Post-order traversal: bersihkan anak kiri & kanan dulu sebelum delete node saat ini
    void destroyTree(Node* node) {
        if (node == nullptr) {
            return;
        }
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

    // Rotasi kiri di sekitar node x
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

    // Rotasi kanan di sekitar node y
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

    // Menjaga 5 sifat Red-Black Tree setelah penyisipan node baru z
    void insertFixup(Node* z) {
        while (z != nullptr && z != root &&
               z->parent != nullptr && z->parent->color == Color::RED) {
            Node* parent = z->parent;
            Node* grandparent = parent->parent;
            if (grandparent == nullptr) {
                break;
            }

            if (parent == grandparent->left) {
                Node* uncle = grandparent->right;

                // Kasus 1: Uncle berwarna RED -> recolor parent, uncle, dan grandparent
                if (uncle != nullptr && uncle->color == Color::RED) {
                    parent->color = Color::BLACK;
                    uncle->color = Color::BLACK;
                    grandparent->color = Color::RED;
                    z = grandparent;
                } else {
                    // Kasus 2: z berada di anak kanan parent -> leftRotate pada parent
                    if (z == parent->right) {
                        z = parent;
                        leftRotate(z);
                        parent = z->parent;
                        grandparent = (parent != nullptr) ? parent->parent : nullptr;
                    }

                    // Kasus 3: z berada di anak kiri parent -> recolor & rightRotate pada grandparent
                    if (parent != nullptr) {
                        parent->color = Color::BLACK;
                    }
                    if (grandparent != nullptr) {
                        grandparent->color = Color::RED;
                        rightRotate(grandparent);
                    }
                }
            } else {
                Node* uncle = grandparent->left;

                // Kasus 1 (simetris): Uncle berwarna RED -> recolor
                if (uncle != nullptr && uncle->color == Color::RED) {
                    parent->color = Color::BLACK;
                    uncle->color = Color::BLACK;
                    grandparent->color = Color::RED;
                    z = grandparent;
                } else {
                    // Kasus 2 (simetris): z berada di anak kiri parent -> rightRotate pada parent
                    if (z == parent->left) {
                        z = parent;
                        rightRotate(z);
                        parent = z->parent;
                        grandparent = (parent != nullptr) ? parent->parent : nullptr;
                    }

                    // Kasus 3 (simetris): z berada di anak kanan parent -> recolor & leftRotate pada grandparent
                    if (parent != nullptr) {
                        parent->color = Color::BLACK;
                    }
                    if (grandparent != nullptr) {
                        grandparent->color = Color::RED;
                        leftRotate(grandparent);
                    }
                }
            }
        }

        if (root != nullptr) {
            root->color = Color::BLACK;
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

    // TODO: Sisipkan kata, terjemahan, dan pointer gimmick ke dalam RBT
    bool insert(const std::string& key, const std::string& translation, EasterEgg* gimmick = nullptr) {
        std::string targetLower = toLower(key);
        Node* parent = nullptr;
        Node* curr = root;

        while (curr != nullptr) {
            parent = curr;
            std::string currLower = toLower(curr->key);

            if (targetLower < currLower) {
                curr = curr->left;
            } else if (targetLower > currLower) {
                curr = curr->right;
            } else {
                return false;
            }
        }

        Node* newNode = new Node(key, translation, gimmick, Color::RED, parent, nullptr, nullptr);

        if (parent == nullptr) {
            root = newNode;
        } else if (targetLower < toLower(parent->key)) {
            parent->left = newNode;
        } else {
            parent->right = newNode;
        }

        insertFixup(newNode);
        return true;
    }

    // TODO: Cari kata pada RBT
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
