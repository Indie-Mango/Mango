export module Mango.Core:Math.Quat;
import :Math.Const;
import :Math.Angle;
import :Math.Vec;
import :Math.Mat;
import :Common;

export namespace Mango::Math {
    struct Quat
    {
        F32 W = 1.0f;
        F32 X = 0.0f;
        F32 Y = 0.0f;
        F32 Z = 0.0f;

        constexpr Quat() = default;
        constexpr Quat(F32 w, F32 x, F32 y, F32 z) : W(w), X(x), Y(y), Z(z) {}
    };

    constexpr Quat AngleAxis(F32 rad, const Vec3& axis)
    {
        Vec3 n = Normalize(axis);

        F32 half = rad * 0.5f;
        F32 s = Sin(half);

        return {Cos(half), n.X * s, n.Y * s, n.Z * s};
    }

    constexpr Vec3 Rotate(const Quat& q, const Vec3& v)
    {
        Vec3 u(q.X, q.Y, q.Z);
        Vec3 t = 2.0f * Cross(u, v);

        return v + q.W * t + Cross(u, t);
    }

    constexpr Quat FromEuler(const Vec3& euler)
    {
        Vec3 half = euler * 0.5f;

        F32 cx = Cos(half.X);
        F32 cy = Cos(half.Y);
        F32 cz = Cos(half.Z);

        F32 sx = Sin(half.X);
        F32 sy = Sin(half.Y);
        F32 sz = Sin(half.Z);

        return Quat(cx * cy * cz + sx * sy * sz, // W
                    sx * cy * cz - cx * sy * sz, // X
                    cx * sy * cz + sx * cy * sz, // Y
                    cx * cy * sz - sx * sy * cz // Z
        );
    }

    constexpr Mat4 ToMat4(const Quat& q)
    {
        F32 xx = q.X * q.X;
        F32 yy = q.Y * q.Y;
        F32 zz = q.Z * q.Z;

        F32 xy = q.X * q.Y;
        F32 xz = q.X * q.Z;
        F32 yz = q.Y * q.Z;

        F32 wx = q.W * q.X;
        F32 wy = q.W * q.Y;
        F32 wz = q.W * q.Z;

        Mat4 result{1.0f};

        result[0][0] = 1.0f - 2.0f * (yy + zz);
        result[0][1] = 2.0f * (xy + wz);
        result[0][2] = 2.0f * (xz - wy);

        result[1][0] = 2.0f * (xy - wz);
        result[1][1] = 1.0f - 2.0f * (xx + zz);
        result[1][2] = 2.0f * (yz + wx);

        result[2][0] = 2.0f * (xz + wy);
        result[2][1] = 2.0f * (yz - wx);
        result[2][2] = 1.0f - 2.0f * (xx + yy);

        return result;
    }
} // namespace Mango::Math
