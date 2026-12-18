export module Mango.Core:Math.Angle;
import :Math.Const;
import :Math.Vec;
import :Common;

import std;

export namespace Mango::Math {
    constexpr F32 Degrees(F32 rad) { return rad * (180 / PI); }
    constexpr F32 Radians(F32 deg) { return deg * (PI / 180); }

    template<typename T, USize S>
    constexpr Vec<T, S> Degrees(const Vec<T, S>& rad)
    {
        return rad * (180 / PI);
    }

    template<typename T, USize S>
    constexpr Vec<T, S> Radians(const Vec<T, S>& deg)
    {
        return deg * (PI / 180);
    }

    constexpr F32 Sin(F32 rad) { return std::sin(rad); }
    constexpr F32 Cos(F32 rad) { return std::cos(rad); }
    constexpr F32 Tan(F32 rad) { return std::tan(rad); }

    constexpr F32 Asin(F32 rad) { return std::asin(rad); }
    constexpr F32 Acos(F32 rad) { return std::acos(rad); }
    constexpr F32 Atan(F32 rad) { return std::atan(rad); }
    constexpr F32 Atan2(F32 x, F32 y) { return std::atan2(x, y); }
} // namespace Mango::Math
