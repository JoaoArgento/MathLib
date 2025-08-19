#pragma once

#include <iostream>
#include "Vector3.h"
#include "Vector2.h"
#include "Vector4.h"

/// <summary>
///  
/// </summary>

class Matrix4x4
{
private:
    int rows = 4, cols = 4;
    union
    {
        float values[4][4];
        struct
        {
            float m1, m2, m3, m4;
            float m5, m6, m7, m8;
            float m9, m10, m11, m12;
            float m13, m14, m15, m16;
        };
       
    };

public:
    Matrix4x4(float diagonalValue);
    Matrix4x4();
    void Copy(const Matrix4x4 other);
    void Identity();
    void Print();
    Matrix4x4 Translate(const Vector3 target);
    Matrix4x4 Scale(const float scaler);
    Matrix4x4 Scale(const Vector3 scaler);
    Matrix4x4 Rotate(Vector3 eulerAngles);
    Matrix4x4 Inverse();
    Matrix4x4 Transpose();
    static float * Transpose(float* src);

    static Vector3 Unproject(Vector3 screen, Vector2 viewport, float width, float height, Matrix4x4 projection, Matrix4x4 view);
    static Vector3 Unproject(Vector3 screen, Vector2 size, Matrix4x4 projection, Matrix4x4 view);

    float* GetAddress() { return &values[0][0]; }
    Vector3 operator *(const Vector3 b);
    Vector4 operator *(const Vector4 b);

    Matrix4x4 operator *(const Matrix4x4 b);
    Matrix4x4 operator *=(const Matrix4x4 b);
    static Matrix4x4 Frustum(float fov, float aspectRatio, float nearPlane, float farPlane);
    static Matrix4x4 LookAt(Vector3 position, Vector3 targetPosition, Vector3 upAxis);
};

