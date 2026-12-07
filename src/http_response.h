#pragma once
#include <map>
#include <string>

namespace tntu {
    struct case_insensitive_compare {
        bool operator()(const std::string& a, const std::string& b) const noexcept;
    };
    using http_header = std::map<std::string, std::string, case_insensitive_compare>;

    struct http_response {
        int status_code;
        std::string body;
        http_header header;
    };

} // namespace tntu
