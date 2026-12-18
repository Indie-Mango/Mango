module;
#include "Mango/Core/Macro/Macro.hpp"

module Mango.Test.Math;

import Mango;

namespace Mango::Test {
    void Math::VecTest()
    {
        Mango::Math::Vec3 v{1.0f, 0.0f, 0.0f};
        ASSERT(Mango::Math::Magnitude(v) == 1, "Magnitude of a vector does NOT work");

        v = Mango::Math::Vec3{0.0f, 3.0f, 4.0f};
        {
            Mango::Math::Vec3 expectation{0.0f, 0.6f, 0.8f};
            Mango::Math::Vec3 n = Mango::Math::Normalize(v);
            ASSERT((Mango::Math::RoundTo(n.Z, 0.1f)) == Mango::Math::RoundTo(expectation.Z, 0.1f) &&
                           Mango::Math::RoundTo(n.Y, 0.1f) == Mango::Math::RoundTo(expectation.Y, 0.1f),
                   "Normalizing vector does NOT work");
        }

        v = Mango::Math::Vec3{1.0f, 0.0f, 0.0f};
        Mango::Math::Vec3 w{0.0f, 1.0f, 0.0f};
        ASSERT(Mango::Math::Dot(v, w) == 0.0f, "Dot product does NOT work");
        w = Mango::Math::Vec3{-1.0f, 0.0f, 0.0f};
        ASSERT(Mango::Math::Dot(v, w) == -1.0f, "Dot product does NOT work");
        w = Mango::Math::Vec3{1.0f, 0.0f, 0.0f};
        ASSERT(Mango::Math::Dot(v, w) == 1.0f, "Dot product does NOT work");

        w = Mango::Math::Vec3{0.0f, 1.0f, 0.0f};
        ASSERT((Mango::Math::Cross(v, w) == Mango::Math::Vec3{0.0f, 0.0f, 1.0f}), "Cross product does NOT work");
    }
} // namespace Mango::Test
