#pragma once
#include <string>

namespace tntu {
    enum class error_code {
        connection_failure,
        invalid_credentials,
        bad_http_status,
        parser_error
    };

    struct error {
        error_code code;
        std::string message;
    };
} // namespace tntu
