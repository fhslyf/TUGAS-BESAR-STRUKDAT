CXX = g++
TARGET_NAME = kamus_app

ifeq ($(OS),Windows_NT)
    # Prioritaskan toolchain MSYS2 agar tidak bentrok dengan DLL lain di PATH (misal PostgreSQL/PHP)
    ifneq ($(wildcard C:/msys64/ucrt64/bin/g++.exe),)
        export PATH := C:\msys64\ucrt64\bin;$(PATH)
    else ifneq ($(wildcard C:/msys64/mingw64/bin/g++.exe),)
        export PATH := C:\msys64\mingw64\bin;$(PATH)
    endif
    ifeq ($(MSYSTEM),)
        # Native Windows (PowerShell / CMD / VS Code)
        SHELL := cmd.exe
        NULL_DEV := NUL
        EXE_EXT := .exe
        MKDIR_BIN = if not exist bin mkdir bin
        RUN_CMD = $(subst /,\,$(TARGET))
    else
        # MSYS2 / Unix-like shell on Windows
        NULL_DEV := /dev/null
        EXE_EXT := .exe
        MKDIR_BIN = mkdir -p bin
        RUN_CMD = ./$(TARGET)
    endif
    ifeq ($(origin SDL_CFLAGS), undefined)
        SDL_CFLAGS := $(shell pkg-config --cflags sdl2 2>$(NULL_DEV))
    endif
    ifeq ($(strip $(SDL_CFLAGS)),)
        SDL_CFLAGS := -IC:/msys64/ucrt64/include -IC:/msys64/ucrt64/include/SDL2 -Dmain=SDL_main
    endif
    ifeq ($(origin SDL_LIBS), undefined)
        SDL_LIBS := $(shell pkg-config --libs sdl2 2>$(NULL_DEV))
    endif
    ifeq ($(strip $(SDL_LIBS)),)
        SDL_LIBS := -LC:/msys64/ucrt64/lib -lmingw32 -lSDL2main -lSDL2
    endif
    EXTRA_LDFLAGS := -static-libgcc -static-libstdc++ -Wl,-Bstatic,--whole-archive -lwinpthread -Wl,--no-whole-archive,-Bdynamic
else
    # Linux / macOS
    EXE_EXT :=
    MKDIR_BIN = mkdir -p bin
    RUN_CMD = ./$(TARGET)
    ifeq ($(origin SDL_CFLAGS), undefined)
        SDL_CFLAGS := $(shell pkg-config --cflags sdl2 2>/dev/null)
    endif
    ifeq ($(strip $(SDL_CFLAGS)),)
        SDL_CFLAGS := -I/usr/include/SDL2
    endif
    ifeq ($(origin SDL_LIBS), undefined)
        SDL_LIBS := $(shell pkg-config --libs sdl2 2>/dev/null)
    endif
    ifeq ($(strip $(SDL_LIBS)),)
        SDL_LIBS := -lSDL2
    endif
    EXTRA_LDFLAGS := -ldl
endif

CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude -Ilibs -Ilibs/imgui $(SDL_CFLAGS)
LDFLAGS = $(SDL_LIBS) $(EXTRA_LDFLAGS)

TARGET = bin/$(TARGET_NAME)$(EXE_EXT)
SRC_DIRS = src libs/imgui

SRCS = src/main.cpp \
       src/MangaUI.cpp \
       src/EasterEgg.cpp \
       libs/imgui/imgui.cpp \
       libs/imgui/imgui_draw.cpp \
       libs/imgui/imgui_tables.cpp \
       libs/imgui/imgui_widgets.cpp \
       libs/imgui/imgui_impl_sdl2.cpp \
       libs/imgui/imgui_impl_sdlrenderer2.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@$(MKDIR_BIN)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)
	@echo ==========================================================
	@echo Build Sukses! Jalankan aplikasi dengan: $(RUN_CMD)
	@echo atau ketik: make run
	@echo ==========================================================

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	@$(RUN_CMD)

clean:
ifeq ($(OS),Windows_NT)
ifeq ($(MSYSTEM),)
	@if exist bin rmdir /s /q bin
	@del /q /f $(subst /,\,$(OBJS)) 2>NUL
else
	rm -rf bin $(OBJS)
endif
else
	rm -rf bin $(OBJS)
endif

.PHONY: all run clean