#include "game.hpp"
#include "global_defines.hpp"
#include <algorithm>
#include <cstdio>
#include <raylib.h>
#include <cmath>
#include <raymath.h>
#include <thread>

Game::Game(unsigned int *screen_width, unsigned int *screen_height)
    :
    rd(),
    rng(rd()),
    real_dist_zero_one(0.0, 1.0),
    screen_height(screen_height),
    screen_width(screen_width)
{
}

void Game::Init()
{
    Adjust_Number_Of_Boids();

    for (unsigned int i = 0; i < MAX_NUMBER_OF_BOIDS; i++)
    {
        // TODO: move to flags
        draw_boids_cohesion_visual_field[i] = false;
        draw_boids_alignment_visual_field[i] = false;
        draw_boids_avoidence_visual_field[i] = false;
        draw_boids_cohesion_acceleration_vec[i] = false;
        draw_boids_alignment_acceleration_vec[i] = false;
        draw_boids_avoidence_acceleration_vec[i] = false;
        draw_boids_total_acceleration_vec[i] = false;
        
        boids[i].position = (Vector2){0.0f,0.0f};
        boids[i].theta = 0.0;
    }

    boid_instanced_transforms = (Matrix *)RL_CALLOC(MAX_NUMBER_OF_BOIDS, sizeof(Matrix));   // Pre-multiplied transformations passed to rlgl
    
    boid_draw_instanced_shader = LoadShader(SHADERS "boid_vertex.glsl", SHADERS "boid_fragment.glsl");
    boid_draw_instanced_shader.locs[SHADER_LOC_MATRIX_MODEL] = GetShaderLocationAttrib(boid_draw_instanced_shader, "instance_transform");

    boid_instanced_material = LoadMaterialDefault();
    boid_instanced_material.shader = boid_draw_instanced_shader;
    boid_instanced_material.maps[MATERIAL_MAP_DIFFUSE].color = RED;
}

void Game::Shutdown()
{
    UnloadShader(boid_draw_instanced_shader);
    RL_FREE(boid_instanced_transforms);    // Free transforms
}

void Game::Update(double delta_time)
{
    for (int i = 0; i < simulation_speed; i++)
    {
        if (multithread)
            Update_Boids_Accelerations_In_Game_Multithread();
        else
            Update_Boids_Accelerations_In_Game();

        Apply_Containment_Turn_Field();
        for (unsigned int i = 0; i < last_number_of_boids; i++)
        {
            boids[i].Update_Velocity(delta_time, minimal_speed);
            boids[i].Limit_Speed(speed_limit);

            if (behave_angular_velocity)    boids[i].Update_Position_Angular(delta_time, angular_power);
            else                            boids[i].Update_Position(delta_time);
        }
        Teleport_Boids_Inside_Screen();
    }
}

void Game::Render()
{
    //DrawTexture(LoadTextureFromImage(LoadImage(ASSETS "test.png")), 0, 0, WHITE);
    for (unsigned int i = 0; i < last_number_of_boids; i++)
        boids[i].Draw(PIXELS_PER_METER);
    
    
    for (unsigned int i = 0; i < last_number_of_boids; i++)
    {
        Vector2 pos;
        pos.x = boids[i].position.x * PIXELS_PER_METER;
        pos.y = boids[i].position.y * PIXELS_PER_METER;

        float angle1 = side_angel_view_degrees + boids[i].Velocity_Angle_Degrees();
        float angle2 = -side_angel_view_degrees + boids[i].Velocity_Angle_Degrees();

        // TESTME : check if FPS noticably increases when multiplying boolean with radius instead of just doing if braching (branch prediction misses) 
        if (draw_boids_alignment_visual_field[i])
            DrawCircleSectorLines(pos, alignment_visual_field_radius * PIXELS_PER_METER, angle1, angle2, 0, GREEN); 
        if (draw_boids_cohesion_visual_field[i])
            DrawCircleSectorLines(pos, cohesion_visual_field_radius * PIXELS_PER_METER, angle1, angle2, 0, BLUE); 
        if (draw_boids_avoidence_visual_field[i])
            DrawCircleSectorLines(pos, avoidence_visual_field_radius * PIXELS_PER_METER, angle1, angle2, 0, RED); 
        

        // TESTME : check if FPS noticably increases when multiplying boolean with start and end pos instead of just doing if braching (branch prediction misses) 
        if (draw_boids_avoidence_acceleration_vec[i])
            boids[i].Draw_Avoidence_Acceleration(PIXELS_PER_METER, draw_acceleration_scale);
        if (draw_boids_cohesion_acceleration_vec[i])
            boids[i].Draw_Cohesion_Acceleration(PIXELS_PER_METER, draw_acceleration_scale);
        if (draw_boids_alignment_acceleration_vec[i])
            boids[i].Draw_Alignment_Acceleration(PIXELS_PER_METER, draw_acceleration_scale);
        if (draw_boids_total_acceleration_vec[i])
            boids[i].Draw_Total_Acceleration(PIXELS_PER_METER, draw_acceleration_scale);

    }
}

void Game::Post_Update() 
{
    Adjust_Number_Of_Boids();    
}

void Game::Update_Boids_Accelerations_In_Game()
{
    for (unsigned int i = 0; i < last_number_of_boids; ++i)
    {
        boids[i].acceleration = (Vector2){0.0f,0.0f};
        boids[i].acceleration_avoidence = (Vector2){0.0f,0.0f};
        boids[i].acceleration_alignment = (Vector2){0.0f,0.0f};
        boids[i].acceleration_cohesion = (Vector2){0.0f,0.0f};
        
        //boids[i].acceleration /= 1.2;
        //boids[i].acceleration_avoidence /= 1.2;
        //boids[i].acceleration_alignment /= 1.2;
        //boids[i].acceleration_cohesion /= 1.2;
        Apply_Cohesion(i);
        Apply_Avoidence(i);
        Apply_Alignment(i);
    }
}

void Game::Update_Boids_Accelerations_In_Game_Multithread()
{
    const unsigned int num_threads = std::thread::hardware_concurrency();
    const unsigned int num_boids = last_number_of_boids;
    const unsigned int chunk_size = num_boids / num_threads;

    std::vector<std::thread> threads;
    
    for (unsigned int i = 0; i < num_threads; ++i)
    {
        unsigned int start = i * chunk_size;
        unsigned int end = (i == num_threads - 1) ? num_boids : (i + 1) * chunk_size;

        threads.emplace_back(&Game::Update_Boids_Accelerations_Chunk, this, start, end);
    }

    for (std::thread &t : threads)
        t.join();
}

void Game::Update_Boids_Accelerations_Chunk(unsigned int start, unsigned int end)
{
    for (unsigned int i = start; i < end; ++i)
    {
        boids[i].acceleration = (Vector2){0.0f,0.0f};
        boids[i].acceleration_avoidence = (Vector2){0.0f,0.0f};
        boids[i].acceleration_alignment = (Vector2){0.0f,0.0f};
        boids[i].acceleration_cohesion = (Vector2){0.0f,0.0f};
        
        //boids[i].acceleration /= 1.2;
        //boids[i].acceleration_avoidence /= 1.2;
        //boids[i].acceleration_alignment /= 1.2;
        //boids[i].acceleration_cohesion /= 1.2;
        Apply_Cohesion(i);
        Apply_Avoidence(i);
        Apply_Alignment(i);
    }
}

void Game::Apply_Cohesion(unsigned int boid_index)
{
    Vector2 center = (Vector2){0.0f,0.0f};
    unsigned int number_of_neightbours = 0;

    for (unsigned int i = 0; i < last_number_of_boids; i++)
    {
        if (i == boid_index)
            continue;

        Vector2 delta;
        delta.x = boids[i].position.x - boids[boid_index].position.x;
        delta.y = boids[i].position.y - boids[boid_index].position.y;

        // is within radius? 
        // is within not cropped out part of the circle relative to current direction?
        if ((delta.x * delta.x + delta.y * delta.y) <= (cohesion_visual_field_radius * cohesion_visual_field_radius) && 
            std::abs(Vector2Angle(boids[boid_index].velocity, delta)) <= side_angel_view)
        {
            center.x += delta.x;
            center.y += delta.y;
            number_of_neightbours++;
        }
    }

    if (number_of_neightbours > 0)
    {
        center.x /= number_of_neightbours;
        center.y /= number_of_neightbours;
        boids[boid_index].acceleration_cohesion.x += center.x * cohesion_factor;
        boids[boid_index].acceleration_cohesion.y += center.y * cohesion_factor;
    }
}

void Game::Apply_Avoidence(unsigned int boid_index)
{
    // sum of all avoidence forces that each boid in swarm applies to boid in boid_index
    Vector2 avoidence_strength = (Vector2){0.0f,0.0f};

    for (unsigned int i = 0; i < last_number_of_boids; i++)
    {
        if (i == boid_index)
            continue;

        // order is not inverse of this, vector direction is handeled by Boid::Update_Velocity
        Vector2 delta;
        delta.x = boids[i].position.x - boids[boid_index].position.x;
        delta.y = boids[i].position.y - boids[boid_index].position.y;


        // is within radius? 
        // is within not cropped out part of the circle relative to current direction?
        if ((delta.x * delta.x + delta.y * delta.y) <= (avoidence_visual_field_radius * avoidence_visual_field_radius) &&                                 
            std::abs(Vector2Angle(boids[boid_index].velocity, delta)) <= side_angel_view)  
        {
            avoidence_strength.x += delta.x / (delta.x * delta.x + delta.y * delta.y);
            avoidence_strength.y += delta.y / (delta.x * delta.x + delta.y * delta.y);
        }
    }

    boids[boid_index].acceleration_avoidence.x += avoidence_strength.x * avoidence_factor;
    boids[boid_index].acceleration_avoidence.y += avoidence_strength.y * avoidence_factor;
}

void Game::Apply_Alignment(unsigned int boid_index)
{
    Vector2 center = (Vector2){0.0f,0.0f};
    unsigned int number_of_neightbours = 0;

    for (unsigned int i = 0; i < last_number_of_boids; i++)
    {
        if (i == boid_index)
            continue;

        Vector2 delta;
        delta.x = boids[i].position.x - boids[boid_index].position.x;
        delta.y = boids[i].position.y - boids[boid_index].position.y;


        // is within radius? 
        // is within not cropped out part of the circle relative to current direction?
        if ((delta.x * delta.x + delta.y * delta.y) <= (alignment_visual_field_radius * alignment_visual_field_radius) && 
            std::abs(Vector2Angle(boids[boid_index].velocity, delta)) <= side_angel_view)
        {
            center.x += boids[i].velocity.x - boids[boid_index].velocity.x;
            center.y += boids[i].velocity.y - boids[boid_index].velocity.y;
            number_of_neightbours++;
        }
    }

    if (number_of_neightbours > 0)
    {
        center.x /= number_of_neightbours;
        center.y /= number_of_neightbours;
        boids[boid_index].acceleration_alignment.x += center.x * alignment_factor;
        boids[boid_index].acceleration_alignment.y += center.y * alignment_factor;
    }
}

void Game::Adjust_Number_Of_Boids()
{
    if (number_of_boids == last_number_of_boids)
        return;

    int delta = number_of_boids - last_number_of_boids;

    if (delta > 0)
    {
        for (unsigned int i = 0; i < delta; i++)
        {
            boids[i + last_number_of_boids].position.x = (float)real_dist_zero_one(rng) * *screen_width / PIXELS_PER_METER;
            boids[i + last_number_of_boids].position.y = (float)real_dist_zero_one(rng) * *screen_height / PIXELS_PER_METER;
            boids[i + last_number_of_boids].velocity.x = 0.0;
            boids[i + last_number_of_boids].velocity.y = 0.0;
        }
    }

    last_number_of_boids = number_of_boids;
}

void Game::Teleport_Boids_Inside_Screen()
{
    for (unsigned int i = 0; i < last_number_of_boids; i++)
    {
        if (boids[i].position.x < 0)
            boids[i].position.x += *screen_width / PIXELS_PER_METER;
        if (boids[i].position.x > *screen_width / PIXELS_PER_METER)
            boids[i].position.x -= *screen_width / PIXELS_PER_METER;
        if (boids[i].position.y < 0)
            boids[i].position.y += *screen_height / PIXELS_PER_METER;
        if (boids[i].position.y > *screen_height / PIXELS_PER_METER)
            boids[i].position.y -= *screen_height / PIXELS_PER_METER;
    }
}

void Game::Apply_Containment_Turn_Field()
{
    for (unsigned int i = 0; i < last_number_of_boids; i++)
    {
        if (boids[i].position.x < containment_field_margin)
            boids[i].acceleration.x += turn_factor;
        if (boids[i].position.x > *screen_width / PIXELS_PER_METER - containment_field_margin)
            boids[i].acceleration.x -= turn_factor;
        if (boids[i].position.y < containment_field_margin)
            boids[i].acceleration.y += turn_factor;
        if (boids[i].position.y > *screen_height / PIXELS_PER_METER - containment_field_margin)
            boids[i].acceleration.y -= turn_factor;
    }
}

void Game::Update_All_Boids_Positions(unsigned int boid_index, Vector2 position, double theta)
{
    boids[boid_index].position = position;
    boids[boid_index].theta = theta;
}
