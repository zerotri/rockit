#include <cmath>

#pragma once

namespace Rockit {
    struct Vec3 {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;

        Vec3() = default;

        [[nodiscard]] float Length() const { return sqrt(x * x + y * y + z * z); }

        [[nodiscard]] Vec3 Normal() const {
            auto oneDivLength = 1.0f / Length();
            return Vec3{x * oneDivLength, y * oneDivLength, z * oneDivLength};
        }

        Vec3 operator+(const Vec3 &other) const {
            return {this->x + other.x,
                    this->y + other.y,
                    this->z + other.z};
        }

        Vec3 operator+(const float other) const {
            return {this->x + other,
                    this->y + other,
                    this->z + other};
        }

        Vec3 operator-(const Vec3 &other) const {
            return {this->x - other.x,
                    this->y - other.y,
                    this->z - other.z};
        }

        Vec3 operator-(const float other) const {
            return {this->x - other,
                    this->y - other,
                    this->z - other};
        }

        Vec3 operator*(const Vec3 &other) const {
            return {this->x * other.x,
                    this->y * other.y,
                    this->z * other.z};
        }

        Vec3 operator*(const float other) const {
            return {this->x * other,
                    this->y * other,
                    this->z * other};
        }

        Vec3 operator/(const Vec3 &other) const {
            return {this->x / other.x,
                    this->y / other.y,
                    this->z / other.z};
        }

        Vec3 operator/(const float other) const {
            return {this->x / other,
                    this->y / other,
                    this->z / other};
        }
    };
}