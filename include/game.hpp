#pragma once

#include "Vector2.hpp"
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
    static constexpr int MAX_NUMBER_OF_BOIDS = 100;
    
    // variables for GUI
    int *PIXELS_PER_METER;
    
    double cohesion_factor = 0.050;
    double avoidence_factor = 0.5;
    double alignment_factor = 0.50;
    double turn_factor = 1.0;
    
    float cohesion_visual_field_radius = 200.0f / *PIXELS_PER_METER;
    float avoidence_visual_field_radius = 35.0f / *PIXELS_PER_METER;
    float alignment_visual_field_radius = 200.0f / *PIXELS_PER_METER;
    float containment_field_margin = 250.0f / *PIXELS_PER_METER;

    float side_angel_view = M_PI;
    float side_angel_view_degrees = 180;

    int number_of_boids = 100;   
    double speed_limit = 2.0;
    float minimal_speed = 0.95f;
    double angular_power = 1.5f;

    bool draw_boids_cohesion_visual_field[MAX_NUMBER_OF_BOIDS];
    bool draw_boids_alignment_visual_field[MAX_NUMBER_OF_BOIDS];
    bool draw_boids_avoidence_visual_field[MAX_NUMBER_OF_BOIDS];
    bool draw_boids_cohesion_acceleration_vec[MAX_NUMBER_OF_BOIDS];
    bool draw_boids_alignment_acceleration_vec[MAX_NUMBER_OF_BOIDS];
    bool draw_boids_avoidence_acceleration_vec[MAX_NUMBER_OF_BOIDS];
    bool draw_boids_total_acceleration_vec[MAX_NUMBER_OF_BOIDS];
    float draw_acceleration_scale = 1.0f;

    int simulation_speed = 25;

    bool multithread = true;
    bool behave_angular_velocity = false;

    void Update_All_Boids_Positions(unsigned int boid_index, raylib::Vector2 position, double theta);
private:
    std::random_device rd;
    std::mt19937 rng;
    std::uniform_real_distribution<double> real_dist_zero_one;

    // outside variables
    unsigned int *screen_width;
    unsigned int *screen_height;
    raylib::Camera2D& cam;

    // user variables
    Boid boids[MAX_NUMBER_OF_BOIDS];

    unsigned int last_number_of_boids = 100;
    void Adjust_Number_Of_Boids();
    void Update_Boids_Accelerations_In_Game();
    void Update_Boids_Accelerations_In_Game_Multithread();
    void Update_Boids_Accelerations_Chunk(unsigned int start, unsigned int end);
    void Apply_Cohesion(unsigned int boid_index);
    void Apply_Avoidence(unsigned int boid_index);
    void Apply_Alignment(unsigned int boid_index);
    void Limit_Speed(unsigned int boid_index);
    void Teleport_Boids_Inside_Screen();
    void Apply_Containment_Turn_Field();
};

