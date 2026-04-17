#ifndef MATVEC_FORWARD_HPP
#define MATVEC_FORWARD_HPP

#include <cstdint>
#include <cstddef>
#include <inttypes.h>
#include <cmath>

namespace mv{
    
    using scaf  = float;
    using scad  = double;
    using scald = long double;

    using scai8  = int8_t;
    using scai16 = int16_t;
    using scai32 = int32_t;
    using scai64 = int64_t;
    
    using scau8  = uint8_t;
    using scau16 = uint16_t;
    using scau32 = uint32_t;
    using scau64 = uint64_t;
    
    using sca  = scad;
    using scai = scai64;
    using scau = scai64;


    union any{
        scaf  f;
        scad  d;
        scald ld;

        scai8  i8;
        scai16 i16;
        scai32 i32;
        scai64 i64;
        
        scau8  u8;
        scau16 u16;
        scau32 u32;
        scau64 u64;
        
        std::max_align_t a;
    };


    template <typename A>
    concept scalar_type =
        std::same_as<A, scaf>   ||
        std::same_as<A, scad>   ||
        std::same_as<A, scald>  ||
        std::same_as<A, scai8>  ||
        std::same_as<A, scai16> ||
        std::same_as<A, scai32> ||
        std::same_as<A, scai64> ||
        std::same_as<A, scau8>  ||
        std::same_as<A, scau16> ||
        std::same_as<A, scau32> ||
        std::same_as<A, scau64>;

 
    template <typename A>
    concept scalar_integer_type =
        std::same_as<A, scai8>  ||
        std::same_as<A, scai16> ||
        std::same_as<A, scai32> ||
        std::same_as<A, scai64> ||
        std::same_as<A, scau8>  ||
        std::same_as<A, scau16> ||
        std::same_as<A, scau32> ||
        std::same_as<A, scau64>;

    template <typename A>
    concept scalar_float_type =
        std::same_as<A, scaf> ||
        std::same_as<A, scad> ||
        std::same_as<A, scald>;
 
   
    template <scalar_integer_type A>
    auto mod (A a_, A b_)
        -> A
    {
        return a_ % b_;
    }


    template <scalar_float_type A>
    auto mod (A a_, A b_)
        -> A
    {
        return std::fmod(a_, b_);
    }


}
#endif
