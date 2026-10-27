#include "tntu/auth.h"
#include "tntu/auth_status.h"
#include "tntu/http/http_request.h"
#include "tntu/http/http_response.h"
#include <format>
#include <iostream>
#include <string>

namespace tntu {
    auth::auth(credentials cr, http_client& client) 
        : http_client_(client), credentials_(cr) {}

    auth::~auth() = default;

    auth_status auth::login() {
        http_client_.set_redirect(false);

        http_client_.send({
            .method = http_method::get,
            .path = "/login.php",
            .body = ""
        });

        http_response response = http_client_.send({
            .method = http_method::post,
            .path = "/login.php",
            .body = std::format(
                "form_login_action=true&"
                "form_course_id=0&"
                "form_password_hidden=&"
                "form_hash_password=&"
                "form_password_ldap=&"
                "form_login={}&"
                "form_password={}&"
                "submit=Login",
                credentials_.name,
                credentials_.password
            )
        });


        auto it = response.header.find("location");
        if (it == response.header.end())
            return auth_status::invalid_credentials;

        std::string location = it->second;
        if (location == "login.php")
            return auth_status::already_logged_in;

        if (location != "bounce.php?course=0")
            return auth_status::unknown_error;

        http_client_.set_redirect(true);

        http_client_.send({
            .method = http_method::get,
            .path = "/bounce.php?course=0.php",
            .body = ""
        });

        return auth_status::success;

    }

    auth_status auth::logout() {
        http_client_.send({
            .method = http_method::get,
            .path = "/logout.php",
            .body = ""
        });

        http_client_.send({
            .method = http_method::get,
            .path = "/index.php",
            .body = ""
        });
        return auth_status::success;
    }
}
