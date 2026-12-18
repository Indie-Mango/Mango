module;

#include "Mango/Core/Macro/Macro.hpp"

export module Mango.Core:Math.Vec;
import :Math.Scalar;
import :Common;

export namespace Mango::Math {
    template<typename T, USize S>
    struct Vec
    {
        T Data[S]{};

        constexpr T& operator[](USize idx) { return Data[idx]; }
        constexpr const T& operator[](USize idx) const { return Data[idx]; }
    };

    template<typename T>
    struct Vec<T, 2>
    {
        union
        {
            T X{}, U;
        };

        union
        {
            T Y{}, V;
        };

        constexpr Vec() = default;
        constexpr explicit Vec(T s) : X(s), Y(s) {}
        constexpr explicit Vec(T x, T y) : X(x), Y(y) {}

        constexpr T& operator[](USize idx)
        {
            switch (idx)
            {
                case 0:
                    return X;
                case 1:
                    return Y;
                default:
                    MANGO_EXIT_PROGRAM();
            }
        }

        constexpr const T& operator[](USize idx) const
        {
            switch (idx)
            {
                case 0:
                    return X;
                case 1:
                    return Y;
                default:
                    MANGO_EXIT_PROGRAM();
            }
        }

        constexpr Vec operator+(T s) const { return Vec{X + s, Y + s}; }
        constexpr Vec operator-(T s) const { return Vec{X - s, Y - s}; }
        constexpr Vec operator*(T s) const { return Vec{X * s, Y * s}; }
        constexpr Vec operator/(T s) const { return Vec{X / s, Y / s}; }

        Vec& operator+=(T s)
        {
            X += s;
            Y += s;
            return *this;
        }

        Vec& operator-=(T s)
        {
            X -= s;
            Y -= s;
            return *this;
        }

        Vec& operator*=(T s)
        {
            X *= s;
            Y *= s;
            return *this;
        }

        Vec& operator/=(T s)
        {
            X /= s;
            Y /= s;
            return *this;
        }

        constexpr Vec operator+(const Vec& v) const { return Vec{X + v.X, Y + v.Y}; }
        constexpr Vec operator-(const Vec& v) const { return Vec{X - v.X, Y - v.Y}; }
        constexpr Vec operator*(const Vec& v) const { return Vec{X * v.X, Y * v.Y}; }
        constexpr Vec operator/(const Vec& v) const { return Vec{X / v.X, Y / v.Y}; }

        Vec& operator+=(const Vec& v)
        {
            X += v.X;
            Y += v.Y;
            return *this;
        }

        Vec& operator-=(const Vec& v)
        {
            X -= v.X;
            Y -= v.Y;
            return *this;
        }

        Vec& operator*=(const Vec& v)
        {
            X *= v.X;
            Y *= v.Y;
            return *this;
        }

        Vec& operator/=(const Vec& v)
        {
            X /= v.X;
            Y /= v.Y;
            return *this;
        }

        constexpr bool operator==(const Vec& other) const { return X == other.X && Y == other.Y; }
    };

    template<typename T>
    struct Vec<T, 3>
    {
        union
        {
            T X{}, U, R;
        };

        union
        {
            T Y{}, V, G;
        };

        union
        {
            T Z{}, W, B;
        };

        constexpr Vec() = default;
        constexpr explicit Vec(T s) : X(s), Y(s), Z(s) {}
        constexpr explicit Vec(T x, T y, T z) : X(x), Y(y), Z(z) {}

        constexpr T& operator[](USize idx)
        {
            switch (idx)
            {
                case 0:
                    return X;
                case 1:
                    return Y;
                case 2:
                    return Z;
                default:
                    MANGO_EXIT_PROGRAM();
            }
        }

        constexpr const T& operator[](USize idx) const
        {
            switch (idx)
            {
                case 0:
                    return X;
                case 1:
                    return Y;
                case 2:
                    return Z;
                default:
                    MANGO_EXIT_PROGRAM();
            }
        }

        constexpr Vec operator+(T s) const { return Vec{X + s, Y + s, Z + s}; }
        constexpr Vec operator-(T s) const { return Vec{X - s, Y - s, Z - s}; }
        constexpr Vec operator*(T s) const { return Vec{X * s, Y * s, Z * s}; }
        constexpr Vec operator/(T s) const { return Vec{X / s, Y / s, Z / s}; }

        Vec& operator+=(T s)
        {
            X += s;
            Y += s;
            Z += s;
            return *this;
        }

        Vec& operator-=(T s)
        {
            X -= s;
            Y -= s;
            Z -= s;
            return *this;
        }

        Vec& operator*=(T s)
        {
            X *= s;
            Y *= s;
            Z *= s;
            return *this;
        }

        Vec& operator/=(T s)
        {
            X /= s;
            Y /= s;
            Z /= s;
            return *this;
        }

        constexpr Vec operator+(const Vec& v) const { return Vec{X + v.X, Y + v.Y, Z + v.Z}; }
        constexpr Vec operator-(const Vec& v) const { return Vec{X - v.X, Y - v.Y, Z - v.Z}; }
        constexpr Vec operator*(const Vec& v) const { return Vec{X * v.X, Y * v.Y, Z * v.Z}; }
        constexpr Vec operator/(const Vec& v) const { return Vec{X / v.X, Y / v.Y, Z / v.Z}; }

        Vec& operator+=(const Vec& v)
        {
            X += v.X;
            Y += v.Y;
            Z += v.Z;
            return *this;
        }

        Vec& operator-=(const Vec& v)
        {
            X -= v.X;
            Y -= v.Y;
            Z -= v.Z;
            return *this;
        }

        Vec& operator*=(const Vec& v)
        {
            X *= v.X;
            Y *= v.Y;
            Z *= v.Z;
            return *this;
        }

        Vec& operator/=(const Vec& v)
        {
            X /= v.X;
            Y /= v.Y;
            Z /= v.Z;
            return *this;
        }

        constexpr bool operator==(const Vec& other) const { return X == other.X && Y == other.Y && Z == other.Z; }
    };

    template<typename T>
    struct Vec<T, 4>
    {
        union
        {
            T X{}, R;
        };

        union
        {
            T Y{}, G;
        };

        union
        {
            T Z{}, B;
        };

        union
        {
            T W{}, A;
        };

        constexpr Vec() = default;
        constexpr explicit Vec(T s) : X(s), Y(s), Z(s), W(s) {}
        constexpr explicit Vec(T x, T y, T z, T w) : X(x), Y(y), Z(z), W(w) {}

        constexpr T& operator[](USize idx)
        {
            switch (idx)
            {
                case 0:
                    return X;
                case 1:
                    return Y;
                case 2:
                    return Z;
                case 3:
                    return W;
                default:
                    MANGO_EXIT_PROGRAM();
            }
        }

        constexpr const T& operator[](USize idx) const
        {
            switch (idx)
            {
                case 0:
                    return X;
                case 1:
                    return Y;
                case 2:
                    return Z;
                case 3:
                    return W;
                default:
                    MANGO_EXIT_PROGRAM();
            }
        }

        constexpr Vec operator-(T s) const { return Vec{X - s, Y - s, Z - s, W - s}; }
        constexpr Vec operator+(T s) const { return Vec{X + s, Y + s, Z + s, W + s}; }
        constexpr Vec operator*(T s) const { return Vec{X * s, Y * s, Z * s, W * s}; }
        constexpr Vec operator/(T s) const { return Vec{X / s, Y / s, Z / s, W / s}; }

        Vec& operator+=(T s)
        {
            X += s;
            Y += s;
            Z += s;
            W += s;
            return *this;
        }

        Vec& operator-=(T s)
        {
            X -= s;
            Y -= s;
            Z -= s;
            W -= s;
            return *this;
        }

        Vec& operator*=(T s)
        {
            X *= s;
            Y *= s;
            Z *= s;
            W *= s;
            return *this;
        }

        Vec& operator/=(T s)
        {
            X /= s;
            Y /= s;
            Z /= s;
            W /= s;
            return *this;
        }

        constexpr Vec operator+(const Vec& v) const { return Vec{X + v.X, Y + v.Y, Z + v.Z, W + v.W}; }
        constexpr Vec operator-(const Vec& v) const { return Vec{X - v.X, Y - v.Y, Z - v.Z, W - v.W}; }
        constexpr Vec operator*(const Vec& v) const { return Vec{X * v.X, Y * v.Y, Z * v.Z, W * v.W}; }
        constexpr Vec operator/(const Vec& v) const { return Vec{X / v.X, Y / v.Y, Z / v.Z, W / v.W}; }

        Vec& operator+=(const Vec& v)
        {
            X += v.X;
            Y += v.Y;
            Z += v.Z;
            W += v.W;
            return *this;
        }

        Vec& operator-=(const Vec& v)
        {
            X -= v.X;
            Y -= v.Y;
            Z -= v.Z;
            W -= v.W;
            return *this;
        }

        Vec& operator*=(const Vec& v)
        {
            X *= v.X;
            Y *= v.Y;
            Z *= v.Z;
            W *= v.W;
            return *this;
        }

        Vec& operator/=(const Vec& v)
        {
            X /= v.X;
            Y /= v.Y;
            Z /= v.Z;
            W /= v.W;
            return *this;
        }

        constexpr bool operator==(const Vec& other) const { return X == other.X && Y == other.Y && Z == other.Z && W == other.W; }
    };

    template<typename T, USize S>
    constexpr T Magnitude(const Vec<T, S>& v)
    {
        T m{};
        for (USize i = 0; i < S; i++)
            m += v[i] * v[i];

        return Sqrt(m);
    }

    template<typename T, USize S>
    constexpr Vec<T, S> Normalize(const Vec<T, S>& v)
    {
        T magnitude = Magnitude(v);

        if (magnitude == 0)
            return {};

        return v / magnitude;
    }

    template<typename T, USize S>
    constexpr T Dot(const Vec<T, S>& v, const Vec<T, S>& w)
    {
        T result{};
        for (USize i = 0; i < S; i++)
            result += v[i] * w[i];

        return result;
    }

    template<typename T>
    constexpr Vec<T, 3> Cross(const Vec<T, 3>& v, const Vec<T, 3>& w)
    {
        return Vec<T, 3>{v.Y * w.Z - v.Z * w.Y, v.Z * w.X - v.X * w.Z, v.X * w.Y - v.Y * w.X};
    }

    template<typename T, USize S>
        requires(S >= 2)
    constexpr Vec<T, 2> XY(const Vec<T, S>& v)
    {
        return Vec<T, 2>{v.X, v.Y};
    }

    template<typename T, USize S>
        requires(S >= 2)
    constexpr Vec<T, 2> XZ(const Vec<T, S>& v)
    {
        return Vec<T, 2>{v.X, v.Z};
    }

    template<typename T, USize S>
        requires(S >= 3)
    constexpr Vec<T, 2> XW(const Vec<T, S>& v)
    {
        return Vec<T, 2>{v.X, v.W};
    }

    template<typename T, USize S>
        requires(S >= 3)
    constexpr Vec<T, 3> XYZ(const Vec<T, S>& v)
    {
        return Vec<T, 3>{v.X, v.Y, v.Z};
    }

    template<typename T, USize S>
        requires(S >= 2)
    constexpr Vec<T, 2> YZ(const Vec<T, S>& v)
    {
        return Vec<T, 2>{v.Y, v.Z};
    }

    template<typename T, USize S>
        requires(S >= 3)
    constexpr Vec<T, 2> YW(const Vec<T, S>& v)
    {
        return Vec<T, 2>{v.Y, v.W};
    }

    template<typename T, USize S>
        requires(S >= 3)
    constexpr Vec<T, 2> ZW(const Vec<T, S>& v)
    {
        return Vec<T, 2>{v.Z, v.W};
    }

    template<typename T, USize S>
    constexpr Vec<T, S> operator*(T s, const Vec<T, S>& v)
    {
        Vec<T, S> result;

        for (USize i = 0; i < S; i++)
            result[i] = s * v[i];

        return result;
    }

    using Vec2 = Vec<F32, 2>;
    using Vec3 = Vec<F32, 3>;
    using Vec4 = Vec<F32, 4>;

    using IVec2 = Vec<S32, 2>;
    using IVec3 = Vec<S32, 3>;
    using IVec4 = Vec<S32, 4>;
} // namespace Mango::Math
