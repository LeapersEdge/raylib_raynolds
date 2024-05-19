#pragma once

#include <cmath>

class Vector2D
{
    public:
        Vector2D(double x, double y) : x(x), y(y) {}
        Vector2D() : x(0), y(0) {}

    public:
        double x;
        double y;

    public:
        // Addition operator
        Vector2D operator+(const Vector2D& other) const
        {
            return Vector2D(x + other.x, y + other.y);
        }

        // Subtraction operator
        Vector2D operator-(const Vector2D& other) const
        {
            return Vector2D(x - other.x, y - other.y);
        }

        // Multiplication operator
        Vector2D operator*(const double& scalar) const
        {
            return Vector2D(x * scalar, y * scalar);
        }

        // Division operator
        Vector2D operator/(const double& scalar) const
        {
            return Vector2D(x / scalar, y / scalar);
        }

        // Compound addition operator
        Vector2D& operator+=(const Vector2D& other)
        {
            x += other.x;
            y += other.y;
            return *this;
        }

        // Compound subtraction operator
        Vector2D& operator-=(const Vector2D& other)
        {
            x -= other.x;
            y -= other.y;
            return *this;
        }

        // Compound multiplication operator
        Vector2D& operator*=(const double& scalar)
        {
            x *= scalar;
            y *= scalar;
            return *this;
        }

        // Compound division operator
        Vector2D& operator/=(const double& scalar)
        {
            x /= scalar;
            y /= scalar;
            return *this;
        }

        // Magnitude function
        double magnitude() const
        {
            return std::sqrt(x * x + y * y);
        }
        
        // Magnitude function
        double magnitude_square() const
        {
            return std::pow(std::sqrt(x * x + y * y), 2);
        }
        
        // Normalize function
        Vector2D normalize() const
        {
            double mag = magnitude();
            return Vector2D(x / mag, y / mag);
        }

        // Normalize this vector
        void normalize_this()
        {
            double mag = magnitude();
            x /= mag;
            y /= mag;
        }

        double dot(const Vector2D& other) const 
        {
            return x * other.x + y * other.y;
        }

        double angle(const Vector2D& other) const 
        {
            double dot_prod = dot(other);
            double mag_prod = magnitude() * other.magnitude();
            return std::acos(dot_prod / mag_prod);
        }

        double angle_relative_to(const double other_angle) const 
        {
            double this_angle = std::atan2(y, x);
            double diff = other_angle - this_angle;
            while (diff < -M_PI) diff += 2 * M_PI;
            while (diff > M_PI) diff -= 2 * M_PI;
            return diff;
        }

        Vector2D inverted() const
        {
            return {this->x * -1, this->y * -1};
        }

        double this_angel() const
        {
            return std::atan2(y, x);
        }
};

class Vector3D
{
    public:
        Vector3D(double x, double y, double z) : x(x), y(y), z(z) {}
        Vector3D() : x(0), y(0), z(0) {}

    public:
        double x;
        double y;
        double z;

    public:
        // Addition operator
        Vector3D operator+(const Vector3D& other) const
        {
            return Vector3D(x + other.x, y + other.y, z + other.z);
        }

        // Subtraction operator
        Vector3D operator-(const Vector3D& other) const
        {
            return Vector3D(x - other.x, y - other.y, z - other.z);
        }

        // Multiplication operator
        Vector3D operator*(const double& scalar) const
        {
            return Vector3D(x * scalar, y * scalar, z * scalar);
        }

        // Division operator
        Vector3D operator/(const double& scalar) const
        {
            return Vector3D(x / scalar, y / scalar, z / scalar);
        }

        // Compound addition operator
        Vector3D& operator+=(const Vector3D& other)
        {
            x += other.x;
            y += other.y;
            z += other.z;
            return *this;
        }

        // Compound subtraction operator
        Vector3D& operator-=(const Vector3D& other)
        {
            x -= other.x;
            y -= other.y;
            z -= other.z;
            return *this;
        }

        // Compound multiplication operator
        Vector3D& operator*=(const double& scalar)
        {
            x *= scalar;
            y *= scalar;
            z *= scalar;
            return *this;
        }

        // Compound division operator
        Vector3D& operator/=(const double& scalar)
        {
            x /= scalar;
            y /= scalar;
            z /= scalar;
            return *this;
        }

        // Magnitude function
        double magnitude() const
        {
            return std::sqrt(x * x + y * y + z * z);
        }

        // Normalize function
        Vector3D normalize() const
        {
            double mag = magnitude();
            return Vector3D(x / mag, y / mag, z / mag);
        }

        // Normalize this vector
        void normalize_this()
        {
            double mag = magnitude();
            x /= mag;
            y /= mag;
            z /= mag;
        }
};
    
