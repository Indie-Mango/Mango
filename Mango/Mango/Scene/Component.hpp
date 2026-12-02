#pragma once
#include "Mango/Common/CommonTypes.hpp"

#include <string>

namespace Mango {
    struct IDComponent
    {
        std::string Name;
        UUID UUID = 0;
    };
} // namespace Mango
