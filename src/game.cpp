#include "game.hpp"
#include <raylib.h>
#include <cmath>

Game::Game(raylib::Camera2D& cam, unsigned int *screen_width, unsigned int *screen_height)
    :
    screen_height(screen_height),
    screen_width(screen_width),
    cam(cam)
{
    boids.push_back({{200,200}, {-20.0, 20.0}});
}

void Game::Init()
{

}

void Game::Update(double delta_time)
{
    boids[0].Update(delta_time);
}

void Game::Render()
{
    //DrawTexture(LoadTextureFromImage(LoadImage(ASSETS "test.png")), 0, 0, WHITE);
    boids[0].Draw();
}

void Game::Post_Update() 
{
    
}

