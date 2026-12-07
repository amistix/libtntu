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
        html_node current_node{""};
    };

    api::api(const credentials& cr) : pimpl_(std::make_unique<impl>(cr)) {}

    api::~api() = default;

    std::expected<void, error> api::login() {
        std::expected<void, error> login_result = pimpl_->auth_api.login();
        if (!login_result.has_value())
            return std::unexpected<error>(login_result.error());

        std::expected<void, error> fetch_result = fetch_path("/index.php");
        if (!fetch_result.has_value())
            return std::unexpected<error>(fetch_result.error());

        return {};
    }

    std::expected<void, error> api::logout() {
        std::expected<void, error> status = pimpl_->auth_api.logout();
        if (!status.has_value())
            return std::unexpected<error>(status.error());
        return {};
    }

    std::expected<void, error> api::fetch_path(const std::string path) {
        auto response = pimpl_->http.send({.method = http_method::get, .path = path});

        if (response.status_code != 200)
            return std::unexpected<error>({.code = error_code::bad_http_status,
                                           .message = "Bad http status code"});
        html_node node(response.body);
        pimpl_->current_node = node;
        return {};
    }

    std::expected<std::string, error> api::get_text_by_selector(const std::string selector) {
        return pimpl_->current_node.find(selector).get_text();
    }

    std::expected<std::string, error> api::get_attr_by_selector(const std::string selector, const std::string attribute) {
        return pimpl_->current_node.find(selector).get_attribute(attribute);
    }
} // namespace tntu
