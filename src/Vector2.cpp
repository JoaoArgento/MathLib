#include "Vector2.h"

Vector2 Vector2::operator+(const Vector2 b)
{
    return Vector2(this->x + b.x, this->y + b.y);
}

Vector2 Vector2::operator-(const Vector2 b)
{
    return Vector2(this->x - b.x, this->y - b.y);
}

Vector2 Vector2::operator*(const float scaler)
{
    return Vector2(this->x * scaler, this->y * scaler);
}

void Vector2::operator+=(const Vector2 b)
{
    this->x += b.x;
    this->y += b.y;
}

void Vector2::operator-=(const Vector2 b)
{
    this->x -= b.x;
    this->y -= b.y;
}

void Vector2::operator*=(const float scaler)
{
    this->x *= scaler;
    this->y *= scaler;
}

bool Vector2::operator!=(const Vector2 other)
{
    return !((*this) == other);
}

bool Vector2::operator==(const Vector2 other)
{
    return (this->x == other.x && this->y == other.y);
}

float Vector2::Magnitude() const
{
    return sqrt(this->x * this->x + this->y * this->y);
}

float Vector2::SqrMagnitude() const
{
    return this->x * this->x + this->y * this->y;
}

Vector2 Vector2::Normalize()
{
    float mag = Magnitude();

    if (mag <= 0)
    {
        return Vector2();
    }
    return Vector2(this->x / mag, this->y / mag);
}

float Vector2::Dot(const Vector2 a, const Vector2 b)
{
    return (a.x * b.x + a.y * b.y);
}
