export module Mango.Core:Math.Transform;
import :Math.Mat;
import :Math.Angle;

export namespace Mango::Math {
    constexpr Mat4 Translate(const Vec3& pos)
    {
        Mat4 result{1.0f};

        result[3][0] = pos.X;
        result[3][1] = pos.Y;
        result[3][2] = pos.Z;

        return result;
    }

    constexpr Mat4 Rotate(F32 rad, const Vec3& axis)
    {
        Vec3 a = Normalize(axis);

        F32 c = Cos(rad);
        F32 s = Sin(rad);
        F32 t = 1.0f - c;

        F32 x = a.X;
        F32 y = a.Y;
        F32 z = a.Z;

        Mat4 result(1.0f);

        result[0][0] = c + x * x * t;
        result[0][1] = y * x * t + z * s;
        result[0][2] = z * x * t - y * s;

        result[1][0] = x * y * t - z * s;
        result[1][1] = c + y * y * t;
        result[1][2] = z * y * t + x * s;

        result[2][0] = x * z * t + y * s;
        result[2][1] = y * z * t - x * s;
        result[2][2] = c + z * z * t;

        return result;
    }

    constexpr Mat4 Scale(const Vec3& scale)
    {
        Mat4 result{1.0f};

        result[0][0] = scale.X;
        result[1][1] = scale.Y;
        result[2][2] = scale.Z;

        return result;
    }

    constexpr Mat4 LookAtRH(const Vec3& eye, const Vec3& center, const Vec3& up)
    {
        Vec3 f = Normalize(center - eye);
        Vec3 s = Normalize(Cross(f, up));
        Vec3 u = Cross(s, f);

        Mat4 result{1.0f};

        result[0][0] = s.X;
        result[1][0] = s.Y;
        result[2][0] = s.Z;

        result[0][1] = u.X;
        result[1][1] = u.Y;
        result[2][1] = u.Z;

        result[0][2] = -f.X;
        result[1][2] = -f.Y;
        result[2][2] = -f.Z;

        result[3][0] = -Dot(s, eye);
        result[3][1] = -Dot(u, eye);
        result[3][2] = Dot(f, eye);

        return result;
    }

    constexpr Mat4 PerspectiveRH(F32 fovY, F32 aspect, F32 zNear, F32 zFar)
    {
        F32 q = 1.0f / Tan(fovY * 0.5f);

        Mat4 result{0.0f};

        result[0][0] = q / aspect;
        result[1][1] = -q;

        result[2][2] = zFar / (zNear - zFar);
        result[3][2] = -(zFar * zNear) / (zFar - zNear);

        result[2][3] = -1.0f;

        return result;
    }
} // namespace Mango::Math
