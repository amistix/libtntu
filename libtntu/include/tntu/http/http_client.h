#pragma once
#include "http_request.h"
#include "http_response.h"
#include <memory>
#include <string>

namespace tntu {

    class http_client {
    public:
        http_client(std::string base_url);
        ~http_client();

        http_response send(const http_request& request);
        void set_redirect(bool enabled);

    private:
        struct impl;
        std::unique_ptr<impl> pimpl;
    };

}
