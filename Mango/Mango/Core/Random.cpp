#include "Random.hpp"

#include <random>

namespace Mango {
    namespace {
        std::random_device rd;
        std::mt19937_64 mt{rd()};
        std::uniform_int_distribution<U64> distU64{1, UINT64_MAX};
    }
    
    U64 Random::NewU64()
    {
        return distU64(mt);
    }
} // namespace Mango
