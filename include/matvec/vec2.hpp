#ifndef MATVEC_VEC2_HPP
#define MATVEC_VEC2_HPP

#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <functional>
#include <utility>
#include <cmath>

#include <matvec/forward.hpp>
#include <matvec/format.hpp>

using namespace std::string_literals;

namespace mv{

    template <scalar_type A>
    struct vec2t
    {
        static const format::Printer default_printer;
        static const format::Scanner default_scanner;
        
        static format::Printer printer;
        static format::Scanner scanner;
        static bool            enable_formatted_stream;

        A x;
        A y;
    

        // Constructor
                 inline vec2t (void)                    noexcept;
                 inline vec2t (const vec2t<A>&)                   =default;     
                 inline vec2t (vec2t<A>&&)                        =default;
                 inline vec2t (A)                       noexcept;
                 inline vec2t (A, A)                    noexcept;
        explicit inline vec2t (const std::array<A, 2>&) noexcept;
                 
        template <typename B> inline vec2t (const vec2t<B>&) noexcept;


        // Destructor
        inline ~vec2t (void) =default;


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
        inline auto negate     (void) const noexcept -> vec2t<A>;
        inline auto reciprocal (void) const noexcept -> vec2t<A>;
        inline auto yx         (void) const noexcept -> vec2t<A>;
        
        inline auto dot   (const vec2t<A>&) const noexcept -> A;
        inline auto outer (const vec2t<A>&) const noexcept -> A;
        
        template <typename B, typename... As> inline auto image (B&&, As&&...) const
            -> std::enable_if_t<std::is_convertible_v<std::invoke_result_t<B, const A&, As&&...>, A>, vec2t<A>>;


        // Variable Function
        inline auto normalize (void) noexcept -> vec2t<A>&;
        inline auto zeros     (void) noexcept -> vec2t<A>&;
        inline auto ones      (void) noexcept -> vec2t<A>&;

        template <typename B, typename... As> inline auto map (B&&, As&&...)
            -> std::enable_if_t<std::is_convertible_v<std::invoke_result_t<B, const A&, As&&...>, A>, vec2t<A>&>;


        // Constant Unary Operator
        inline auto operator + (void) const noexcept -> vec2t<A>;
        inline auto operator - (void) const noexcept -> vec2t<A>;


        // Variable Unary Operator
        inline auto operator ++ (void) noexcept -> vec2t<A>&;
        inline auto operator -- (void) noexcept -> vec2t<A>&;
        inline auto operator ++ (int)  noexcept -> vec2t<A>;
        inline auto operator -- (int)  noexcept -> vec2t<A>;


        // Constant Binary Operator
        inline auto operator + (A) const noexcept -> vec2t<A>;
        inline auto operator - (A) const noexcept -> vec2t<A>;
        inline auto operator * (A) const noexcept -> vec2t<A>;
        inline auto operator / (A) const noexcept -> vec2t<A>;
        inline auto operator % (A) const noexcept -> vec2t<A>;

        inline auto operator + (const vec2t<A>&) const noexcept -> vec2t<A>;
        inline auto operator - (const vec2t<A>&) const noexcept -> vec2t<A>;
        inline auto operator * (const vec2t<A>&) const noexcept -> vec2t<A>;
        inline auto operator / (const vec2t<A>&) const noexcept -> vec2t<A>;
        inline auto operator % (const vec2t<A>&) const noexcept -> vec2t<A>;

        inline auto operator == (A) const noexcept -> bool;
        inline auto operator != (A) const noexcept -> bool;
 
        inline auto operator == (const vec2t<A>&) const noexcept -> bool;
        inline auto operator != (const vec2t<A>&) const noexcept -> bool;
        
        inline auto operator || (const vec2t<A>&) const noexcept -> A;
        inline auto operator && (const vec2t<A>&) const noexcept -> vec2t<A>;
        

        // Variable Binary Operator
        inline auto operator += (A) noexcept -> vec2t<A>&;
        inline auto operator -= (A) noexcept -> vec2t<A>&;
        inline auto operator *= (A) noexcept -> vec2t<A>&;
        inline auto operator /= (A) noexcept -> vec2t<A>&;
        inline auto operator %= (A) noexcept -> vec2t<A>&;

        inline auto operator += (const vec2t<A>&) noexcept -> vec2t<A>&;
        inline auto operator -= (const vec2t<A>&) noexcept -> vec2t<A>&;
        inline auto operator *= (const vec2t<A>&) noexcept -> vec2t<A>&;
        inline auto operator /= (const vec2t<A>&) noexcept -> vec2t<A>&;
        inline auto operator %= (const vec2t<A>&) noexcept -> vec2t<A>&;
    
        inline auto operator = (A)                noexcept -> vec2t<A>&;
        inline auto operator = (const vec2t<A>&)           -> vec2t<A>& =default;
        inline auto operator = (vec2t<A>&&)                -> vec2t<A>& =default;


        // Cast Operator
        explicit operator std::array<A, 2>() const { return std::array<A, 2>{x, y}; }
    };


    template <typename A> inline auto operator << (std::ostream&, const vec2t<A>&) -> std::ostream&;
    template <typename A> inline auto operator >> (std::istream&, vec2t<A>&)       -> std::istream&;


    using vec2f  = vec2t<scaf>;
    using vec2d  = vec2t<scad>;
    using vec2ld = vec2t<scald>;
    
    using vec2i8  = vec2t<scai8>;
    using vec2i16 = vec2t<scai16>;
    using vec2i32 = vec2t<scai32>;
    using vec2i64 = vec2t<scai64>;
    
    using vec2u8  = vec2t<scau8>;
    using vec2u16 = vec2t<scau16>;
    using vec2u32 = vec2t<scau32>;
    using vec2u64 = vec2t<scau64>;
    
    using vec2  = vec2t<sca>;
    using vec2i = vec2t<scai>;
    using vec2u = vec2t<scau>;
}

#include "vec2.inl"

#endif
