#pragma once
#include "http/http_client.h"
#include "auth.h"
#include "credentials.h"

namespace tntu {
    class api {
    public:
        api(credentials cr);
        ~api();

        int login();
        int logout();
    private:
        http_client http_client_{"https://dl.tntu.edu.ua"};
        auth auth_api_;
    };
}
