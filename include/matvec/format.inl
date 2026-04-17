#ifndef MATVEC_FORMAT_INL
#define MATVEC_FORMAT_INL

namespace mv::format{


    // Construnctor
    Printer::Printer (const std::string& format_, size_t _buffer_size)
        : _format      (format_)
        , _buffer      (_buffer_size)
        , _map         ( )
    {
        std::string buf;
        bool enable_push_back = false;
        for(size_t a = 0; a < _format.size(); ++a)
        {
            if(_format[a] == '{')
            {
                if(enable_push_back)
                {
                    std::cerr << "Format Error (1)" << std::endl;
                    std::exit(EXIT_FAILURE); 
                }
                if      (a == 0)               enable_push_back = true;
                else if (_format[a-1] != '\\') enable_push_back = true;
            }
            else if (_format[a] == '}')
            {
                if (_format[a-1] != '\\')
                { 
                    if(not enable_push_back)
                    {
                        std::cerr << "Format Error (2)" << std::endl;
                        std::exit(EXIT_FAILURE);
                    }
                    
                    KeyValue kv;
                    size_t pos = buf.find(':');
                    if (pos != std::string::npos)
                    {
                        kv.key    = std::string("{") + buf + std::string("}");
                        kv.name   = buf.substr(0, pos);
                        kv.format = buf.substr(pos + 1); 
                    }
                    else
                    {
                        kv.key    = std::string("{") + buf + std::string("}");
                        kv.name   = buf;
                    }
                    _map[kv.key] = kv;
                    buf.resize(0);
                    enable_push_back = false;
                }
            }
            else
            {
                if (enable_push_back) buf.push_back(_format[a]);
            }
        }

        if (enable_push_back){
            std::cerr << "Format Error (3)" << std::endl;
            std::exit(EXIT_FAILURE); 
        }

        return;
    }

   
    // Constant Function
    void Printer::print (std::ostream& os_) const
    {
        std::string target = _format;
        for(const std::pair<std::string, KeyValue>& skv : _map){
            
            if (not skv.second.key.empty())
            {
                size_t pos = 0;
                while ((pos = target.find(skv.first, pos)) != std::string::npos){
                    target.replace(pos, skv.first.length(), skv.second.value);
                    pos += skv.second.value.length();
                }
            }
        }
        {
            std::string from = "\\{";
            std::string to   = "{";
            size_t pos = 0;
            while ((pos = target.find(from, pos)) != std::string::npos){
                target.replace(pos, from.length(), to);
                pos += to.length();
            }
        }
        {
            std::string from = "\\}";
            std::string to   = "}";
            size_t pos = 0;
            while ((pos = target.find(from, pos)) != std::string::npos){
                target.replace(pos, from.length(), to);
                pos += to.length();
            }
        }

        os_ << target;

        return;
    }


    // Variable Function    
    template <scalar_type A> auto Printer::set_value (const std::string& str_, A a_)
        -> size_t
    {
        size_t count = 0;
        for (const std::pair<std::string, KeyValue>& skv : _map)
        {
            if (skv.second.name == str_)
            {
                if (skv.second.format.empty()) std::snprintf(_buffer.data(), _buffer.size(), base_print_format<A>().c_str(), a_);
                else                           std::snprintf(_buffer.data(), _buffer.size(), skv.second.format.c_str(), a_);
                _map[skv.first].value = std::string(_buffer.data(), std::strlen(_buffer.data()));
                ++count;
            }
        }
        return count;
    }
    


    // Constructor
    Scanner::Scanner (const std::string& format_)
        : _format     (format_)
        , _map        ( )
    {
        std::string buf;
        bool enable_push_back = false;
        for(size_t a = 0; a < _format.size(); ++a)
        {
            if(_format[a] == '{')
            {
                if(enable_push_back)
                {
                    std::cerr << "Format Error (1)" << std::endl;
                    std::exit(EXIT_FAILURE); 
                }
                if      (a == 0)               enable_push_back = true;
                else if (_format[a-1] != '\\') enable_push_back = true;
            }
            else if (_format[a] == '}')
            {
                if (_format[a-1] != '\\')
                { 
                    if(not enable_push_back)
                    {
                        std::cerr << "Format Error (2)" << std::endl;
                        std::exit(EXIT_FAILURE);
                    }

                    KeyValue kv;
                    size_t pos = buf.find(':');
                    if (pos != std::string::npos)
                    {
                        kv.key    = std::string("{") + buf + std::string("}");
                        kv.name   = buf.substr(0, pos);
                        kv.format = buf.substr(pos + 1); 
                    }
                    else
                    {
                        kv.key    = std::string("{") + buf + std::string("}");
                        kv.name   = buf;
                    }
                    _map[kv.key] = kv;
                    buf.resize(0);
                    enable_push_back = false;
                }
            }
            else
            {
                if (enable_push_back) buf.push_back(_format[a]);
            }
        }

        if (enable_push_back)
        {
            std::cerr << "Format Error (3)" << std::endl;
            std::exit(EXIT_FAILURE); 
        }

        return;
    }


    // Constant Function
    template <scalar_type A> auto Scanner::get_value (const std::string& str_, A& a_) const
        -> size_t
    {
        size_t count = 0;
        for (const std::pair<std::string, KeyValue>& skv : _map)
        {
            if (skv.second.name == str_)
            {
                std::sscanf(skv.second.value.c_str(), skv.second.format.c_str(), &a_);
                ++count;
            }
        }
        return count;
    }


    // Variable Function
    void Scanner::scan (std::istream& is_)
    {
        std::string compare;
        std::stringstream ss;  ss << _format;
        std::string str;
        while(ss >> str) compare += str;
        
        std::string target;
        is_ >> target;

        size_t t_pos = 0;
        size_t c_pos = 0;
        while (c_pos < compare.length())
        {
            if (t_pos >= target.length())
            {
                std::string str;
                is_ >> str;
                target += str;
                continue;
            }
            
            char c_cur = compare[c_pos];
            
            if (c_cur == '\\')
            {
                if (c_pos + 1 < compare.length())
                {
                    if (compare[c_pos + 1] == '{')
                    {
                        char t_cur = target[t_pos];
                        if (t_cur == '{')
                        {
                            ++t_pos;
                            c_pos += 2;
                            continue;
                        }
                        else
                        {
                            std::cerr << "Scan Error (2)" << std::endl;
                            std::exit(EXIT_FAILURE);
                        }
                    }
                    if (compare[c_pos + 1] == '}')
                    {
                        char t_cur = target[t_pos];
                        if (t_cur == '}')
                        {
                            ++t_pos;
                            c_pos += 2;
                            continue;
                        }
                        else
                        {
                            std::cerr << "Scan Error (3)" << std::endl;
                            std::exit(EXIT_FAILURE);
                        }
                    }
                    
                    if (c_cur == target[t_pos])
                    {
                        ++c_pos;
                        ++t_pos;
                        continue;
                    }
                }
            }
            else if(c_cur == '{')
            {
                size_t seek_pos = c_pos;
                std::string c_buf;
                while (true)
                {
                    if (seek_pos >= compare.length())
                    {
                        std::cerr << "Scan Error (4)" << std::endl;
                        std::exit(EXIT_FAILURE);
                    }
                    else if (compare[seek_pos] == '}')
                    {
                        c_buf += compare[seek_pos];
     
                        KeyValue& kv = _map.at(c_buf);

                        mv::any a;
                        int width;
                        std::sscanf(target.c_str() + t_pos, (kv.format + "%n").c_str(), &a, &width);
                        kv.value = target.substr(t_pos, width); 
                        
                        t_pos += width;
                        c_pos = seek_pos + 1;

                        break;
                    }
                    else
                    {
                        c_buf += compare[seek_pos] ;
                    }
                    ++seek_pos;
                }
                continue;
            }
            else if(c_cur == '}')
            {
                std::cerr << "Scan Error (5)" << std::endl;
                std::exit(EXIT_FAILURE);
            }
            else
            {
                if (c_cur == target[t_pos])
                {
                    ++c_pos;
                    ++t_pos;
                    continue;
                }              
                else
                {
                    std::cerr << "Scan Error (6)" << std::endl;
                    std::exit(EXIT_FAILURE);
                }
            }
        }

        return;
    }
} 

#endif
