#ifndef MATVEC_FORMAT_HPP
#define MATVEC_FORMAT_HPP

#include <unordered_map>
#include <iostream>
#include <sstream>
#include <vector>
#include <cstring>

#include "matvec/forward.hpp"

namespace mv::format{

    struct KeyValue
    {        
        std::string key    = "";
        std::string name   = "";
        std::string format = "";
        std::string value  = "";
    };

 
    class Printer
    {    
        private:
        std::string                               _format;
        std::vector<char>                         _buffer;
        std::unordered_map<std::string, KeyValue> _map;

        public:
        // Construnctor
        inline Printer (const std::string&, size_t = 256);

        // Constant Accessor
        auto buffer_size (void) const -> size_t { return _buffer.size(); }

        // Constant Function
        inline void print (std::ostream&) const;
       
        // Variable Function
        template <scalar_type A> inline auto set_value (const std::string&, A) -> size_t;
    };


    class Scanner
    {
        private:
        std::string                               _format;
        std::unordered_map<std::string, KeyValue> _map;

        public:
        // Construnctor
        inline Scanner (const std::string&);

        // Constant Function
        template <scalar_type A> inline auto get_value (const std::string&, A&) const -> size_t;

        // Variable Function
        inline void scan (std::istream&);
    };


    template <scalar_type A> auto base_print_format         (void) -> std::string =delete;
    template <>              auto base_print_format<scaf>   (void) -> std::string { return "%f"; }
    template <>              auto base_print_format<scad>   (void) -> std::string { return "%f"; }
    template <>              auto base_print_format<scald>  (void) -> std::string { return "%Lf"; }
    template <>              auto base_print_format<scai8>  (void) -> std::string { return "%" PRId8; }
    template <>              auto base_print_format<scai16> (void) -> std::string { return "%" PRId16; }
    template <>              auto base_print_format<scai32> (void) -> std::string { return "%" PRId32; }
    template <>              auto base_print_format<scai64> (void) -> std::string { return "%" PRId64; }
    template <>              auto base_print_format<scau8>  (void) -> std::string { return "%" PRIu8; }
    template <>              auto base_print_format<scau16> (void) -> std::string { return "%" PRIu16; }
    template <>              auto base_print_format<scau32> (void) -> std::string { return "%" PRIu32; }
    template <>              auto base_print_format<scau64> (void) -> std::string { return "%" PRIu64; }

    template <scalar_type A> auto base_scan_format         (void) -> std::string =delete;
    template <>              auto base_scan_format<scaf>   (void) -> std::string { return "%f"; }
    template <>              auto base_scan_format<scad>   (void) -> std::string { return "%lf"; }
    template <>              auto base_scan_format<scald>  (void) -> std::string { return "%Lf"; }
    template <>              auto base_scan_format<scai8>  (void) -> std::string { return "%" SCNd8; }
    template <>              auto base_scan_format<scai16> (void) -> std::string { return "%" SCNd16; }
    template <>              auto base_scan_format<scai32> (void) -> std::string { return "%" SCNd32; }
    template <>              auto base_scan_format<scai64> (void) -> std::string { return "%" SCNd64; }
    template <>              auto base_scan_format<scau8>  (void) -> std::string { return "%" SCNu8; }
    template <>              auto base_scan_format<scau16> (void) -> std::string { return "%" SCNu16; }
    template <>              auto base_scan_format<scau32> (void) -> std::string { return "%" SCNu32; }
    template <>              auto base_scan_format<scau64> (void) -> std::string { return "%" SCNu64; }
} 

#include "matvec/format.inl"

#endif
