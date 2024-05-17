#pragma once

#include "debug.hpp"
#include "raylib.h"
#include "raylib-cpp.hpp"
#include "MyGUI.h"

class Game
{
public:
    Game(raylib::Camera2D& cam, unsigned int *screen_width, unsigned int *screen_height);

    void Init();
    void Shutdown();

    void Update();
    void Render();
    void Post_Update();
private:
    // user funcs

private:
    unsigned int *screen_width;
    unsigned int *screen_height;
    raylib::Camera2D& cam;
    MyGUI gui;
};
