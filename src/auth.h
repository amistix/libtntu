#pragma once
#include <expected>

#include "http_client.h"
#include "tntu/credentials.h"
#include "tntu/error.h"

namespace tntu {

    class auth {
    public:
        auth(credentials cr, http_client& client);
        ~auth();

        std::expected<void, error> login();
        std::expected<void, error> logout();

    private:
        http_client& http_client_;
        credentials credentials_;
    };
} // namespace tntu
