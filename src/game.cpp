#include "game.hpp"
#include <cstdio>
#include <raylib.h>
#include <cmath>

Game::Game(raylib::Camera2D& cam, unsigned int *screen_width, unsigned int *screen_height)
    :
    rd(),
    rng(rd()),
    int_dist_boid_position_x(100, 1180),
    int_dist_boid_position_y(100, 620),
    screen_height(screen_height),
    screen_width(screen_width),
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
        boids[i].Update_Position(delta_time);
    Teleport_Boids_Inside_Screen();
}

void Game::Render()
{
    //DrawTexture(LoadTextureFromImage(LoadImage(ASSETS "test.png")), 0, 0, WHITE);
    for (unsigned int i = 0; i < boids.size(); i++)
        boids[i].Draw();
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
        Limit_Speed(i);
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

        if (boids[i].Distace_From(boids[boid_index]) <= cohesion_visual_field_radius)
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

        if (boids[i].Distace_From(boids[boid_index]) <= avoidence_visual_field_radius)
            avoidence_strength = boids[boid_index].position - boids[i].position;
        // at some point check behavious of quadratic position delta (curious about velocity development)
        // is ok, they just very stronk and very weak sometimes
        // {
        //     avoidence_strength = boids[boid_index].position - boids[i].position;
        //     avoidence_strength.x *= avoidence_strength.x;
        //     avoidence_strength.y *= avoidence_strength.y;
        // }
    }

    boids[boid_index].acceleration += avoidence_strength * avoidence_factor;
}

void Game::Apply_Alignment(unsigned int boid_index)
{
    raylib::Vector2 center(0.0, 0.0);
    unsigned int number_of_neightbours = 0;

    for (unsigned int i = 0; i < boids.size(); i++)
    {
        if (i == boid_index)
            continue;

        if (boids[i].Distace_From(boids[boid_index]) <= alignment_visual_field_radius)
        {
            center += boids[i].position;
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
                        { (float)int_dist_boid_position_x(rng), (float)int_dist_boid_position_y(rng) }, 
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
            boids[i].position.x += *screen_width;
        if (boids[i].position.x > *screen_width)
            boids[i].position.x -= *screen_width;
        if (boids[i].position.y < 0)
            boids[i].position.y += *screen_height;
        if (boids[i].position.y > *screen_height)
            boids[i].position.y -= *screen_height;
    }
}
