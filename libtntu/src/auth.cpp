#include "auth.h"

#include <expected>
#include <string>
#include <utility>

#include "http_client.h"
#include "http_request.h"
#include "http_response.h"
#include "tntu/credentials.h"
#include "tntu/error.h"

namespace tntu {
    auth::auth(credentials cr, http_client& client)
        : http_client_(client), credentials_(std::move(cr)) {}

    auth::~auth() = default;

    std::expected<void, error> auth::login() {
        http_client_.set_redirect(false);

        http_client_.send({.method = http_method::get, .path = "/login.php"});

        http_response response =
            http_client_.send({.method = http_method::post,
                               .path = "/login.php",
                               .form = {{"form_login_action", "true"},
                                        {"form_course_id", "0"},
                                        {"form_password_hidden", ""},
                                        {"form_hash_password", ""},
                                        {"form_password_ldap", ""},
                                        {"form_login", credentials_.name},
                                        {"form_password", credentials_.password},
                                        {"submit", "Login"}}});

        auto it = response.header.find("location");
        if (it == response.header.end())
            return std::unexpected<error>({.code = error_code::invalid_credentials,
                                           .message = "Invalid login/password combination"});

        std::string location = it->second;
        if (location == "login.php")
            return std::unexpected<error>(
                {.code = error_code::connection_failure,
                 .message = "You have already entered from another computer/device or browser"});

        if (location != "bounce.php?course=0")
            return std::unexpected<error>({.code = error_code::connection_failure,
                                           .message = "You haven't been redirected!"});

        http_client_.set_redirect(true);

        http_client_.send({.method = http_method::get, .path = "/bounce.php?course=0.php"});

        return {};
    }

    std::expected<void, error> auth::logout() {
        auto response = http_client_.send({.method = http_method::get, .path = "/logout.php"});

        if (response.status_code != 200)
            return std::unexpected<error>(
                {.code = error_code::bad_http_status,
                 .message = "You received wrong status code during logout"});

        return {};
    }
} // namespace tntu
