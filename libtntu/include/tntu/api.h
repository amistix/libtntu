#pragma once
#include <string>
#include "tntu/http/http_client.h"

namespace tntu {
    struct credentials {
        std::string name;
        std::string password;
    };

    class api {
    public:
        api(credentials cr);
        ~api();

        int login();
        int logout();
    private:
        const credentials credentials_;
        http_client http_client_{"https://dl.tntu.edu.ua"};
    };
}
