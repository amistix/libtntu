#pragma once
#include <string>
#include "tntu/http/http_client.h"

namespace tntu {

    struct token {
        std::string name;
        std::string password;
    };

    class api {
    public:
        api(token t);
        ~api();

    private:
        const token token_;
        http_client http_client_;

        int login();
        int logout();
    };
}
