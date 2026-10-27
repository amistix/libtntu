#pragma once
#include "http/http_client.h"
#include "credentials.h"
#include "auth_status.h"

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
}
