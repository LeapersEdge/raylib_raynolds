#pragma once

#include "global_defines.hpp"
#include "boid.hpp"
#include "debug.hpp"
#include "raylib.h"
#include <cmath>
#include <vector>
#include <random>

class Game
{
public:
    Game(unsigned int *screen_width, unsigned int *screen_height);

    void Init();
    void Shutdown();

    void Update(double delta_time);
    void Render();
    void Post_Update();
public:
    // variables for GUI
    int PIXELS_PER_METER = 32;
    
    double cohesion_factor = 0.050;
    double avoidence_factor = 0.5;
    double alignment_factor = 0.50;
    double turn_factor = 1.0;
    
    float cohesion_visual_field_radius = 200.0f / PIXELS_PER_METER;
    float avoidence_visual_field_radius = 35.0f / PIXELS_PER_METER;
    float alignment_visual_field_radius = 200.0f / PIXELS_PER_METER;
    float containment_field_margin = 250.0f / PIXELS_PER_METER;

    float side_angel_view = M_PI;
    float side_angel_view_degrees = 180;

    int number_of_boids = 1;   
    double speed_limit = 2.0;
    float minimal_speed = 0.95f;
    double angular_power = 1.5f;

    // TODO: move to flags
    bool draw_boids_cohesion_visual_field[MAX_NUMBER_OF_BOIDS];
    bool draw_boids_alignment_visual_field[MAX_NUMBER_OF_BOIDS];
    bool draw_boids_avoidence_visual_field[MAX_NUMBER_OF_BOIDS];
    bool draw_boids_cohesion_acceleration_vec[MAX_NUMBER_OF_BOIDS];
    bool draw_boids_alignment_acceleration_vec[MAX_NUMBER_OF_BOIDS];
    bool draw_boids_avoidence_acceleration_vec[MAX_NUMBER_OF_BOIDS];
    bool draw_boids_total_acceleration_vec[MAX_NUMBER_OF_BOIDS];
    float draw_acceleration_scale = 1.0f;

    int simulation_speed = 1;

    bool multithread = false;
    bool behave_angular_velocity = false;

    void Update_All_Boids_Positions(unsigned int boid_index, Vector2 position, double theta);
private:
    std::random_device rd;
    std::mt19937 rng;
    std::uniform_real_distribution<double> real_dist_zero_one;

    // outside variables
    unsigned int *screen_width;
    unsigned int *screen_height;

    // user variables
    Boid boids[MAX_NUMBER_OF_BOIDS];

    Shader boid_draw_instanced_shader;
    Matrix* boid_instanced_transforms;
    Material boid_instanced_material;

    unsigned int last_number_of_boids = 1;
    void Adjust_Number_Of_Boids();
    void Update_Boids_Accelerations_In_Game();
    void Update_Boids_Accelerations_In_Game_Multithread();
    void Update_Boids_Accelerations_Chunk(unsigned int start, unsigned int end);
    void Apply_Cohesion(unsigned int boid_index);
    void Apply_Avoidence(unsigned int boid_index);
    void Apply_Alignment(unsigned int boid_index);
    void Teleport_Boids_Inside_Screen();
    void Apply_Containment_Turn_Field();
};

