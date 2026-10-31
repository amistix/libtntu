#include "tntu/api.h"

#include <expected>
#include <iostream>
#include <utility>

#include "auth.h"
#include "html_node.h"
#include "http_request.h"
#include "http_response.h"
#include "tntu/error.h"

namespace tntu {
    api::api(credentials cr) : auth_api_(std::move(cr), http_client_) {}

    api::~api() = default;

    std::expected<void, error> api::login() {
        std::expected<void, error> status = auth_api_.login();
        if (!status.has_value())
            return std::unexpected<error>(status.error());

        auto response = http_client_.send({.method = http_method::get, .path = "/index.php"});

        if (response.status_code != 200)
            return std::unexpected<error>({.code = error_code::bad_http_status,
                                           .message = "Bad http status code after logging"});
        html_node node(response.body);
        std::cout << node.find("#header-main-logout-username").get_text() << '\n';

        return {};
    }

    std::expected<void, error> api::logout() {
        std::expected<void, error> status = auth_api_.logout();
        if (!status.has_value())
            return std::unexpected<error>(status.error());
        return {};
    }
} // namespace tntu
