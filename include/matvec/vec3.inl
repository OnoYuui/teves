#ifndef MATVEC_VEC3_INL
#define MATVEC_VEC3_INL

namespace mv{

    template <typename A> const format::Printer vec3t<A>::default_printer("{x} {y} {z}"s);
    template <typename A> const format::Scanner vec3t<A>::default_scanner(
        "{x:"s + format::base_scan_format<A>() + "}"s + " "s +
        "{y:"s + format::base_scan_format<A>() + "}"s + " "s +
        "{z:"s + format::base_scan_format<A>() + "}"s
    );

    template <typename A> format::Printer vec3t<A>::printer(default_printer);
    template <typename A> format::Scanner vec3t<A>::scanner(default_scanner);
    template <typename A> bool            vec3t<A>::enable_formatted_stream = false;

    // Constructor
    template <typename A>
    vec3t<A>::vec3t (void) noexcept
        : x { }
        , y { }
        , z { }
    {
        return;
    }


    template <typename A>
    vec3t<A>::vec3t (A s_) noexcept
        : x {s_}
        , y {s_}
        , z {s_}
    {
        return;
    }


    template <typename A>
    vec3t<A>::vec3t (A x_, A y_, A z_) noexcept
        : x {x_}
        , y {y_}
        , z {z_}
    {
        return;
    }


    template <typename A>
    vec3t<A>::vec3t (const vec2t<A>& v_, A a_) noexcept
        : x {v_.x}
        , y {v_.y}
        , z {a_}
    {
        return;
    }


    template <typename A>
    vec3t<A>::vec3t (A a_, const vec2t<A>& v_) noexcept
        : x {a_}
        , y {v_.x}
        , z {v_.y}
    {
        return;
    }


    template <typename A>
    vec3t<A>::vec3t (const std::array<A, 3>& ar_) noexcept
        : x {ar_[0]}
        , y {ar_[1]}
        , z {ar_[2]}
    {
        return;
    }


    template <typename A> template <typename B>
    vec3t<A>::vec3t (const vec3t<B>& v_) noexcept
        : x {static_cast<A>(v_.x)}
        , y {static_cast<A>(v_.y)}
        , z {static_cast<A>(v_.z)}
    {
        return;
    }


   
    // Writer
    template <typename A>
    void vec3t<A>::print (std::ostream& os_, format::Printer& printer_) const
    {
        printer_.set_value<A>("x", x);
        printer_.set_value<A>("y", y);
        printer_.set_value<A>("z", z);
        
        printer_.print(os_);
       
        return;
    }


    template <typename A>
    void vec3t<A>::write (std::ostream& os_) const
    {
        os_.write(reinterpret_cast<const char*>(&x), sizeof x);
        os_.write(reinterpret_cast<const char*>(&y), sizeof y);
        os_.write(reinterpret_cast<const char*>(&z), sizeof z);
        
        return;
    }


    
    // Reader
    template <typename A>
    void vec3t<A>::scan (std::istream& is_, format::Scanner& scanner_)
    {
        scanner_.scan(is_);

        scanner_.get_value<A>("x", x);
        scanner_.get_value<A>("y", y);
        scanner_.get_value<A>("z", z);
        
        return;
    }


    template <typename A>
    void vec3t<A>::read (std::istream& is_)
    {
        is_.read(reinterpret_cast<char*>(&x), sizeof x);
        is_.read(reinterpret_cast<char*>(&y), sizeof y);
        is_.read(reinterpret_cast<char*>(&z), sizeof z);
        
        return;
    }



    // Constant Function
    template <typename A>
    auto vec3t<A>::norm (void) const noexcept
        -> A
    {
        return std::sqrt(x * x + y * y + z * z);
    }


    template <typename A>
    auto vec3t<A>::norm (sca s_) const noexcept
        -> A
    {
        double sum = std::pow(std::abs(x), s_)
            + std::pow(std::abs(y), s_)
            + std::pow(std::abs(z), s_);
        return std::pow(sum, 1.0 / s_);
    }


    template <typename A>
    auto vec3t<A>::det (void) const noexcept
        -> A
    {
        return x * x + y * y + z * z;
    }


    template <typename A>
    auto vec3t<A>::negate (void) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(-x, -y, -z);
    }


    template <typename A>
    auto vec3t<A>::reciprocal (void) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(1.0 / x, 1.0 / y, 1.0 / z);
    }


    template <typename A>
    auto vec3t<A>::xy (void) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(x, y);
    }

 
    template <typename A>
    auto vec3t<A>::yz (void) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(y, z);
    }


    template <typename A>
    auto vec3t<A>::zx (void) const noexcept
        -> vec2t<A>
    {
        return vec2t<A>(z, x);
    }


    template <typename A>
    auto vec3t<A>::xzy (void) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(x, z, y);
    }


    template <typename A>
    auto vec3t<A>::yxz (void) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(y, x, z);
    }


    template <typename A>
    auto vec3t<A>::yzx (void) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(y, z, x);
    }


    template <typename A>
    auto vec3t<A>::zxy (void) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(z, x, y);
    }


    template <typename A>
    auto vec3t<A>::zyx (void) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(z, y, x);
    }


    template <typename A>
    auto vec3t<A>::dot (const vec3t<A>& v_) const noexcept
        -> A
    {
        return x * v_.x + y * v_.y + z * v_.z;
    }

 
    template <typename A>
    auto vec3t<A>::outer (const vec3t<A>& v_) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>{
            y * v_.z - z * v_.y,
            z * v_.x - x * v_.z,
            x * v_.y - y * v_.x,
        };
    }

    
    template <typename A> template <typename B, typename... As>
    auto vec3t<A>::image (B&& b_, As&&... as_) const
        -> std::enable_if_t<std::is_convertible_v<std::invoke_result_t<B, const A&, As&&...>, A>, vec3t<A>>
    {
        return vec3t<A>{
            std::invoke(b_, x, std::forward<As>(as_)...),
            std::invoke(b_, y, std::forward<As>(as_)...),
            std::invoke(b_, z, std::forward<As>(as_)...)
        };
    }

    

    // Variable Function
    template <typename A>
    auto vec3t<A>::normalize (void) noexcept
        -> vec3t<A>&
    {
        A a = norm();
        
        x /= a;
        y /= a;
        z /= a;

        return *this;
    }


    template <typename A>
    auto vec3t<A>::zeros (void) noexcept
        -> vec3t<A>&
    {
        x = static_cast<A>(0);
        y = static_cast<A>(0);
        z = static_cast<A>(0);

        return *this;
    }


    template <typename A>
    auto vec3t<A>::ones (void) noexcept
        -> vec3t<A>&
    {
        x = static_cast<A>(1);
        y = static_cast<A>(1);
        z = static_cast<A>(1);

        return *this;
    }


    template <typename A> template <typename B, typename... As>
    auto vec3t<A>::map (B&& b_, As&&... as_)
        -> std::enable_if_t<std::is_convertible_v<std::invoke_result_t<B, const A&, As&&...>, A>, vec3t<A>&>
    {
        x = std::invoke(b_, x, std::forward<As>(as_)...);
        y = std::invoke(b_, y, std::forward<As>(as_)...);
        z = std::invoke(b_, z, std::forward<As>(as_)...);
        
        return *this;
    }



    // Constant Unary Operator
    template <typename A>
    auto vec3t<A>::operator + (void) const noexcept
        -> vec3t<A>
    {
        return mv::vec3t<A>(x, y, z);
    }


    template <typename A>
    auto vec3t<A>::operator - (void) const noexcept
        -> vec3t<A>
    {
        return mv::vec3t<A>(-x, -y, -z);
    }



    // Variable Unary Operator
    template <typename A>
    auto vec3t<A>::operator ++ (void) noexcept
        -> vec3t<A>&
    {
        x += static_cast<A>(1);
        y += static_cast<A>(1);
        z += static_cast<A>(1);

        return *this;
    }


    template <typename A>
    auto vec3t<A>::operator -- (void) noexcept
        -> vec3t<A>&
    {
        x -= static_cast<A>(1);
        y -= static_cast<A>(1);
        z -= static_cast<A>(1);

        return *this;
    }


    template <typename A>
    auto vec3t<A>::operator ++ (int) noexcept
        -> vec3t<A>
    {
        vec3t<A> v = *this;

        x += static_cast<A>(1);
        y += static_cast<A>(1);
        z += static_cast<A>(1);

        return v;
    }


    template <typename A>
    auto vec3t<A>::operator -- (int) noexcept
        -> vec3t<A>
    {
        vec3t<A> v = *this;

        x -= static_cast<A>(1);
        y -= static_cast<A>(1);
        z -= static_cast<A>(1);

        return v;
    }


    
    // Constant Binary Operator
    template <typename A>
    auto vec3t<A>::operator + (A a_) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(x + a_, y + a_, z + a_);
    }


    template <typename A>
    auto vec3t<A>::operator - (A a_) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(x - a_, y - a_, z - a_);
    }


    template <typename A>
    auto vec3t<A>::operator * (A a_) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(x * a_, y * a_, z * a_);
    }


    template <typename A>
    auto vec3t<A>::operator / (A a_) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(x / a_, y / a_, z / a_);
    }


    template <typename A>
    auto vec3t<A>::operator % (A a_) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(mod(x, a_), mod(y, a_), mod(z, a_));
    }


    template <typename A>
    auto vec3t<A>::operator + (const vec3t<A>& v_) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(x + v_.x, y + v_.y, z + v_.z);
    }


    template <typename A>
    auto vec3t<A>::operator - (const vec3t<A>& v_) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(x - v_.x, y - v_.y, z - v_.z);
    }


    template <typename A>
    auto vec3t<A>::operator * (const vec3t<A>& v_) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(x * v_.x, y * v_.y, z * v_.z);
    }


    template <typename A>
    auto vec3t<A>::operator / (const vec3t<A>& v_) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(x / v_.x, y / v_.y, z / v_.z);
    }


    template <typename A>
    auto vec3t<A>::operator % (const vec3t<A>& v_) const noexcept
        -> vec3t<A>
    {
        return vec3t<A>(mod(x, v_.x), mod(y, v_.y), mod(z, v_.z));
    }


    template <typename A>
    auto vec3t<A>::operator == (A a_) const noexcept
        -> bool
    {
        return (x == a_ and y == a_ and z == a_);
    }
 

    template <typename A>
    auto vec3t<A>::operator != (A a_) const noexcept
        -> bool
    {
        return (x != a_ or y != a_ or z != a_);
    }


    template <typename A>
    auto vec3t<A>::operator == (const vec3t<A>& v_) const noexcept
        -> bool
    {
        return (x == v_.x and y == v_.y and z == v_.z);
    }
 

    template <typename A>
    auto vec3t<A>::operator != (const vec3t<A>& v_) const noexcept
        -> bool
    {
        return (x != v_.x or y != v_.y or z != v_.z);
    }


    template <typename A>
    auto vec3t<A>::operator || (const vec3t<A>& v_) const noexcept
        -> A
    {
        return this-> dot(v_);
    }


    template <typename A>
    auto vec3t<A>::operator && (const vec3t<A>& v_) const noexcept
        -> vec3t<A>
    {
        return this-> outer(v_);
    }

    

    // Variable Binary Operator
    template <typename A>
    auto vec3t<A>::operator += (A a_) noexcept
        -> vec3t<A>&
    {
        x += a_;
        y += a_;
        z += a_;
        return *this;
    }


    template <typename A>
    auto vec3t<A>::operator -= (A a_) noexcept
        -> vec3t<A>&
    {
        x -= a_;
        y -= a_;
        z -= a_;
        return *this;
    }


    template <typename A>
    auto vec3t<A>::operator *= (A a_) noexcept
        -> vec3t<A>&
    {
        x *= a_;
        y *= a_;
        z *= a_;
        return *this;
    }


    template <typename A>
    auto vec3t<A>::operator /= (A a_) noexcept
        -> vec3t<A>&
    {
        x /= a_;
        y /= a_;
        z /= a_;
        return *this;
    }


    template <typename A>
    auto vec3t<A>::operator %= (A a_) noexcept
        -> vec3t<A>&
    {
        x = mod(x, a_);
        y = mod(y, a_);
        z = mod(z, a_);
        return *this;
    }


    template <typename A>
    auto vec3t<A>::operator += (const vec3t<A>& v_) noexcept
        -> vec3t<A>&
    {
        x += v_.x;
        y += v_.y;
        z += v_.z;
        return *this;
    }


    template <typename A>
    auto vec3t<A>::operator -= (const vec3t<A>& v_) noexcept
        -> vec3t<A>&
    {
        x -= v_.x;
        y -= v_.y;
        z -= v_.z;
        return *this;
    }


    template <typename A>
    auto vec3t<A>::operator *= (const vec3t<A>& v_) noexcept
        -> vec3t<A>&
    {
        x *= v_.x;
        y *= v_.y;
        z *= v_.z;
        return *this;
    }


    template <typename A>
    auto vec3t<A>::operator /= (const vec3t<A>& v_) noexcept
        -> vec3t<A>&
    {
        x /= v_.x;
        y /= v_.y;
        z /= v_.z;
        return *this;
    }


    template <typename A>
    auto vec3t<A>::operator %= (const vec3t<A>& v_) noexcept
        -> vec3t<A>&
    {
        x = mod(x, v_.x);
        y = mod(y, v_.y);
        z = mod(z, v_.z);
        return *this;
    }


    
    
    template <typename A> inline auto operator << (std::ostream& os_, const vec3t<A>& v_)
        -> std::ostream&
    {
        if (vec3t<A>::enable_formatted_stream) v_.print(os_);
        else                                   os_ << v_.x << ' ' << v_.y << ' ' << v_.z;
        
        return os_;
    }

 
    template <typename A> inline auto operator >> (std::istream& is_, vec3t<A>& v_)
        -> std::istream&
    {
        if (vec3t<A>::enable_formatted_stream) v_.scan(is_);
        else                                   is_ >> v_.x >> v_.y >> v_.z;
 
        return is_;
    }
}

#endif
