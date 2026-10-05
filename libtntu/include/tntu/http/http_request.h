#pragma once
#include <string>

namespace tntu {
    enum class http_method {
        get,
        post,
        put,
        patch,
        del
    };

    struct http_request {
        http_method method;
        std::string path;

        std::string body;
    };

}
