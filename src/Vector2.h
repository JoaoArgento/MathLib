#pragma once
#include <cmath>
struct Vector2
{
public:
    float x, y;

public:
    Vector2() : x(0), y(0) {}
    Vector2(float x, float y) : x(x), y(y) {}
    Vector2(float value) : x(value), y(value) {}

    Vector2 operator +(const Vector2 b);
    Vector2 operator -(const Vector2 b);
    Vector2 operator *(const float scaler);

    void operator +=(const Vector2 b);
    void operator -=(const Vector2 b);
    void operator *=(const float scaler);

    bool operator !=(const Vector2 other);
    bool operator == (const Vector2 other);

    float Magnitude() const;
    float SqrMagnitude() const;
    Vector2 Normalize();
    static float Dot(const Vector2 a, const Vector2 b);
};

