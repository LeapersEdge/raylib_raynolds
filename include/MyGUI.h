#pragma once

#include "rlImGui.h"
#include "imgui.h"

class MyGUI
{
public:
    MyGUI(bool dark_theme);

    void Render();
    void Shutdown();
private:
    // private data ------------------------------------

    // plz no touch this one variable
    bool open_main_dockspace;
    ImGuiDockNodeFlags main_dockspace_flags;
public:
    // public data -------------------------------------

private:
    // private functions -------------------------------
    void HelpMarker(const char* desc);
    void Setup_Main_Docking_Window(bool* open);

public:
    // public functions --------------------------------
    MyGUI(MyGUI &other) = delete;
    void operator=(const MyGUI&) = delete;
};

