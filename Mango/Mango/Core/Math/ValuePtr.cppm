export module Mango.Core:Math.ValuePtr;
import :Math.Vec;
import :Math.Mat;

export namespace Mango::Math {
    template<typename T, USize S>
    constexpr T* ValuePtr(Vec<T, S>& v)
    {
        return &v[0];
    }
    
    template<typename T, USize S>
    constexpr const T* ValuePtr(const Vec<T, S>& v)
    {
        return &v[0];
    }

    template<typename T, USize R, USize C>
    constexpr T* ValuePtr(Mat<T, R, C>& v)
    {
        return ValuePtr(v[0]);
    }
    
    template<typename T, USize R, USize C>
    constexpr const T* ValuePtr(const Mat<T, R, C>& v)
    {
        return ValuePtr(v[0]);
    }
} // namespace Mango::Math
