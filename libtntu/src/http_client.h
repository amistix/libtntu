#pragma once
#include <memory>
#include <string>

#include "http_request.h"
#include "http_response.h"

namespace tntu {

    class http_client {
    public:
        explicit http_client(std::string base_url);
        ~http_client();

        http_response send(const http_request& request);
        void set_redirect(bool enabled);

    private:
        struct impl;
        std::unique_ptr<impl> pimpl_;
    };

} // namespace tntu
