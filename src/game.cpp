#include "game.hpp"
#include <raylib.h>
#include <cmath>

Game::Game(raylib::Camera2D& cam, unsigned int *screen_width, unsigned int *screen_height)
    :
    screen_height(screen_height),
    screen_width(screen_width),
    cam(cam),
    gui(true)
{
}

void Game::Init()
{

}

void Game::Update()
{

}

void Game::Render()
{
    //DrawTexture(LoadTextureFromImage(LoadImage(ASSETS "test.png")), 0, 0, WHITE);
}

void Game::Post_Update() 
{
    gui.Render();    
}

