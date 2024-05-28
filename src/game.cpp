#include "game.hpp"
#include "global_defines.hpp"
#include <cstdio>
#include <raylib.h>
#include <cmath>

Game::Game(raylib::Camera2D& cam, unsigned int *screen_width, unsigned int *screen_height, int* PIXELS_PER_METER)
    :
    rd(),
    rng(rd()),
    real_dist_zero_one(0.0, 1.0),
    screen_height(screen_height),
    screen_width(screen_width),
    PIXELS_PER_METER(PIXELS_PER_METER),
    cam(cam)
{
}

void Game::Init()
{
    Adjust_Number_Of_Boids();
}

void Game::Update(double delta_time)
{
    Update_Boids_Accelerations_In_Game();
    for (unsigned int i = 0; i < boids.size(); i++)
    {
        boids[i].Update_Velocity(delta_time);
        Limit_Speed(i);
        boids[i].Update_Position(delta_time);
    }
    Teleport_Boids_Inside_Screen();
}

void Game::Render()
{
    //DrawTexture(LoadTextureFromImage(LoadImage(ASSETS "test.png")), 0, 0, WHITE);
    for (unsigned int i = 0; i < boids.size(); i++)
        boids[i].Draw(PIXELS_PER_METER);
    if (boids.size() != 0)
    {
        DrawCircleLinesV(boids[0].position * *PIXELS_PER_METER, cohesion_visual_field_radius * *PIXELS_PER_METER, BLUE);
        DrawCircleLinesV(boids[0].position * *PIXELS_PER_METER, alignment_visual_field_radius * *PIXELS_PER_METER, GREEN);
        DrawCircleLinesV(boids[0].position * *PIXELS_PER_METER, avoidence_visual_field_radius * *PIXELS_PER_METER, RED);
    }
}

void Game::Post_Update() 
{
    Adjust_Number_Of_Boids();    
}

void Game::Update_Boids_Accelerations_In_Game()
{
    for (unsigned int i = 0; i < boids.size(); i++)
    {
        boids[i].acceleration = 0.0;
        Apply_Cohesion(i);
        Apply_Avoidence(i);
        Apply_Alignment(i);
    }
}

void Game::Apply_Cohesion(unsigned int boid_index)
{
    raylib::Vector2 center(0.0, 0.0);
    unsigned int number_of_neightbours = 0;

    for (unsigned int i = 0; i < boids.size(); i++)
    {
        if (i == boid_index)
            continue;

        raylib::Vector2 delta = boids[i].position - boids[boid_index].position;
        if (boids[boid_index].Distace_From(boids[i]) <= cohesion_visual_field_radius && std::abs(boids[boid_index].velocity.Angle(delta)) <= side_angel_view)
        {
            center += boids[i].position;
            number_of_neightbours++;
        }
    }

    if (number_of_neightbours > 0)
    {
        center /= number_of_neightbours;
        boids[boid_index].acceleration += (center - boids[boid_index].position) * cohesion_factor;
    }
}

void Game::Apply_Avoidence(unsigned int boid_index)
{
    raylib::Vector2 avoidence_strength(0.0, 0.0);

    for (unsigned int i = 0; i < boids.size(); i++)
    {
        if (i == boid_index)
            continue;

        raylib::Vector2 delta = boids[i].position - boids[boid_index].position;
        if (boids[boid_index].Distace_From(boids[i]) <= avoidence_visual_field_radius && std::abs(boids[boid_index].velocity.Angle(delta)) <= side_angel_view)
        {
            avoidence_strength += delta / delta.LengthSqr();
        }
    }

    boids[boid_index].acceleration -= avoidence_strength * avoidence_factor;
}

void Game::Apply_Alignment(unsigned int boid_index)
{
    raylib::Vector2 center(0.0, 0.0);
    unsigned int number_of_neightbours = 0;

    for (unsigned int i = 0; i < boids.size(); i++)
    {
        if (i == boid_index)
            continue;

        raylib::Vector2 delta = boids[i].position - boids[boid_index].position;
        if (boids[boid_index].Distace_From(boids[i]) <= alignment_visual_field_radius && std::abs(boids[boid_index].velocity.Angle(delta)) <= side_angel_view)
        {
            center += boids[i].position; // TODO FIX: wtf, this should be velocity ?
            number_of_neightbours++;
        }
    }

    if (number_of_neightbours > 0)
    {
        center /= number_of_neightbours;
        boids[boid_index].acceleration += (center - boids[boid_index].velocity) * alignment_factor;
    }
}

void Game::Limit_Speed(unsigned int boid_index)
{
    if (boids[boid_index].velocity.Length() > speed_limit)
        boids[boid_index].velocity = boids[boid_index].velocity.Normalize() * speed_limit;
}

void Game::Adjust_Number_Of_Boids()
{
    if (number_of_boids == last_number_of_boids)
        return;

    int delta = number_of_boids - last_number_of_boids;
    
    if (delta > 0)
        for (unsigned int i = 0; i < delta; i++)
            boids.push_back({
                    { (float)real_dist_zero_one(rng) * *screen_width / *PIXELS_PER_METER, (float)real_dist_zero_one(rng) * *screen_height / *PIXELS_PER_METER }, 
                        { 0.0, 0.0 }
                        });
    if (delta < 0)
        for (unsigned int i = 0; i < -delta; i++)
            boids.erase(boids.end());

    last_number_of_boids = number_of_boids;
}

void Game::Teleport_Boids_Inside_Screen()
{
    for (unsigned int i = 0; i < boids.size(); i++)
    {
        if (boids[i].position.x < 0)
            boids[i].position.x += *screen_width / *PIXELS_PER_METER;
        if (boids[i].position.x > *screen_width / *PIXELS_PER_METER)
            boids[i].position.x -= *screen_width / *PIXELS_PER_METER;
        if (boids[i].position.y < 0)
            boids[i].position.y += *screen_height / *PIXELS_PER_METER;
        if (boids[i].position.y > *screen_height / *PIXELS_PER_METER)
            boids[i].position.y -= *screen_height / *PIXELS_PER_METER;
    }
}
