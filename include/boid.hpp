#pragma once

#include "Vector2.hpp"
#include "global_defines.hpp"
#include "rlgl.h"
#include <cmath>
#include <iostream>
#include <raylib.h>
#include <raymath.h>

struct Boid
{
    Boid() 
        : 
        position(0.0, 0.0), 
        velocity(0.0, 0.0),
        acceleration(0.0, 0.0),
        acceleration_avoidence(0.0, 0.0),
        acceleration_cohesion(0.0, 0.0),
        acceleration_alignment(0.0, 0.0),
        draw_point_1(-25, -25),
        draw_point_2(25, -25),
        draw_point_3(0, 25),
        theta(0.0)
    {}
    Boid(raylib::Vector2 position, raylib::Vector2 velocity) 
        : 
        position(position), 
        velocity(velocity),
        acceleration(0.0, 0.0),
        acceleration_avoidence(0.0, 0.0),
        acceleration_cohesion(0.0, 0.0),
        acceleration_alignment(0.0, 0.0),
        draw_point_1(10, 10),
        draw_point_2(-10, 10),
        draw_point_3(0, -10),
        theta(0.0)
    {}
    Boid(raylib::Vector2 position, float minimal_velocity)
        : 
        position(position), 
        velocity(0.0, 0.0),
        acceleration(0.0, 0.0),
        acceleration_avoidence(0.0, 0.0),
        acceleration_cohesion(0.0, 0.0),
        acceleration_alignment(0.0, 0.0),
        draw_point_1(10, 10),
        draw_point_2(-10, 10),
        draw_point_3(0, -10),
        theta(0.0)
    {}
    Boid(raylib::Vector2 position, raylib::Vector2 velocity, float minimal_velocity)
        : 
        position(position), 
        velocity(velocity),
        acceleration(0.0, 0.0),
        acceleration_avoidence(0.0, 0.0),
        acceleration_cohesion(0.0, 0.0),
        acceleration_alignment(0.0, 0.0),
        draw_point_1(10, 10),
        draw_point_2(-10, 10),
        draw_point_3(0, -10),
        theta(0.0)
    {}

    raylib::Vector2 position;
    raylib::Vector2 velocity;
    raylib::Vector2 acceleration;
    raylib::Vector2 acceleration_avoidence;
    raylib::Vector2 acceleration_cohesion;
    raylib::Vector2 acceleration_alignment;
    double theta;

    raylib::Vector2 draw_point_1;
    raylib::Vector2 draw_point_2;
    raylib::Vector2 draw_point_3;

    void Draw(const int* PIXELS_PER_METER)
    {
        rlPushMatrix();
        rlTranslatef(this->position.x * *PIXELS_PER_METER, this->position.y * *PIXELS_PER_METER, 0.0);
        rlRotatef(theta * 180.0f / M_PIf + 90.0f, 0, 0, 1);
        DrawTriangle(this->draw_point_3, this->draw_point_2, this->draw_point_1, BLUE);
        rlPopMatrix();
    }

    void Draw_Avoidence_Acceleration(const int* PIXELS_PER_METER, const float scale = 1.0f)
    {
        DrawLineV(this->position * *PIXELS_PER_METER, (this->position - this->acceleration_avoidence * scale) * *PIXELS_PER_METER, RED); 
    }
    
    void Draw_Alignment_Acceleration(const int* PIXELS_PER_METER, const float scale = 1.0f)
    {
        DrawLineV(this->position * *PIXELS_PER_METER, (this->position + this->acceleration_alignment * scale) * *PIXELS_PER_METER, GREEN); 
    }
    
    void Draw_Cohesion_Acceleration(const int* PIXELS_PER_METER, const float scale = 1.0f)
    {
        DrawLineV(this->position * *PIXELS_PER_METER, (this->position + this->acceleration_cohesion * scale) * *PIXELS_PER_METER, SKYBLUE); 
    }
    
    void Draw_Total_Acceleration(const int* PIXELS_PER_METER, const float scale = 1.0f)
    {
        DrawLineV(this->position * *PIXELS_PER_METER, (this->position + this->acceleration * scale) * *PIXELS_PER_METER, BLACK); 
    }
    
    void Update_Velocity(double delta_time, float minimal_velocity)
    {
        this->acceleration += this->acceleration_cohesion + this->acceleration_alignment - this->acceleration_avoidence; 
        raylib::Vector2 velocity_increment = this->acceleration * delta_time;
        this->velocity += velocity_increment;

        if (this->velocity.LengthSqr() < minimal_velocity*minimal_velocity)
            this->velocity = this->velocity.Normalize() * minimal_velocity;
    }

    void Update_Position_Angular(double delta_time, double angular_power)
    {
        double linear_velocity = this->velocity.Length();
        double angular_velocity = (fmod(std::atan2(velocity.y, velocity.x) - theta + M_PI, 2 * M_PI) - M_PI) * angular_power;
        this->theta += angular_velocity * delta_time;
        this->position.x += linear_velocity * std::cos(this->theta) * delta_time;
        this->position.y += linear_velocity * std::sin(this->theta) * delta_time;
    }

    void Update_Position(double delta_time)
    {
        theta = std::atan2(this->velocity.y, this->velocity.x);
        this->position.x += this->velocity.x * delta_time;
        this->position.y += this->velocity.y * delta_time;
    }

    double Distace_From(const Boid& other_boid)
    {
        raylib::Vector2 distance = other_boid.position - this->position;
        return distance.Length();
    }

    double Other_Boid_Within_Radius(const Boid& other_boid, const double radius)
    {
        raylib::Vector2 distance = other_boid.position - this->position;
        return distance.LengthSqr() <= (radius * radius);
    }
    
    float Velocity_Angle_Rad()
    {
        return std::atan2(this->velocity.y, this->velocity.x);
    }

    float Velocity_Angle_Degrees()
    {
        return Velocity_Angle_Rad() * 180 / M_PI;
    }
};
