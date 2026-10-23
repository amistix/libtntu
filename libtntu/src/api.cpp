#include "tntu/api.h"
#include "tntu/http/http_request.h"
#include "tntu/http/http_response.h"
#include <iostream>
#include <format>

namespace tntu {
    api::api(credentials cr) 
        : credentials_(cr) {}

    api::~api() = default;

    int api::login() {
        http_client_.send({
            .method = http_method::get,
            .path = "/login.php",
            .body = ""
        });

        http_client_.send({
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

        auto response = http_client_.send({
            .method = http_method::get,
            .path = "/index.php",
            .body = ""
        });
        std::cout << response.body << std::endl;
        return 0;
    }

    int api::logout() {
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
        return 0;
    }
}
