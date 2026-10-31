#pragma once
#include <expected>

#include "../../src/auth.h"
#include "../../src/http_client.h"
#include "credentials.h"
#include "error.h"

namespace tntu {
    class api {
    public:
        explicit api(credentials cr);
        ~api();

        std::expected<void, error> login();
        std::expected<void, error> logout();

    private:
        http_client http_client_{"https://dl.tntu.edu.ua"};
        auth auth_api_;
    };
} // namespace tntu
