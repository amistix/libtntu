#pragma once
#include "http/http_client.h"
#include "credentials.h"

namespace tntu {

    class auth {
    public:
        auth(credentials cr, http_client& client);
        ~auth();

        int login();
        int logout();
    private:
        http_client& http_client_;
        credentials credentials_;
    };
}
