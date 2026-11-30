# A. Pertanyaan tentang Red-Black Tree
1. Mengapa menggunakan Red-Black Tree dibandingkan Binary Search Tree biasa?

Karena Binary Search Tree biasa bisa menjadi tidak seimbang ketika data dimasukkan dalam urutan tertentu. Akibatnya, pencarian dapat memiliki kompleksitas O(n). Red-Black Tree menjaga keseimbangan pohon melalui aturan pewarnaan dan rotasi sehingga operasi pencarian, penyisipan, dan penghapusan memiliki kompleksitas O(log n).

2. Apa fungsi warna merah dan hitam pada Red-Black Tree?

Warna digunakan untuk menjaga keseimbangan pohon berdasarkan lima aturan Red-Black Tree. Aturan tersebut membatasi perbedaan panjang jalur dari root ke leaf sehingga pohon tetap seimbang.

3. Apa yang terjadi ketika aturan Red-Black Tree dilanggar?

Program melakukan proses perbaikan atau fix-up. Proses tersebut dapat melibatkan recoloring, left rotation, maupun right rotation.

4. Apa perbedaan Left Rotation dan Right Rotation?
- Left Rotation mengubah posisi node dengan memindahkan subtree kanan ke posisi yang lebih tinggi.
- Right Rotation melakukan kebalikannya, yaitu memindahkan subtree kiri ke posisi yang lebih tinggi.
Keduanya digunakan untuk memperbaiki struktur pohon tanpa merusak aturan Binary Search Tree.

# B. Pertanyaan tentang fitur autocomplete
Ini bagian yang paling penting untuk kamu kuasai karena merupakan kontribusimu.

5. Bagaimana cara kerja autocomplete pada aplikasi kalian?

Autocomplete bekerja dengan mengambil prefix dari input pengguna, kemudian membandingkannya dengan key yang tersimpan di Red-Black Tree. Kata yang memiliki awalan sesuai input akan dimasukkan ke daftar saran dan ditampilkan kepada pengguna.

6. Mengapa menggunakan Inorder Traversal?

Karena Inorder Traversal mengunjungi node dengan urutan kiri, root, kemudian kanan. Pada Binary Search Tree, proses tersebut menghasilkan data secara terurut alfabetis. Dengan demikian, saran autocomplete dapat ditampilkan secara alfabetis.

7. Mengapa autocomplete dibatasi maksimal 8 saran?

Untuk membatasi jumlah rekomendasi yang ditampilkan agar antarmuka tetap ringkas dan tidak terlalu penuh.

8. Apakah autocomplete sama dengan pencarian biasa?

Tidak. Autocomplete mencari kata berdasarkan prefix atau awalan, sedangkan pencarian biasa mencari kata yang sesuai dengan key secara keseluruhan.

# C. Pertanyaan tentang integrasi dan GUI
9. Apa peran SDL2 dan Dear ImGui dalam proyek ini?

SDL2 digunakan untuk menangani kebutuhan dasar aplikasi seperti window dan rendering, sedangkan Dear ImGui digunakan untuk membangun komponen antarmuka pengguna seperti tombol, input pencarian, dan tampilan informasi.

10. Bagaimana aplikasi menentukan arah penerjemahan?

Aplikasi menggunakan variabel isWibuToIndo untuk menentukan pohon yang digunakan. Jika bernilai true, aplikasi menggunakan pohon Wibu ke Indonesia. Jika false, aplikasi menggunakan pohon Indonesia ke Wibu.

11. Bagaimana memastikan program dapat dijalankan setelah kode beberapa anggota digabungkan?

Dengan melakukan integrasi kode melalui Git, memeriksa dependensi, memastikan konfigurasi build sesuai, kemudian melakukan kompilasi dan pengujian aplikasi.