#ifndef MATVEC_VEC3_HPP
#define MATVEC_VEC3_HPP

#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <functional>
#include <utility>
#include <cmath>

#include <matvec/forward.hpp>
#include <matvec/format.hpp>
#include <matvec/vec2.hpp>

using namespace std::string_literals;

namespace mv{

    template <scalar_type A>
    struct vec3t
    {
        static const format::Printer default_printer;
        static const format::Scanner default_scanner;
        
        static format::Printer printer;
        static format::Scanner scanner;
        static bool            enable_formatted_stream;

        A x;
        A y;
        A z;
    

        // Constructor
                 inline vec3t (void)                    noexcept;
                 inline vec3t (const vec3t<A>&)                  =default;     
                 inline vec3t (vec3t<A>&&)                       =default;
                 inline vec3t (A)                       noexcept;
                 inline vec3t (A, A, A)                 noexcept;
                 inline vec3t (const vec2t<A>&, A)      noexcept;
                 inline vec3t (A, const vec2t<A>&)      noexcept;
        explicit inline vec3t (const std::array<A, 3>&) noexcept;
                 
        template <typename B> inline vec3t (const vec3t<B>&) noexcept;

        // Destructor
        inline ~vec3t (void) =default;


        // Writer
        inline void print (std::ostream&, format::Printer& = printer) const;
        inline void write (std::ostream&)                             const;


        // Reader
        inline void scan (std::istream&, format::Scanner& = scanner);
        inline void read (std::istream&);

    
        // Constant Fuction
        inline auto norm       (void) const noexcept -> A;
        inline auto norm       (sca)  const noexcept -> A;
        inline auto det        (void) const noexcept -> A;
        inline auto negate     (void) const noexcept -> vec3t<A>;
        inline auto reciprocal (void) const noexcept -> vec3t<A>;
        inline auto xy         (void) const noexcept -> vec2t<A>;
        inline auto yz         (void) const noexcept -> vec2t<A>;
        inline auto zx         (void) const noexcept -> vec2t<A>;
        inline auto xzy        (void) const noexcept -> vec3t<A>;
        inline auto yxz        (void) const noexcept -> vec3t<A>;
        inline auto yzx        (void) const noexcept -> vec3t<A>;
        inline auto zxy        (void) const noexcept -> vec3t<A>;
        inline auto zyx        (void) const noexcept -> vec3t<A>;
        
        inline auto dot   (const vec3t<A>&) const noexcept -> A;
        inline auto outer (const vec3t<A>&) const noexcept -> vec3t<A>;
        
        template <typename B, typename... As> inline auto image (B&&, As&&...) const
            -> std::enable_if_t<std::is_convertible_v<std::invoke_result_t<B, const A&, As&&...>, A>, vec3t<A>>;


        // Variable Function
        inline auto normalize (void) noexcept -> vec3t<A>&;
        inline auto zeros     (void) noexcept -> vec3t<A>&;
        inline auto ones      (void) noexcept -> vec3t<A>&;

        template <typename B, typename... As> inline auto map (B&&, As&&...)
            -> std::enable_if_t<std::is_convertible_v<std::invoke_result_t<B, const A&, As&&...>, A>, vec3t<A>&>;


        // Constant Unary Operator
        inline auto operator + (void) const noexcept -> vec3t<A>;
        inline auto operator - (void) const noexcept -> vec3t<A>;


        // Variable Unary Operator
        inline auto operator ++ (void) noexcept -> vec3t<A>&;
        inline auto operator -- (void) noexcept -> vec3t<A>&;
        inline auto operator ++ (int)  noexcept -> vec3t<A>;
        inline auto operator -- (int)  noexcept -> vec3t<A>;


        // Constant Binary Operator
        inline auto operator + (A) const noexcept -> vec3t<A>;
        inline auto operator - (A) const noexcept -> vec3t<A>;
        inline auto operator * (A) const noexcept -> vec3t<A>;
        inline auto operator / (A) const noexcept -> vec3t<A>;
        inline auto operator % (A) const noexcept -> vec3t<A>;

        inline auto operator + (const vec3t<A>&) const noexcept -> vec3t<A>;
        inline auto operator - (const vec3t<A>&) const noexcept -> vec3t<A>;
        inline auto operator * (const vec3t<A>&) const noexcept -> vec3t<A>;
        inline auto operator / (const vec3t<A>&) const noexcept -> vec3t<A>;
        inline auto operator % (const vec3t<A>&) const noexcept -> vec3t<A>;

        inline auto operator == (A) const noexcept -> bool;
        inline auto operator != (A) const noexcept -> bool;
 
        inline auto operator == (const vec3t<A>&) const noexcept -> bool;
        inline auto operator != (const vec3t<A>&) const noexcept -> bool;
        
        inline auto operator || (const vec3t<A>&) const noexcept -> A;
        inline auto operator && (const vec3t<A>&) const noexcept -> vec3t<A>;
        

        // Variable Binary Operator
        inline auto operator += (A) noexcept -> vec3t<A>&;
        inline auto operator -= (A) noexcept -> vec3t<A>&;
        inline auto operator *= (A) noexcept -> vec3t<A>&;
        inline auto operator /= (A) noexcept -> vec3t<A>&;
        inline auto operator %= (A) noexcept -> vec3t<A>&;

        inline auto operator += (const vec3t<A>&) noexcept -> vec3t<A>&;
        inline auto operator -= (const vec3t<A>&) noexcept -> vec3t<A>&;
        inline auto operator *= (const vec3t<A>&) noexcept -> vec3t<A>&;
        inline auto operator /= (const vec3t<A>&) noexcept -> vec3t<A>&;
        inline auto operator %= (const vec3t<A>&) noexcept -> vec3t<A>&;
    
        inline auto operator = (const vec3t<A>&)           -> vec3t<A>& =default;
        inline auto operator = (vec3t<A>&&)                -> vec3t<A>& =default;


        // Cast Operator
        explicit operator std::array<A, 3>() const { return std::array<A, 3>{x, y, z}; }
    };


    template <typename A> inline auto operator << (std::ostream&, const vec3t<A>&) -> std::ostream&;
    template <typename A> inline auto operator >> (std::istream&, vec3t<A>&)       -> std::istream&;


    using vec3f  = vec3t<scaf>;
    using vec3d  = vec3t<scad>;
    using vec3ld = vec3t<scald>;
    
    using vec3i8  = vec3t<scai8>;
    using vec3i16 = vec3t<scai16>;
    using vec3i32 = vec3t<scai32>;
    using vec3i64 = vec3t<scai64>;
    
    using vec3u8  = vec3t<scau8>;
    using vec3u16 = vec3t<scau16>;
    using vec3u32 = vec3t<scau32>;
    using vec3u64 = vec3t<scau64>;
    
    using vec3  = vec3t<sca>;
    using vec3i = vec3t<scai>;
    using vec3u = vec3t<scau>;
}

#include "vec3.inl"

#endif
