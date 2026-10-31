#pragma once
#include "../../src/auth.h"
#include "credentials.h"
#include "../../src/http_client.h"

namespace tntu {
    class api {
    public:
        explicit api(credentials cr);
        ~api();

        int login();
        int logout();

    private:
        http_client http_client_{"https://dl.tntu.edu.ua"};
        auth auth_api_;
    };
} // namespace tntu
