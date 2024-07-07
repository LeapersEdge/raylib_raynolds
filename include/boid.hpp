#pragma once

#include "global_defines.hpp"
#include <raylib.h>
#include "rlgl.h"
#include <raymath.h>
#include <cmath>
#include <iostream>

struct Boid
{
    Boid() 
    {
        position = (Vector2){0.0f, 0.0f};
        velocity = (Vector2){0.0f, 0.0f};
    }
    Boid(Vector2 _position, Vector2 _velocity) 
    {
        position = _position;
        velocity = _velocity;
    }

    Vector2 position;
    Vector2 velocity;
    Vector2 acceleration = (Vector2){0.0f, 0.0f};
    Vector2 acceleration_avoidence = (Vector2){0.0f, 0.0f};
    Vector2 acceleration_cohesion = (Vector2){0.0f, 0.0f};
    Vector2 acceleration_alignment = (Vector2){0.0f, 0.0f};
    double theta = 0.0f;

    Vector2 draw_point_1 = (Vector2){10.0f, 10.0f};
    Vector2 draw_point_2 = (Vector2){-10.0f, 10.0f};
    Vector2 draw_point_3 = (Vector2){0.0f, -10.0f};

    void Draw(const int PIXELS_PER_METER)
    {
        rlPushMatrix();
        rlTranslatef(this->position.x * PIXELS_PER_METER, this->position.y * PIXELS_PER_METER, 0.0);
        rlRotatef(theta * 180.0f / M_PIf + 90.0f, 0, 0, 1);
        DrawTriangle(this->draw_point_3, this->draw_point_2, this->draw_point_1, BLUE);
        rlPopMatrix();
    }

    void Draw_Avoidence_Acceleration(const int PIXELS_PER_METER, const float scale = 1.0f)
    {
        Vector2 line_origin_position;
        line_origin_position.x = position.x * PIXELS_PER_METER;
        line_origin_position.y = position.y * PIXELS_PER_METER;
        
        Vector2 line_destination_position;
        line_destination_position.x = (position.x - acceleration_avoidence.x * scale) * PIXELS_PER_METER;
        line_destination_position.x = (position.y - acceleration_avoidence.y * scale) * PIXELS_PER_METER;

        DrawLineV(line_origin_position, line_destination_position, RED); 
    }
    
    void Draw_Alignment_Acceleration(const int PIXELS_PER_METER, const float scale = 1.0f)
    {
        Vector2 line_origin_position;
        line_origin_position.x = position.x * PIXELS_PER_METER;
        line_origin_position.y = position.y * PIXELS_PER_METER;
        
        Vector2 line_destination_position;
        line_destination_position.x = (position.x - acceleration_alignment.x * scale) * PIXELS_PER_METER;
        line_destination_position.x = (position.y - acceleration_alignment.y * scale) * PIXELS_PER_METER;

        DrawLineV(line_origin_position, line_destination_position, GREEN); 
    }
    
    void Draw_Cohesion_Acceleration(const int PIXELS_PER_METER, const float scale = 1.0f)
    {
        Vector2 line_origin_position;
        line_origin_position.x = position.x * PIXELS_PER_METER;
        line_origin_position.y = position.y * PIXELS_PER_METER;
        
        Vector2 line_destination_position;
        line_destination_position.x = (position.x - acceleration_cohesion.x * scale) * PIXELS_PER_METER;
        line_destination_position.x = (position.y - acceleration_cohesion.y * scale) * PIXELS_PER_METER;

        DrawLineV(line_origin_position, line_destination_position, SKYBLUE); 
    }
    
    void Draw_Total_Acceleration(const int PIXELS_PER_METER, const float scale = 1.0f)
    {
        Vector2 line_origin_position;
        line_origin_position.x = position.x * PIXELS_PER_METER;
        line_origin_position.y = position.y * PIXELS_PER_METER;
        
        Vector2 line_destination_position;
        line_destination_position.x = (position.x - acceleration.x * scale) * PIXELS_PER_METER;
        line_destination_position.x = (position.y - acceleration.y * scale) * PIXELS_PER_METER;

        DrawLineV(line_origin_position, line_destination_position, BLACK); 
    }
    
    void Update_Velocity(double delta_time, float minimal_velocity)
    {
        this->acceleration.x += this->acceleration_cohesion.x + this->acceleration_alignment.x - this->acceleration_avoidence.x; 
        this->acceleration.y += this->acceleration_cohesion.y + this->acceleration_alignment.y - this->acceleration_avoidence.y; 

        this->velocity.x += this->acceleration.x * delta_time;
        this->velocity.y += this->acceleration.y * delta_time;

        if ((velocity.x * velocity.x + velocity.y * velocity.y) < minimal_velocity*minimal_velocity)
        {
            Vector2 normalized_velocity = Vector2Normalize(velocity);
            this->velocity.x = normalized_velocity.x * minimal_velocity;
            this->velocity.y = normalized_velocity.y * minimal_velocity;
        }
    }

    void Limit_Speed(float speed_limit)
    {
        if ((velocity.x * velocity.x + velocity.y + velocity.y) > speed_limit * speed_limit)
        {
            Vector2 normalized_velocity = Vector2Normalize(velocity);
            velocity.x = normalized_velocity.x * speed_limit;
            velocity.y = normalized_velocity.y * speed_limit;
        }
    }

    void Update_Position_Angular(double delta_time, double angular_power)
    {
        double linear_velocity = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y);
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
        Vector2 distance;
        distance.x = other_boid.position.x - this->position.x;
        distance.y = other_boid.position.y - this->position.y;
        return sqrtf(distance.x * distance.x + distance.y * distance.y);
    }

    double Other_Boid_Within_Radius(const Boid& other_boid, const double radius)
    {
        Vector2 distance;
        distance.x = other_boid.position.x - this->position.x;
        distance.y = other_boid.position.y - this->position.y;
        return (distance.x * distance.x + distance.y * distance.y) <= (radius * radius);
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
