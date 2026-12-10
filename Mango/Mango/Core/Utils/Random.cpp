module Mango.Core;
import std;

namespace Mango {
    namespace {
        std::random_device rd;
        std::mt19937_64 mt{rd()};
        std::uniform_int_distribution<U64> distU64{1, std::numeric_limits<U64>::max()};
    } // namespace

    U64 Random::NewU64() { return distU64(mt); }
} // namespace Mango
