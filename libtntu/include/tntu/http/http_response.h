#pragma once
#include <string>

namespace tntu {

    struct http_response {
        int status_code;
        std::string body;
    };

}
