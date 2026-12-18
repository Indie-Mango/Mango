export module Mango.Core:Math.Scalar;
import :Math.Const;
import :Common;

import std;

export namespace Mango::Math {
    template<typename... Args>
    constexpr decltype(auto) Round(Args&&... args)
    {
        return std::round(std::forward<Args>(args)...);
    }

    template<typename... Args>
    constexpr decltype(auto) Floor(Args&&... args)
    {
        return std::floor(std::forward<Args>(args)...);
    }

    template<typename... Args>
    constexpr decltype(auto) Ceil(Args&&... args)
    {
        return std::ceil(std::forward<Args>(args)...);
    }

    template<std::floating_point F>
    constexpr F RoundTo(F f, F to)
    {
        return Round(f / to) * to;
    }

    template<std::floating_point F>
    constexpr F FloorTo(F f, F to)
    {
        return Floor(f / to) * to;
    }

    template<std::floating_point F>
    constexpr F CeilTo(F f, F to)
    {
        return Ceil(f / to) * to;
    }

    template<typename... Args>
    constexpr decltype(auto) Min(Args&&... args)
    {
        return std::min(std::forward<Args>(args)...);
    }

    template<typename... Args>
    constexpr decltype(auto) Max(Args&&... args)
    {
        return std::max(std::forward<Args>(args)...);
    }

    template<typename... Args>
    constexpr decltype(auto) Clamp(Args&&... args)
    {
        return std::clamp(std::forward<Args>(args)...);
    }

    template<typename... Args>
    constexpr decltype(auto) Abs(Args&&... args)
    {
        return std::abs(std::forward<Args>(args)...);
    }

    template<typename... Args>
    constexpr decltype(auto) Lerp(Args&&... args)
    {
        return std::lerp(std::forward<Args>(args)...);
    }

    template<typename... Args>
    constexpr decltype(auto) Sqrt(Args&&... args)
    {
        return std::sqrt(std::forward<Args>(args)...);
    }
} // namespace Mango::Math
