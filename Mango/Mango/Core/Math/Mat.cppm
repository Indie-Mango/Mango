export module Mango.Core:Math.Mat;
import :Math.Vec;
import :Common;

export namespace Mango::Math {
    template<typename T, USize C, USize R>
    struct Mat
    {
        using ColType = Vec<T, R>;
        ColType Columns[C]{};

        constexpr Mat() = default;
        constexpr Mat(T diagonal)
        {
            for (USize i = 0; i < Min(C, R); i++)
                Columns[i][i] = diagonal;
        }

        constexpr ColType& operator[](USize i) { return Columns[i]; }
        constexpr const ColType& operator[](USize i) const { return Columns[i]; }

        constexpr bool operator==(const Mat&) const = default;
    };

    template<typename T, USize C, USize R>
    constexpr Mat<T, R, C> Transpose(const Mat<T, C, R>& m)
    {
        Mat<T, R, C> result;

        for (USize c = 0; c < C; c++)
            for (USize r = 0; r < R; r++)
                result[r][c] = m[c][r];

        return result;
    }

    template<typename T, USize C1, USize R, USize C2>
    constexpr Mat<T, C2, R> operator*(const Mat<T, C1, R>& a, const Mat<T, C2, C1>& b)
    {
        Mat<T, C2, R> result;

        for (USize c = 0; c < C2; c++)
            result[c] = a * b[c];

        return result;
    }

    template<typename T, USize C, USize R>
    constexpr Vec<T, R> operator*(const Mat<T, C, R>& m, const Vec<T, C>& v)
    {
        Vec<T, R> result{};

        for (USize c = 0; c < C; c++)
            result = result + m[c] * v[c];

        return result;
    }

    using Mat4 = Mat<F32, 4, 4>;
} // namespace Mango::Math
