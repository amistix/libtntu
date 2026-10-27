#pragma once
#include <string>
#include <map>

namespace tntu {
    using http_header = std::map<std::string, std::string>;

    struct http_response {
        int status_code;
        std::string body;
        http_header header;
    };

}
