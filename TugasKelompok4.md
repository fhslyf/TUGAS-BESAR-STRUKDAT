## 1. Tema dan Konsep Aplikasi
 * Tema: Wibu dan Otaku (Kamus istilah Anime/Manga -> Bahasa Indonesia)
 * UI: Menggunakan style panel manga dengan efek garis kecepatan (Speed Lines). Bebas menggunakan starter template (Dear ImGui + SDL2) atau  bikin dari nol (Qt, Raylib, dll)
 * Isi Kamus: Minimal memiliki 10-15 kata khusus bertema wibu/otaku (contoh: `isekai`, `tsundere`, `nakama, chuunibyou, senpai, wibu, waifu`)
## 2. Impelementasi Utama: RBT
* Wajib buat dari NOL: Gak boleh pake kontainer bawaan STL seperti `std::map` atau `std::test`.
* Struktur Node: Harus memuat field key  (case-insensitive), translation, gimmick. color (RED/BLACK), serta pointer `left, right, dan parent`
## 3. OOP Polymorphism
* Arsitektur Kode: Semua Gimmick wajib `inheritance` dan mengimplementasikan interface abstrakk `easter egg`  (`virtual void renderUI(...) = 0`) agar terhindar dari tumpukan `if-else`.
* Ide Gimmick Spesifik Tema:
	- Memutar _sound effect_ ikonik (seperti _"Nani?!"_ atau lagu meme JoJo _"To be continued"_).
	- Menampilkan animasi garis kecepatan (_speed lines_) anime pada panel visual.  
	- Memunculkan _pop-up_ gambar karakter anime dengan ekspresi lucu.
## 4. Fungsionalitas Dasar & Dokumentasi
* FItur APP: Mendukung pergantian arah terjemahan (D ⇄ EN) dan menangani pencarian kata yang tidak terdaftar tanpa membuat aplikasi crash
* Dokumentasi & Demo: Menyertakan cara kompilasi atau build serta cheatsheet gimmick di README, serta siap menjelaskan alur kode saat presentasi
* Fitur Opsional: Tambahin fitur autocomplete saat mengetik atau visualizer grafik RBT langsung di UI
