#ifndef MATVEC_VEC2_INL
#define MATVEC_VEC2_INL

namespace mv{

    template <typename A> const format::Printer vec2t<A>::default_printer("{x} {y}"s);
    template <typename A> const format::Scanner vec2t<A>::default_scanner(
        "{x:"s + format::base_scan_format<A>() + "}"s + " "s +
        "{y:"s + format::base_scan_format<A>() + "}"s
    );

    template <typename A> format::Printer vec2t<A>::printer(default_printer);
    template <typename A> format::Scanner vec2t<A>::scanner(default_scanner);
    template <typename A> bool            vec2t<A>::enable_formatted_stream = false;

    // Constructor
    template <typename A>
    vec2t<A>::vec2t (void) noexcept
        : x { }
        , y { }
    {
        return;
    }


    template <typename A>
    vec2t<A>::vec2t (A s_) noexcept
        : x {s_}
        , y {s_}
    {
        return;
    }


    template <typename A>
    vec2t<A>::vec2t (A x_, A y_) noexcept
        : x {x_}
        , y {y_}
    {
        return;
    }


    template <typename A>
    vec2t<A>::vec2t (const std::array<A, 2>& ar_) noexcept
        : x {ar_[0]}
        , y {ar_[1]}
    {
        return;
    }


    template <typename A> template <typename B>
    vec2t<A>::vec2t (const vec2t<B>& v_) noexcept
        : x {static_cast<A>(v_.x)}
        , y {static_cast<A>(v_.y)}
    {
        return;
    }

  

    // Writer
    template <typename A>
    void vec2t<A>::print (std::ostream& os_, format::Printer& printer_) const
    {
        printer_.set_value<A>("x", x);
        printer_.set_value<A>("y", y);
        
        printer_.print(os_);
       
        return;
    }


    template <typename A>
    void vec2t<A>::write (std::ostream& os_) const
    {
        os_.write(reinterpret_cast<const char*>(&x), sizeof x);
        os_.write(reinterpret_cast<const char*>(&y), sizeof y);
        
        return;
    }


    
    // Reader
    template <typename A>
    void vec2t<A>::scan (std::istream& is_, format::Scanner& scanner_)
    {
        scanner_.scan(is_);

        scanner_.get_value<A>("x", x);
        scanner_.get_value<A>("y", y);
        
        return;
    }


    template <typename A>
    void vec2t<A>::read (std::istream& is_)
    {
        is_.read(reinterpret_cast<char*>(&x), sizeof x);
        is_.read(reinterpret_cast<char*>(&y), sizeof y);
        
        return;
    }



    // Constant Function
    template <typename A>
    auto vec2t<A>::norm (void) const noexcept
        -> A
    {
        return std::sqrt(x * x + y * y);
    }


    template <typename A>
    auto vec2t<A>::norm (sca s_) const noexcept
        -> A
    {
        double sum = std::pow(std::abs(x), s_) + std::pow(std::abs(y), s_);
        return std::pow(sum, 1.0 / s_);
    }


    template <typename A>
    auto vec2t<A>::det (void) const noexcept
        -> A
    {
        return x * x + y * y;
    }


    template <typename A>
    auto vec2t<A>::negate (void) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(-x, -y);
    }


    template <typename A>
    auto vec2t<A>::reciprocal (void) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(1.0 / x, 1.0 / y);
    }


    template <typename A>
    auto vec2t<A>::yx (void) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(y, x);
    }

 
    template <typename A>
    auto vec2t<A>::dot (const vec2t<A>& v_) const noexcept
        -> A
    {
        return x * v_.x + y * v_.y;
    }

 
    template <typename A>
    auto vec2t<A>::outer (const vec2t<A>& v_) const noexcept
        -> A
    {
        return x * v_.y - y * v_.x;
    }

    
    template <typename A> template <typename B, typename... As>
    auto vec2t<A>::image (B&& b_, As&&... as_) const
        -> std::enable_if_t<std::is_convertible_v<std::invoke_result_t<B, const A&, As&&...>, A>, vec2t<A>>
    {
        return vec2t<A>{
            std::invoke(b_, x, std::forward<As>(as_)...),
            std::invoke(b_, y, std::forward<As>(as_)...)
        };
    }

    

    // Variable Function
    template <typename A>
    auto vec2t<A>::normalize (void) noexcept
        -> vec2t<A>&
    {
        A a = norm();
        
        x /= a;
        y /= a;

        return *this;
    }


    template <typename A>
    auto vec2t<A>::zeros (void) noexcept
        -> vec2t<A>&
    {
        x = static_cast<A>(0);
        y = static_cast<A>(0);

        return *this;
    }


    template <typename A>
    auto vec2t<A>::ones (void) noexcept
        -> vec2t<A>&
    {
        x = static_cast<A>(1);
        y = static_cast<A>(1);

        return *this;
    }


    template <typename A> template <typename B, typename... As>
    auto vec2t<A>::map (B&& b_, As&&... as_)
        -> std::enable_if_t<std::is_convertible_v<std::invoke_result_t<B, const A&, As&&...>, A>, vec2t<A>&>
    {
        x = std::invoke(b_, x, std::forward<As>(as_)...);
        y = std::invoke(b_, y, std::forward<As>(as_)...);
        
        return *this;
    }



    // Constant Unary Operator
    template <typename A>
    auto vec2t<A>::operator + (void) const noexcept
        -> vec2t<A>
    {
        return mv::vec2t<A>(x, y);
    }


    template <typename A>
    auto vec2t<A>::operator - (void) const noexcept
        -> vec2t<A>
    {
        return mv::vec2t<A>(-x, -y);
    }



    // Variable Unary Operator
    template <typename A>
    auto vec2t<A>::operator ++ (void) noexcept
        -> vec2t<A>&
    {
        x += static_cast<A>(1);
        y += static_cast<A>(1);

        return *this;
    }


    template <typename A>
    auto vec2t<A>::operator -- (void) noexcept
        -> vec2t<A>&
    {
        x -= static_cast<A>(1);
        y -= static_cast<A>(1);

        return *this;
    }


    template <typename A>
    auto vec2t<A>::operator ++ (int) noexcept
        -> vec2t<A>
    {
        vec2t<A> v = *this;

        x += static_cast<A>(1);
        y += static_cast<A>(1);

        return v;
    }


    template <typename A>
    auto vec2t<A>::operator -- (int) noexcept
        -> vec2t<A>
    {
        vec2t<A> v = *this;

        x -= static_cast<A>(1);
        y -= static_cast<A>(1);

        return v;
    }


    
    // Constant Binary Operator
    template <typename A>
    auto vec2t<A>::operator + (A a_) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(x + a_, y + a_);
    }


    template <typename A>
    auto vec2t<A>::operator - (A a_) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(x - a_, y - a_);
    }


    template <typename A>
    auto vec2t<A>::operator * (A a_) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(x * a_, y * a_);
    }


    template <typename A>
    auto vec2t<A>::operator / (A a_) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(x / a_, y / a_);
    }


    template <typename A>
    auto vec2t<A>::operator % (A a_) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(mod(x, a_), mod(y, a_));
    }


    template <typename A>
    auto vec2t<A>::operator + (const vec2t<A>& v_) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(x + v_.x, y + v_.y);
    }


    template <typename A>
    auto vec2t<A>::operator - (const vec2t<A>& v_) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(x - v_.x, y - v_.y);
    }


    template <typename A>
    auto vec2t<A>::operator * (const vec2t<A>& v_) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(x * v_.x, y * v_.y);
    }


    template <typename A>
    auto vec2t<A>::operator / (const vec2t<A>& v_) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(x / v_.x, y / v_.y);
    }


    template <typename A>
    auto vec2t<A>::operator % (const vec2t<A>& v_) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(mod(x, v_.x), mod(y, v_.y));
    }


    template <typename A>
    auto vec2t<A>::operator == (A a_) const noexcept
        -> bool
    {
        return (x == a_ and y == a_);
    }
 

    template <typename A>
    auto vec2t<A>::operator != (A a_) const noexcept
        -> bool
    {
        return (x != a_ or y != a_);
    }


    template <typename A>
    auto vec2t<A>::operator == (const vec2t<A>& v_) const noexcept
        -> bool
    {
        return (x == v_.x and y == v_.y);
    }
 

    template <typename A>
    auto vec2t<A>::operator != (const vec2t<A>& v_) const noexcept
        -> bool
    {
        return (x != v_.x or y != v_.y);
    }


    template <typename A>
    auto vec2t<A>::operator || (const vec2t<A>& v_) const noexcept
        -> A
    {
        return this-> dot(v_);
    }


    template <typename A>
    auto vec2t<A>::operator && (const vec2t<A>& v_) const noexcept
        -> vec2t<A>
    {
        return this-> outer(v_);
    }

    

    // Variable Binary Operator
    template <typename A>
    auto vec2t<A>::operator += (A a_) noexcept
        -> vec2t<A>&
    {
        x += a_;
        y += a_;
        return *this;
    }


    template <typename A>
    auto vec2t<A>::operator -= (A a_) noexcept
        -> vec2t<A>&
    {
        x -= a_;
        y -= a_;

        return *this;
    }


    template <typename A>
    auto vec2t<A>::operator *= (A a_) noexcept
        -> vec2t<A>&
    {
        x *= a_;
        y *= a_;

        return *this;
    }


    template <typename A>
    auto vec2t<A>::operator /= (A a_) noexcept
        -> vec2t<A>&
    {
        x /= a_;
        y /= a_;

        return *this;
    }


    template <typename A>
    auto vec2t<A>::operator %= (A a_) noexcept
        -> vec2t<A>&
    {
        x = mod(x, a_);
        y = mod(y, a_);

        return *this;
    }


    template <typename A>
    auto vec2t<A>::operator += (const vec2t<A>& v_) noexcept
        -> vec2t<A>&
    {
        x += v_.x;
        y += v_.y;

        return *this;
    }


    template <typename A>
    auto vec2t<A>::operator -= (const vec2t<A>& v_) noexcept
        -> vec2t<A>&
    {
        x -= v_.x;
        y -= v_.y;
        
        return *this;
    }


    template <typename A>
    auto vec2t<A>::operator *= (const vec2t<A>& v_) noexcept
        -> vec2t<A>&
    {
        x *= v_.x;
        y *= v_.y;
        
        return *this;
    }


    template <typename A>
    auto vec2t<A>::operator /= (const vec2t<A>& v_) noexcept
        -> vec2t<A>&
    {
        x /= v_.x;
        y /= v_.y;
        
        return *this;
    }


    template <typename A>
    auto vec2t<A>::operator %= (const vec2t<A>& v_) noexcept
        -> vec2t<A>&
    {
        x = mod(x, v_.x);
        y = mod(y, v_.y);
        
        return *this;
    }


    
    
    template <typename A> inline auto operator << (std::ostream& os_, const vec2t<A>& v_)
        -> std::ostream&
    {
        if (vec2t<A>::enable_formatted_stream) v_.print(os_);
        else                                   os_ << v_.x << ' ' << v_.y;
        
        return os_;
    }

 
    template <typename A> inline auto operator >> (std::istream& is_, vec2t<A>& v_)
        -> std::istream&
    {
        if (vec2t<A>::enable_formatted_stream) v_.scan(is_);
        else                                   is_ >> v_.x >> v_.y;
 
        return is_;
    }
}

#endif
