#pragma once
#include <string>
#include <utility>
#include <vector>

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

        std::vector<std::pair<std::string, std::string>> form;
    };

}
