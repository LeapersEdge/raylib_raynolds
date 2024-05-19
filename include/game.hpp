#pragma once

#include "boid.hpp"
#include "debug.hpp"
#include "raylib.h"
#include "raylib-cpp.hpp"
#include <vector>
#include <chrono>

class Game
{
public:
    Game(raylib::Camera2D& cam, unsigned int *screen_width, unsigned int *screen_height);

    void Init();
    void Shutdown();

    void Update(double delta_time);
    void Render();
    void Post_Update();
private:
    // user funcs
    
private:
    // outside variables
    unsigned int *screen_width;
    unsigned int *screen_height;
    raylib::Camera2D& cam;

    // user variables
    std::vector<Boid> boids;

    // variables for GUI
    double cohesion_factor = 0.005;
    double avoidence_factor = 0.05;
    double alignment_factor = 0.05;

    // all in pixels
    unsigned int cohesion_visual_field_radius = 200;
    unsigned int avoidence_visual_field_radius = 20;
    unsigned int alignment_visual_field_radius = 200;

    unsigned int number_of_boids = 1;
    void Update_Boids_In_Game();
};
