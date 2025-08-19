#pragma once
#include <cmath>
#include <iostream>

struct Vector3
{
public:
    float x, y, z;

public:
    Vector3() : x(0), y(0), z(0) {}
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
    Vector3(float value) : x(value), y(value), z(value) {}
    static Vector3 One() { return Vector3(1, 1, 1); }
    static Vector3 Right() { return Vector3(1, 0, 0); }
    static Vector3 Up() { return Vector3(0, 1, 0); }

    Vector3 operator +(const Vector3 b);
    Vector3 operator -(const Vector3 b);
    Vector3 operator *(const float scaler);
    Vector3 operator /(const float divisor);

    void operator +=(const Vector3 b);
    void operator -=(const Vector3 b);
    void operator *=(const float scaler);

    bool operator !=(const Vector3 other);
    bool operator == (const Vector3 other);


    float Magnitude() const;
    float SqrMagnitude() const;
    Vector3 Normalize();
    static float Dot(const Vector3 a, const Vector3 b);
    static Vector3 Cross(const Vector3 a, const Vector3 b);
    static float Distance(Vector3 a, const Vector3& b);

    float * ToArray();

    void Print();

};