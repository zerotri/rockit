#pragma once
#include <rockit/math/vec2.h>
#include <rockit/math/vec3.h>

namespace Rockit {
    struct Mat4 {
        static const Mat4 Identity;
        float m[16] = {0.0f};

        Mat4() = default;

        explicit Mat4(float value)
                : m{
                value, 0.0f, 0.0f, 0.0f,
                0.0f, value, 0.0f, 0.0f,
                0.0f, 0.0f, value, 0.0f,
                0.0f, 0.0f, 0.0f, value,
        } {};

        Mat4(float m00, float m01, float m02, float m03,
             float m10, float m11, float m12, float m13,
             float m20, float m21, float m22, float m23,
             float m30, float m31, float m32, float m33)
                : m{
                m00, m01, m02, m03,
                m10, m11, m12, m13,
                m20, m21, m22, m23,
                m30, m31, m32, m33
        } {};

        [[nodiscard]] static Mat4
        ProjectPerspective(float fieldOfView, float aspectRatio, float zNearPlane, float zFarPlane) {
            auto xScale = 1.0f / atan(fieldOfView * 0.5f);
            auto yScale = xScale / aspectRatio;

            Mat4 result = {
                    (float) yScale, 0.0f, 0.0f, 0.0f,
                    0.0f, (float) xScale, 0.0f, 0.0f,
                    0.0f, 0.0f, zFarPlane / (zNearPlane - zFarPlane), -1.0f,
                    0.0f, 0.0f, zNearPlane * zFarPlane / (zNearPlane - zFarPlane), 0.0f
            };
            return result;
        }

        [[nodiscard]] Mat4 Translate(Vec3 translation) const {
            Mat4 result = *this;
            result.m[3] = m[0] * translation.x + m[1] * translation.y + m[2] * translation.z + m[3];
            return result;
        }

        [[nodiscard]] Mat4 Rotate(float angle, Vec3 axis) const {

            auto angleCos = cos(angle);
            auto angleSin = sin(angle);

            auto axisNormal = axis.Normal();
            auto temp = axisNormal * (1.0f - angleCos);
            Mat4 rotation = {
                    static_cast<float>( angleCos * temp.x * axisNormal.x),
                    static_cast<float>( temp.x * axisNormal.y + angleSin * axisNormal.z),
                    static_cast<float>( temp.x * axisNormal.z - angleSin * axisNormal.y),
                    0.0f,
                    static_cast<float>( temp.y * axisNormal.x - angleSin * axisNormal.z),
                    static_cast<float>( angleCos + temp.y * axisNormal.y),
                    static_cast<float>( temp.y * axisNormal.z + angleSin * axisNormal.x),
                    0.0f,
                    static_cast<float>( temp.z * axisNormal.x + angleSin * axisNormal.y),
                    static_cast<float>( temp.z * axisNormal.y - angleSin * axisNormal.x),
                    static_cast<float>( angleCos + temp.z * axisNormal.z),
                    0.0f,
                    0.0f, 0.0f, 0.0f, 0.0f
            };

            Mat4 result = {
                    m[0] * rotation.m[0] + m[1] * rotation.m[1] + m[2] * rotation.m[2],
                    m[1] * rotation.m[4] + m[1] * rotation.m[5] + m[2] * rotation.m[6],
                    m[2] * rotation.m[8] + m[1] * rotation.m[9] + m[2] * rotation.m[10],
                    m[3],
                    0.0f, 0.0f, 0.0f, 0.0f,
                    0.0f, 0.0f, 0.0f, 0.0f,
                    0.0f, 0.0f, 0.0f, 0.0f,
            };
            return result;
        }

        Mat4 operator*(const Mat4 &other) const {
            Mat4 result;

            result.m[0] = m[0] * other.m[0] + m[1] * other.m[4] + m[2] * other.m[8] + m[3] * other.m[12];
            result.m[1] = m[0] * other.m[1] + m[1] * other.m[5] + m[2] * other.m[9] + m[3] * other.m[13];
            result.m[2] = m[0] * other.m[2] + m[1] * other.m[6] + m[2] * other.m[10] + m[3] * other.m[14];
            result.m[3] = m[0] * other.m[3] + m[1] * other.m[7] + m[2] * other.m[11] + m[3] * other.m[15];

            result.m[4] = m[4] * other.m[0] + m[5] * other.m[4] + m[6] * other.m[8] + m[7] * other.m[12];
            result.m[5] = m[4] * other.m[1] + m[5] * other.m[5] + m[6] * other.m[9] + m[7] * other.m[13];
            result.m[6] = m[4] * other.m[2] + m[5] * other.m[6] + m[6] * other.m[10] + m[7] * other.m[14];
            result.m[7] = m[4] * other.m[3] + m[5] * other.m[7] + m[6] * other.m[11] + m[7] * other.m[15];

            result.m[8] = m[8] * other.m[0] + m[9] * other.m[4] + m[10] * other.m[8] + m[11] * other.m[12];
            result.m[9] = m[8] * other.m[1] + m[9] * other.m[5] + m[10] * other.m[9] + m[11] * other.m[13];
            result.m[10] = m[8] * other.m[2] + m[9] * other.m[6] + m[10] * other.m[10] + m[11] * other.m[14];
            result.m[11] = m[8] * other.m[3] + m[9] * other.m[7] + m[10] * other.m[11] + m[11] * other.m[15];

            result.m[12] = m[12] * other.m[0] + m[13] * other.m[4] + m[14] * other.m[8] + m[15] * other.m[12];
            result.m[13] = m[12] * other.m[1] + m[13] * other.m[5] + m[14] * other.m[9] + m[15] * other.m[13];
            result.m[14] = m[12] * other.m[2] + m[13] * other.m[6] + m[14] * other.m[10] + m[15] * other.m[14];
            result.m[15] = m[12] * other.m[3] + m[13] * other.m[7] + m[14] * other.m[11] + m[15] * other.m[15];

            return result;
        }
    };
}