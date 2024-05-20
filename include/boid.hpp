#pragma once

#include "Vector2.hpp"
#include "rlgl.h"
#include <cmath>
#include <raylib.h>
#include <raymath.h>

struct Boid
{
    Boid() 
        : 
        position(0.0, 0.0), 
        velocity(0.0, 0.0),
        acceleration(0.0, 0.0),
        draw_point_1(-25, -25),
        draw_point_2(25, -25),
        draw_point_3(0, 25)
    {}
    Boid(raylib::Vector2 position, raylib::Vector2 velocity) 
        : 
        position(position), 
        velocity(velocity),
        acceleration(0.0, 0.0),
        draw_point_1(10, 10),
        draw_point_2(-10, 10),
        draw_point_3(0, -10)
    {}

    raylib::Vector2 position;
    raylib::Vector2 velocity;
    raylib::Vector2 acceleration;

    raylib::Vector2 draw_point_1;
    raylib::Vector2 draw_point_2;
    raylib::Vector2 draw_point_3;

    void Draw()
    {
        rlPushMatrix();
        rlTranslatef(position.x, position.y, 0.0);
        rlRotatef(std::atan2(velocity.y, velocity.x) * 180.0f / M_PIf + 90.0f, 0, 0, 1);
        DrawTriangle(draw_point_3, draw_point_2, draw_point_1, BLUE);
        rlPopMatrix();
    }

    void Update_Position(double delta_time)
    {
        velocity.x += acceleration.x * delta_time;
        velocity.y += acceleration.y * delta_time;

        position.x += velocity.x * delta_time;
        position.y += velocity.y * delta_time;
    }

    double Distace_From(const Boid& other_boid)
    {
        raylib::Vector2 distance = other_boid.position - this->position;
        return distance.Length();
    }
};
