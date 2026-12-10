export module Mango.Core:Common;
import std;

export namespace Mango {
    using F32 = float;
    using F64 = double;

    using U8 = std::uint8_t;
    using U16 = std::uint16_t;
    using U32 = std::uint32_t;
    using U64 = std::uint64_t;

    using USize = std::size_t;

    using S8 = std::int8_t;
    using S16 = std::int16_t;
    using S32 = std::int32_t;
    using S64 = std::int64_t;

    using UUID = U64;

    using AssetHandle = U64;
    using ResourceHandle = U64;

    using PipelineHandle = U64;
    using MaterialHandle = U64;
} // namespace Mango
