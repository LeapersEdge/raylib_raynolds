#pragma once

#include "boid.hpp"
#include "debug.hpp"
#include "global_defines.hpp"
#include "raylib.h"
#include "raylib-cpp.hpp"
#include <cmath>
#include <vector>
#include <random>

class Game
{
public:
    Game(raylib::Camera2D& cam, unsigned int *screen_width, unsigned int *screen_height, int* PIXELS_PER_METER);

    void Init();
    void Shutdown();

    void Update(double delta_time);
    void Render();
    void Post_Update();
public:
    // variables for GUI
    int *PIXELS_PER_METER;
    
    double cohesion_factor = 0.005;
    double avoidence_factor = 0.5;
    double alignment_factor = 0.05;

    float cohesion_visual_field_radius = 200.0f / *PIXELS_PER_METER;
    float avoidence_visual_field_radius = 35.0f / *PIXELS_PER_METER;
    float alignment_visual_field_radius = 200.0f / *PIXELS_PER_METER;

    float side_angel_view = M_PI;
    float side_angel_view_degrees = 180;

    int number_of_boids = 1;   
    double speed_limit = 2;
private:
    std::random_device rd;
    std::mt19937 rng;
    std::uniform_real_distribution<double> real_dist_zero_one;

    // outside variables
    unsigned int *screen_width;
    unsigned int *screen_height;
    raylib::Camera2D& cam;

    // user variables
    std::vector<Boid> boids;

    unsigned int last_number_of_boids = 0;
    void Adjust_Number_Of_Boids();
    void Update_Boids_Accelerations_In_Game();
    void Apply_Cohesion(unsigned int boid_index);
    void Apply_Avoidence(unsigned int boid_index);
    void Apply_Alignment(unsigned int boid_index);
    void Limit_Speed(unsigned int boid_index);
    void Teleport_Boids_Inside_Screen();
};
