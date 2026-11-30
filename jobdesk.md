# ⚡ Panduan Eksekusi Kebut 1 Malam: Kamus Gimmick Wibu (Kelompok 4)

Dokumen ini berisi pembagian tugas (**4 Orang**) dan *timeline* eksekusi **6 Jam** untuk menyelesaikan Tugas Besar Praktikum Struktur Data (**Red-Black Tree + GUI Manga + OOP Easter Egg**).

> **Strategi Utama:** Gunakan *starter template* **Dear ImGui + SDL2** bawaan repositori dan lakukan pengerjaan secara paralel menggunakan kontrak *header file* agar tidak ada anggota yang saling menunggu.

---

## 👥 Pembagian Tugas (4 Orang)

| Anggota | Fokus Utama | Rincian Tugas & Target Deliverable | Estimasi Waktu | Bobot Nilai |
| :--- | :--- | :--- | :---: | :---: |
| **Orang 1** | **Struktur Data RBT (Core)** | • Membuat `struct Node` (`key`, `translation`, `gimmick`, `color`, `left`, `right`, `parent`) dan `class RedBlackTree` dari nol (tanpa STL map/set).<br>• Mengimplementasikan `insert`, `search` (case-insensitive), `leftRotate`, `rightRotate`, dan `insertFixup`.<br>• Membuat destruktor (`~RedBlackTree`) untuk menghapus semua node dengan `delete` (bebas *memory leak*).<br>• *(Opsional)* Fungsi *prefix search* untuk autocomplete. | 3–4 Jam | **40%** |
| **Orang 2** | **OOP Gimmick & Aset** | • Membuat minimal 3 class turunan dari `EasterEgg` (`override renderUI`):<br>  1. `ImageMemeEgg`: Menampilkan gambar meme/karakter anime.<br>  2. `SpeedLinesEgg`: Menggambar animasi garis kecepatan (*speed lines*) menggunakan `ImDrawList` bawaan ImGui.<br>  3. `AudioEgg`: Memutar efek suara (*"Nani?!"* / JoJo *"To be continued"*) menggunakan `SDL_LoadWAV` & `SDL_OpenAudioDevice`.<br>• Menyiapkan aset gambar (`.png`/`.jpg`) dan audio (`.wav`) di folder `assets/`. | 2–3 Jam | **20%** |
| **Orang 3** | **GUI Manga & Integrasi Input** | • Mengubah tema starter template ImGui + SDL2 menjadi gaya **panel manga** (hitam-putih, border tegas, latar *speed lines* statis).<br>• Membuat input pencarian (`ImGui::InputText`), tombol **Switch Bahasa (`Wibu ⇄ Indo`)**, kotak hasil terjemahan, dan pemanggilan `node->gimmick->renderUI()`.<br>• Menangani kondisi *"Kata tidak ditemukan"* tanpa menyebabkan aplikasi *crash*. | 2–3 Jam | **25%** |
| **Orang 4** | **Data Kamus, Build & Dokumentasi** | • Menyusun minimal **15–20 kosakata wibu/otaku** (`isekai`, `tsundere`, `nakama`, `chuunibyou`, `senpai`, `waifu`, `wibu`, dll) beserta artinya.<br>• Mengisi 2 pohon RBT (`rbtWibuToIndo` dan `rbtIndoToWibu`) agar fitur *switch* bahasa berjalan bolak-balik.<br>• Memastikan kompilasi (`Makefile` / `CMakeLists.txt`) berjalan lancar di semua laptop.<br>• Menulis `README.md` berisi cara build dan **Cheat Sheet Kata Kunci** serta rangkuman penjelasan kode untuk QnA. | 2–3 Jam | **15%** |

---

## ⏱️ Timeline Eksekusi (Total 6 Jam)

### 1. Jam ke-1: Setup & Kontrak Interface (45 Menit)
- Pastikan semua laptop bisa menjalankan `make run` pada repositori *starter template*.
- Sepakati nama file dan fungsi utama sebelum mulai menulis kode di file masing-masing:
  - `include/EasterEgg.hpp` (Orang 2)
  - `include/RedBlackTree.hpp` & `src/RedBlackTree.cpp` (Orang 1)
  - `src/main.cpp` (Orang 3 & Orang 4)

### 2. Jam ke-2 s.d. Jam ke-4: Pengerjaan Paralel (3 Jam)
- **Orang 1** fokus penuh menyelesaikan algoritma penyeimbangan RBT (`leftRotate`, `rightRotate`, `insertFixup`) dan mengujinya via terminal (`std::cout`).
- **Orang 2** membuat class turunan `EasterEgg` dan menyiapkan file aset (`.png` dan `.wav`).
- **Orang 3** mendesain layout GUI manga menggunakan data *dummy* sementara agar tidak perlu menunggu RBT selesai.
- **Orang 4** menyusun 15+ entri kosakata wibu + pasangan gimmick-nya, serta mulai menyusun draf `README.md`.

### 3. Jam ke-5: Penggabungan Kode & Testing (1 Jam)
- Gabungkan kode dari seluruh cabang (*branch*) ke `main`.
- Hubungkan GUI (Orang 3) dengan RBT asli (Orang 1) dan daftar kosakata (Orang 4).
- **Checklist Pengujian Wajib:**
  - [ ] Semua 15+ kata kunci menampilkan arti dan memicu Easter Egg dengan benar.
  - [ ] Pencarian bersifat *case-insensitive* (`ISEKAI`, `isekai`, `Isekai` menghasilkan output sama).
  - [ ] Tombol *switch* bahasa (`Wibu ⇄ Indo`) berfungsi akurat.
  - [ ] Memasukkan kata yang tidak terdaftar tidak menyebabkan *Segmentation Fault*.

### 4. Jam ke-6: Briefing & Simulasi QnA (45 Menit)
- **Orang 1** menjelaskan alur rotasi RBT dan manajemen pointer (`new`/`delete`) kepada seluruh anggota.
- **Orang 2** menjelaskan konsep *Inheritance* dan *Polymorphism* (`virtual void renderUI`) kepada seluruh anggota.
- **Orang 4** memastikan `README.md` sudah memuat cara build dan daftar *cheat sheet* kata kunci gimmick.

---

## 💡 Tips Anti-Gagal Kebut 1 Malam
1. **Gunakan Format `.wav` untuk Audio:** SDL2 mendukung pemutaran file `.wav` secara langsung tanpa perlu menginstal library eksternal tambahan seperti `SDL_mixer`.
2. **Manfaatkan `ImDrawList` untuk Efek Visual:** Untuk efek *speed lines* anime, gunakan fungsi gambar garis `ImGui::GetWindowDrawList()->AddLine(...)` agar ringan dan tidak bergantung pada file gambar eksternal.
3. **Pisahkan File Kode:** Hindari mengedit `main.cpp` secara bersamaan oleh lebih dari 1 orang untuk mencegah *merge conflict* di Git.