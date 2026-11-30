== Windows ==
# Dependency
pacman -S mingw-w64-x86_64-gcc 
pacman -S mingw-w64-x86_64-SDL2 cmake

# Clone repository
git clone <URL_REPOSITORY>

# Masuk ke folder proyek
cd TUGAS-BESAR-STRUKDAT

# Buat folder build
mkdir build

# Masuk ke folder build
cd build

# Konfigurasi CMake
cmake ..

# Kompilasi program
cmake --build .

# Jalankan aplikasi
.\kamus_app.exe

== Linux ==
# Dependency
sudo apt update
sudo apt install build-essential cmake ninja-build libsdl2-dev git

# Clone repository
git clone <URL_REPOSITORY>

# Masuk ke folder proyek
cd TUGAS-BESAR-STRUKDAT

# Buat folder build
mkdir build
cd build

# Konfigurasi
cmake ..

# Kompilasi
cmake --build .

# Jalankan aplikasi
./kamus_app

== MacOS ==
# Dependency
brew install cmake ninja sdl2

# Clone repository
git clone <URL_REPOSITORY>

# Masuk ke folder proyek
cd TUGAS-BESAR-STRUKDAT

# Buat folder build
mkdir build
cd build

# Konfigurasi
cmake ..

# Kompilasi
cmake --build .

# Jalankan aplikasi
./kamus_app