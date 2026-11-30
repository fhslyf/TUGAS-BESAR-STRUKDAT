#pragma once

#include "imgui.h"

class ThemeHelper {
public:
    static ImVec4 mangaInk() {
        return ImVec4(15.0f / 255.0f, 15.0f / 255.0f, 18.0f / 255.0f, 1.00f);
    }

    static ImVec4 animeRed() {
        return ImVec4(218.0f / 255.0f, 28.0f / 255.0f, 41.0f / 255.0f, 1.00f);
    }

    static ImVec4 animeYellow() {
        return ImVec4(250.0f / 255.0f, 204.0f / 255.0f, 21.0f / 255.0f, 1.00f);
    }

    static ImVec4 screentoneGray() {
        return ImVec4(0.84f, 0.83f, 0.80f, 1.00f);
    }

    static void applyMangaTheme() {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding    = 0.0f;
        style.ChildRounding     = 0.0f;
        style.FrameRounding     = 0.0f;
        style.PopupRounding     = 0.0f;
        style.ScrollbarRounding = 0.0f;
        style.GrabRounding      = 0.0f;
        style.TabRounding       = 0.0f;

        style.WindowBorderSize  = 2.5f;
        style.ChildBorderSize   = 2.5f;
        style.FrameBorderSize   = 2.0f;
        style.PopupBorderSize   = 2.5f;

        ImVec4* colors = style.Colors;
        colors[ImGuiCol_Text]                 = mangaInk();
        colors[ImGuiCol_TextDisabled]         = ImVec4(0.45f, 0.45f, 0.48f, 1.00f);
        colors[ImGuiCol_WindowBg]             = ImVec4(243.0f / 255.0f, 240.0f / 255.0f, 231.0f / 255.0f, 1.00f);
        colors[ImGuiCol_ChildBg]              = ImVec4(252.0f / 255.0f, 252.0f / 255.0f, 249.0f / 255.0f, 1.00f);
        colors[ImGuiCol_PopupBg]              = ImVec4(252.0f / 255.0f, 252.0f / 255.0f, 249.0f / 255.0f, 1.00f);
        colors[ImGuiCol_Border]               = mangaInk();
        colors[ImGuiCol_BorderShadow]         = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);

        colors[ImGuiCol_FrameBg]              = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
        colors[ImGuiCol_FrameBgHovered]       = ImVec4(0.98f, 0.96f, 0.88f, 1.00f);
        colors[ImGuiCol_FrameBgActive]        = ImVec4(0.99f, 0.93f, 0.72f, 1.00f);

        colors[ImGuiCol_Button]               = animeRed();
        colors[ImGuiCol_ButtonHovered]        = ImVec4(185.0f / 255.0f, 20.0f / 255.0f, 32.0f / 255.0f, 1.00f);
        colors[ImGuiCol_ButtonActive]         = mangaInk();

        colors[ImGuiCol_Header]               = animeYellow();
        colors[ImGuiCol_HeaderHovered]        = ImVec4(235.0f / 255.0f, 185.0f / 255.0f, 15.0f / 255.0f, 1.00f);
        colors[ImGuiCol_HeaderActive]         = animeRed();

        colors[ImGuiCol_TableHeaderBg]        = mangaInk();
        colors[ImGuiCol_TableBorderStrong]    = mangaInk();
        colors[ImGuiCol_TableBorderLight]     = ImVec4(0.75f, 0.74f, 0.70f, 1.00f);
        colors[ImGuiCol_TableRowBg]           = ImVec4(252.0f / 255.0f, 252.0f / 255.0f, 249.0f / 255.0f, 1.00f);
        colors[ImGuiCol_TableRowBgAlt]        = ImVec4(243.0f / 255.0f, 240.0f / 255.0f, 231.0f / 255.0f, 1.00f);

        colors[ImGuiCol_SliderGrab]           = animeRed();
        colors[ImGuiCol_SliderGrabActive]     = mangaInk();
        colors[ImGuiCol_Separator]            = mangaInk();
    }
};