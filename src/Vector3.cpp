#include "Vector3.h"

Vector3 Vector3::operator+(const Vector3 b)
{
    return Vector3(this->x + b.x, this->y + b.y, this->z + b.z);
}

Vector3 Vector3::operator-(const Vector3  b)
{
    return Vector3(this->x - b.x, this->y - b.y, this->z - b.z);
}

Vector3 Vector3::operator*(const float scaler)
{
    return Vector3(this->x * scaler, this->y * scaler, this->z * scaler);
}

Vector3 Vector3::operator/(const float divisor)
{
    return Vector3(this->x / divisor, this->y / divisor, this->z / divisor);
}

void Vector3::operator+=(const Vector3 b)
{
    this->x += b.x;
    this->y += b.y;
    this->z += b.z;
}

void Vector3::operator-=(const Vector3 b)
{
    this->x -= b.x;
    this->y -= b.y;
    this->z -= b.z;
}

void Vector3::operator*=(const float scaler)
{
    this->x *= scaler;
    this->y *= scaler;
    this->z *= scaler;
}

bool Vector3::operator!=(const Vector3 other)
{
    return !((*this) == other);
}

bool Vector3::operator==(const Vector3 other)
{
    return this->x == other.x && this->y == other.y && this->z == other.z;
}

float Vector3::Magnitude() const
{
    return sqrt(this->x * this->x + this->y * this->y + this->z * this->z);
}

float Vector3::SqrMagnitude() const
{
	return (this->x * this->x + this->y * this->y + this->z * this->z);
}

Vector3 Vector3::Normalize()
{
    float magnitude = 1 / Magnitude();

    if (magnitude > 0)
        return Vector3(this->x * magnitude, this->y * magnitude, this->z * magnitude);

    return Vector3();
}

float Vector3::Dot(const Vector3 a, const Vector3 b)
{
    return (a.x * b.x + a.y * b.y + a.z * b.z);
}

Vector3 Vector3::Cross(const Vector3 a, const Vector3 b)
{
    return Vector3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x    
    );
}

float Vector3::Distance(Vector3 a, const Vector3& b)
{
    return (a - b).Magnitude();
}

float* Vector3::ToArray()
{
    float* array = new float[3];
    array[0] = this->x;
    array[1] = this->y;
    array[2] = this->z;
    return array;
}

void Vector3::Print()
{
    std::cout << this->x << std::endl;
    std::cout << this->y << std::endl;
    std::cout << this->z << std::endl;


}
