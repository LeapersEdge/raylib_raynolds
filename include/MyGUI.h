#pragma once

#include "rlImGui.h"
#include "imgui.h"
#include "game.hpp"

class MyGUI
{
public:
    MyGUI(bool dark_theme, Game* game);

    void Render();
    void Shutdown();
private:
    // private data ------------------------------------
    Game* game;

    // plz no touch this one variable
    bool open_main_dockspace;
    ImGuiDockNodeFlags main_dockspace_flags;
public:
    // public data -------------------------------------

private:
    // private functions -------------------------------
    void HelpMarker(const char* desc);
    void Setup_Main_Docking_Window(bool* open);

    void Render_Game_Variables_Window();
    void Render_Individual_Boat_Draw_Settings();
public:
    // public functions --------------------------------
    MyGUI(MyGUI &other) = delete;
    void operator=(const MyGUI&) = delete;
};

