#pragma once
#include <expected>
#include <memory>

#include "credentials.h"
#include "error.h"

namespace tntu {
    class api {
    public:
        explicit api(const credentials& cr);
        ~api();

        std::expected<void, error> login();
        std::expected<void, error> logout();

    private:
        struct impl;
        std::unique_ptr<impl> pimpl_;
    };
} // namespace tntu
