#pragma once
#include <cpr/session.h>
#include "http_request.h"
#include "http_response.h"
#include <string>

namespace tntu {

    class http_client {
    public:
        http_client(std::string base_url);
        ~http_client() = default;

        http_response send(const http_request& request);
        void set_redirect(bool enabled);

    private:
        std::string base_url_;
        cpr::Session session_;
    };

}
