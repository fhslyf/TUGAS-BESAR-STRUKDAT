# ⚡ Panduan Eksekusi Kebut 1 Malam: Kamus Gimmick Wibu (5 Orang)

Dokumen ini berisi pembagian tugas (**5 Orang**) dan *timeline* eksekusi **5–6 Jam** untuk menyelesaikan Tugas Besar Praktikum Struktur Data (**Red-Black Tree + GUI Manga + OOP Easter Egg**).

> **Strategi Utama:** Dengan 5 orang, tugas berat seperti **Red-Black Tree** dan **GUI + Fitur Bonus** bisa dipecah agar lebih cepat selesai dan lebih aman dari risiko *bug* saat demo.

---

## 👥 Pembagian Tugas (5 Orang)

| Anggota | Fokus Utama (Role) | Rincian Tugas & Target Deliverable | Estimasi Waktu | Bobot Nilai |
| :--- | :--- | :--- | :--- | :--- |
| **Orang 1** | **RBT: Struktur Dasar & Rotasi** | • Membuat `struct Node` (`key`, `translation`, `gimmick`, `color`, `left`, `right`, `parent`) dan kerangka class `RedBlackTree`.<br>• Mengimplementasikan fungsi `leftRotate`, `rightRotate`, fungsi `search` (*case-insensitive*), serta destruktor (`~RedBlackTree`) untuk *memory cleanup* (`delete`). | 2–3 Jam | **40%** (Struktur Data) |

| **Orang 2** | **RBT: Insert & Balancing Fix-up** | • Mengimplementasikan logika BST `insert` biasa yang disambungkan dengan algoritma `insertFixup` (menangani kasus paman merah/hitam agar 5 properti RBT terjaga).<br>• Membuat fungsi pengisian **15–20 kosakata wibu** (`loadVocabulary`) ke dalam 2 pohon RBT (`Wibu ⇄ Indo`). | 2–3 Jam | **40%** (Struktur Data) |

| **Orang 3** | **OOP Gimmick & Aset Multimedia** | • Membuat 3–4 class turunan dari interface abstrak `EasterEgg` (`override renderUI`):<br>  1. `ImageMemeEgg` (menampilkan gambar meme anime).<br>  2. `SpeedLinesEgg` (menggambar garis kecepatan anime dinamis via `ImDrawList`).<br>  3. `AudioEgg` (memutar efek suara *"Nani?!"* / JoJo via `SDL_LoadWAV`).<br>• Menyiapkan aset gambar (`.png`/`.jpg`) dan audio (`.wav`) di folder `assets/`. | 2–3 Jam | **20%** (OOP & Kreativitas) |

| **Orang 4** | **GUI Manga Style & Input Utama** | • Mengubah tema starter template ImGui + SDL2 menjadi gaya **Panel Manga** (hitam-putih, border tegas, latar *speed lines*).<br>• Membuat kotak pencarian (`ImGui::InputText`), tombol **Switch Bahasa (`Wibu ⇄ Indo`)**, tampilan hasil terjemahan, dan pemanggilan `gimmick->renderUI()`.<br>• Menangani pesan *error* jika kata tidak ditemukan agar tidak *crash*. | 2–3 Jam | **25%** (Fungsionalitas GUI) |

| **Orang 5** | **Integrasi, Fitur Bonus & Dokumentasi** | • **Fitur Bonus (+10%):** Menambahkan *Autocomplete* sederhana (menampilkan saran kata yang cocok saat mengetik) atau tampilan visualisasi daftar node/warna RBT di UI.<br>• Mengurus integrasi kode antar anggota (`Git` / penggabungan file) dan memastikan kompilasi berjalan lancar di semua laptop.<br>• Menulis `README.md` (cara build & *cheat sheet* 15 kata kunci) serta merangkum materi QnA untuk seluruh tim. | 2–3 Jam | **15%** (Dokumentasi) + **10%** (Bonus) |

---

## ⏱️ Timeline Eksekusi (Target 5–6 Jam)

1. **Jam ke-1 (Setup & Kontrak Header — 30 Menit):**
   * Pastikan kelima laptop berhasil menjalankan `make run` pada starter template.
   * Sepakati nama file dan fungsi di `Node.hpp`, `RedBlackTree.hpp`, dan `EasterEgg.hpp` agar Orang 1 & 2 (tim RBT) dan Orang 3 & 4 (tim UI/Gimmick) bisa kerja paralel.
2. **Jam ke-2 s.d. Jam ke-3 (Pengerjaan Paralel):**
   * **Orang 1 & 2** berpasangan menyelesaikan RBT dan memverifikasinya lewat `std::cout` di terminal terlebih dahulu.
   * **Orang 3** fokus merakit class `EasterEgg` dan menyiapkan aset gambar/suara.
   * **Orang 4 & 5** membangun tampilan Manga UI menggunakan data *dummy* sementara, lalu Orang 5 mulai menyusun `README.md`.
3. **Jam ke-4 (Penggabungan / Merge Kode):**
   * Hubungkan RBT asli buatan Orang 1 & 2 ke dalam tampilan UI buatan Orang 4.
   * Orang 5 menambahkan fitur *autocomplete* dan menguji seluruh skenario (input huruf kapital, kata acak, *switch* bahasa).
4. **Jam ke-5 (Gladi Resik Demo & Briefing QnA):**
   * Seluruh anggota wajib memahami cara kerja **rotasi & fix-up RBT** (dijelaskan singkat oleh Orang 1 & 2) serta konsep **Polimorfisme `EasterEgg`** (dijelaskan oleh Orang 3) agar siap menjawab pertanyaan asisten.

---

## ✅ Checklist Sebelum Presentasi / Demo

- [ ] **Bebas STL Map/Set:** Tidak ada `std::map` atau `std::set` di seluruh kode.
- [ ] **5 Properti RBT Aman:** Root selalu `BLACK`, tidak ada node `RED` bertetangga (`RED-RED`), dan `delete` berjalan di destruktor.
- [ ] **Polimorfisme Bersih:** Gimmick dipanggil melalui pointer `EasterEgg*` tanpa tumpukan `if-else` berdasarkan nama kata.
- [ ] **Minimal 15 Kata Khusus Wibu:** Semua kata kunci berfungsi di kedua arah bahasa (`Wibu ⇄ Indo`) dan tercantum di `README.md`.
- [ ] **Anti-Crash:** Mencari kata yang tidak ada di kamus menampilkan pesan aman tanpa *segmentation fault*.