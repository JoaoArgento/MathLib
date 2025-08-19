#include "Matrix4x4.h"
#include "Mathf.h"


Matrix4x4::Matrix4x4(float diagonalValue)
{
    for (int i = 0; i < this->rows; i++)
    {
        for (int j = 0; j < this->cols; j++)
        {
            values[i][j] = i == j ? diagonalValue : 0;
        }
    }
}

Matrix4x4::Matrix4x4()
{
    for (int i = 0; i < this->rows; i++)
    {
        for (int j = 0; j < this->cols; j++)
        {
             values[i][j] = 0; 
        }
    }
}

void Matrix4x4::Copy(const Matrix4x4 other)
{
    for (int i = 0; i < this->rows; i++)
    {
        for (int j = 0; j < this->cols; j++)
        {
            values[i][j] = other.values[i][j];
        }
    }
}


void Matrix4x4::Identity()
{
    for (int i = 0; i < this->rows; i++)
    {
        for (int j = 0; j < this->cols; j++)
        {
            values[i][j] = i == j ? 1 : 0;

        }
    }

}

void Matrix4x4::Print()
{
    for (int i = 0; i < this->rows; i++)
    {
        for (int j = 0; j < this->cols; j++)
        {
            std::cout << " " << values[i][j] << " ";
        }

        std::cout << std::endl;
    }
}

Matrix4x4 Matrix4x4::Translate(const Vector3 target)
{
    Matrix4x4 result = Matrix4x4(1.0f);
    result.m4 = target.x;
    result.m8 = target.y;
    result.m12 = target.z;
    return result;
}

Matrix4x4 Matrix4x4::Scale(const float scaler)
{
    m1 = scaler;
    m6 = scaler;
    m11 = scaler;
    return (*this);
}

Matrix4x4 Matrix4x4::Scale(const Vector3 scaler)
{
    m1 = scaler.x;
    m6 = scaler.y;
    m11 = scaler.z;

    return (*this);
}

Matrix4x4 Matrix4x4::Rotate(Vector3 eulerAngles)
{
    float angleX = Mathf::Deg2Rad(eulerAngles.x);
    float angleY = Mathf::Deg2Rad(eulerAngles.y);
    float angleZ = Mathf::Deg2Rad(eulerAngles.z);

    float cosAngleX = cos(angleX), sinAngleX = sin(angleX);
    float cosAngleY = cos(angleY), sinAngleY = sin(angleY);
    float cosAngleZ = cos(angleZ), sinAngleZ = sin(angleZ);

    Matrix4x4 result = Matrix4x4(1.0f);
 
    result.m1 = cosAngleY * cosAngleZ;
    result.m2 = -cosAngleY * sinAngleZ;
    result.m3 = sinAngleY;
    result.m5 = sinAngleX * sinAngleY * cosAngleZ + cosAngleX * sinAngleZ;
    result.m6 = -sinAngleX * sinAngleY * sinAngleZ + cosAngleX * cosAngleZ;
    result.m7 = -sinAngleX * cosAngleY;
    result.m9 = -cosAngleX * sinAngleY * cosAngleZ + sinAngleX * sinAngleZ;
    result.m10 = cosAngleX * sinAngleY * sinAngleZ + sinAngleX * cosAngleZ;
    result.m11 = cosAngleX * cosAngleY;
 
    return result;

}

Matrix4x4 Matrix4x4::Inverse()
{
    Matrix4x4 inverse(1.0f);

    float* m = &values[0][0];

    float* out = &inverse.values[0][0];

    out[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] +
        m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
    out[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] -
        m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
    out[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] +
        m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
    out[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] -
        m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];

    out[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] -
        m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
    out[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] +
        m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
    out[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] -
        m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
    out[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] +
        m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];

    out[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] +
        m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
    out[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] -
        m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
    out[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] +
        m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
    out[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] -
        m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];

    out[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] -
        m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
    out[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] +
        m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
    out[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] -
        m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
    out[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] +
        m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];

    float det = m[0] * out[0] + m[1] * out[4] + m[2] * out[8] + m[3] * out[12];

    if (fabs(det) < 1e-6f)
    {
        std::cout << "Não tem inversa!" << std::endl;
        return Matrix4x4();
    }

    det = 1.0f / det;

    for (int i = 0; i < rows * cols; i++)
    {
        out[i] *= det;
    }

    return inverse;
}
Matrix4x4 Matrix4x4::Transpose()
{
    Matrix4x4 result;
    Matrix4x4 m = (*this);

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            result.values[i][j] = m.values[j][i];
        }
    }

    return result;
}

float* Matrix4x4::Transpose(float* src)
{
    float* dst = new float[16];
        
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            dst[j * 4 + i] = src[i * 4 + j];
        }
    }
    return dst;
}


Vector3 Matrix4x4::Unproject(Vector3 screen, Vector2 viewport, float width, float height, Matrix4x4 projection, Matrix4x4 view)
{
    Vector3 temp = screen;
    Matrix4x4 inversedMatrix = Matrix4x4(1.0f);

    inversedMatrix.Copy((projection * view).Inverse());

    temp.x = 2.0f * (temp.x - viewport.x) / width - 1.0f;
    temp.y = 1.0f - 2.0f * (temp.y - viewport.y) / height;

    Vector3 unproject = inversedMatrix * temp;

    return unproject;
}

Vector3 Matrix4x4::Unproject(Vector3 screen, Vector2 size, Matrix4x4 projection, Matrix4x4 view)
{
    Vector3 temp = screen;

    temp.x = (2.0f * temp.x) / size.x - 1.0f;
    temp.y = 1.0f - (2.0f * temp.y) / size.y;
    temp.z = 1.0f;

    Vector4 clipped = Vector4(temp.x, temp.y, -1.0f, 1.0f);
    Vector4 eye = projection.Inverse() * clipped;

    eye = Vector4(eye.x, eye.y, -1.0f, 0.0f);

    Vector4 worldVec4 = view.Inverse() * eye;

    Vector3 world = Vector3(worldVec4.x, worldVec4.y, worldVec4.z);

    return world;
}
Vector3 Matrix4x4::operator*(const Vector3 b)
{
    float x = m1 * b.x + m2 * b.y + m3 * b.z + m4 * 1.0f;
    float y = m5 * b.x + m6 * b.y + m7 * b.z + m8 * 1.0f;
    float z = m9 * b.x + m10 * b.y + m11 * b.z + m12 * 1.0f;
    float w = m13 * b.x + m14 * b.y + m15 * b.z + m16 * 1.0f;

    if (fabs(w) > 1e-6) 
        return Vector3(x / w, y / w, z / w);
    
    return Vector3(x, y, z);
}

Vector4 Matrix4x4::operator*(const Vector4 b)
{
    float x = m1 * b.x + m2 * b.y + m3 * b.z + m4 * b.w;
    float y = m5 * b.x + m6 * b.y + m7 * b.z + m8 * b.w;
    float z = m9 * b.x + m10 * b.y + m11 * b.z + m12 * b.w;
    float w = m13 * b.x + m14 * b.y + m15 * b.z + m16 * b.w;

    if (fabs(w) > 1e-6)
        return Vector4(x / w, y / w, z / w, w);

    return Vector4(x, y, z, w);
}

Matrix4x4 Matrix4x4::operator*(const Matrix4x4 b)
{
    Matrix4x4 result = Matrix4x4(0.0f);

    int matrixSize = 4;

    for (int i = 0; i < matrixSize; i++)
    {
        for (int j = 0; j < matrixSize; j++)
        {
            for (int k = 0; k < matrixSize; k++)
            { 
                result.values[i][j] += this->values[i][k] * b.values[k][j];
            }
        }
    }
    return result;
}

Matrix4x4 Matrix4x4::operator*=(const Matrix4x4 b)
{
    return (*this) * b;
}

Matrix4x4 Matrix4x4::Frustum(float fov, float aspectRatio, float nearPlane, float farPlane)
{
    Matrix4x4 result = Matrix4x4(1.0f);

    float angleInRadians = Mathf::Deg2Rad(fov / 2);

    float tangent = tan(angleInRadians);
    float top = nearPlane * tangent;
    float right = top * aspectRatio;

    result.m1 = nearPlane / right;
    result.m6 = nearPlane / top;
    result.m11 = -(farPlane + nearPlane) / (farPlane - nearPlane);
    result.m12 = -1;
    result.m14 = -(2 * farPlane * nearPlane) / (farPlane - nearPlane);

    return result;
}

Matrix4x4 Matrix4x4::LookAt(Vector3 position, Vector3 targetPosition, Vector3 upAxis)
{
    Matrix4x4 result =  Matrix4x4(1.0f);
    
    Vector3 dir = (targetPosition - position).Normalize();
    Vector3 right = Vector3::Cross(dir, upAxis).Normalize();
    Vector3 up = Vector3::Cross(right, dir);
    result.m1 = right.x;
    result.m2 = right.y;
    result.m3 = right.z;

    result.m5 = up.x;
    result.m6 = up.y;
    result.m7 = up.z;


    result.m9 =  -dir.x;
    result.m10 = -dir.y;
    result.m11 = -dir.z;

    result.m4 = -Vector3::Dot(right, position);
    result.m8 = -Vector3::Dot(up, position);
    result.m12 = Vector3::Dot(dir, position);


    return result;
}




