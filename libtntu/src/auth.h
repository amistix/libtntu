#pragma once
#include "auth_status.h"
#include "tntu/credentials.h"
#include "http_client.h"

namespace tntu {

    class auth {
    public:
        auth(credentials cr, http_client& client);
        ~auth();

        auth_status login();
        auth_status logout();

    private:
        http_client& http_client_;
        credentials credentials_;
    };
} // namespace tntu
