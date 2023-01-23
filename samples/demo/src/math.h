#pragma once

struct Vec2 {
    float x;
    float y;

    Vec2 operator+(const Vec2& other) const {
        return { this->x + other.x,
                 this->y + other.y};
    }
    Vec2 operator+(const float other) const {
        return {this->x + other,
                this->y + other};
    }
    Vec2 operator-(const Vec2& other) const {
        return { this->x - other.x,
                 this->y - other.y};
    }
    Vec2 operator-(const float other) const {
        return {this->x - other,
                this->y - other};
    }
    Vec2 operator*(const Vec2& other) const {
        return { this->x * other.x,
                 this->y * other.y};
    }
    Vec2 operator*(const float other) const {
        return {this->x * other,
                this->y * other};
    }
    Vec2 operator/(const Vec2& other) const {
        return { this->x / other.x,
                 this->y / other.y};
    }
    Vec2 operator/(const float other) const {
        return {this->x / other,
                this->y / other};
    }
};

struct Vec3 {
    float x;
    float y;
    float z;

    Vec3 operator+(const Vec3& other) const {
        return { this->x + other.x,
                 this->y + other.y,
                 this->z + other.z};
    }
    Vec3 operator+(const float other) const {
        return {this->x + other,
                this->y + other,
                this->z + other};
    }
    Vec3 operator-(const Vec3& other) const {
        return { this->x - other.x,
                 this->y - other.y,
                 this->z - other.z};
    }
    Vec3 operator-(const float other) const {
        return {this->x - other,
                this->y - other,
                this->z - other};
    }
    Vec3 operator*(const Vec3& other) const {
        return { this->x * other.x,
                 this->y * other.y,
                 this->z * other.z};
    }
    Vec3 operator*(const float other) const {
        return {this->x * other,
                this->y * other,
                this->z * other};
    }
    Vec3 operator/(const Vec3& other) const {
        return { this->x / other.x,
                 this->y / other.y,
                 this->z / other.z};
    }
    Vec3 operator/(const float other) const {
        return {this->x / other,
                this->y / other,
                this->z / other};
    }
};