#include "tntu/api.h"

#include <expected>
#include <iostream>
#include <memory>
#include <utility>

#include "auth.h"
#include "html_node.h"
#include "http_client.h"
#include "http_request.h"
#include "http_response.h"
#include "tntu/credentials.h"
#include "tntu/error.h"

namespace tntu {

    struct api::impl {
        explicit impl(credentials cr) : auth_api(std::move(cr), http) {}
        http_client http{"https://dl.tntu.edu.ua"};
        auth auth_api;
    };

    api::api(const credentials& cr) : pimpl_(std::make_unique<impl>(cr)) {}

    api::~api() = default;

    std::expected<void, error> api::login() {
        std::expected<void, error> status = pimpl_->auth_api.login();
        if (!status.has_value())
            return std::unexpected<error>(status.error());

        auto response = pimpl_->http.send({.method = http_method::get, .path = "/index.php"});

        if (response.status_code != 200)
            return std::unexpected<error>({.code = error_code::bad_http_status,
                                           .message = "Bad http status code after logging"});
        html_node node(response.body);
        std::cout << node.find("#header-main-logout-username").get_text() << '\n';

        return {};
    }

    std::expected<void, error> api::logout() {
        std::expected<void, error> status = pimpl_->auth_api.logout();
        if (!status.has_value())
            return std::unexpected<error>(status.error());
        return {};
    }
} // namespace tntu
