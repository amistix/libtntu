#include "tntu/api.h"
#include "tntu/http/http_request.h"
#include "tntu/http/http_response.h"
#include <iostream>
#include <format>

namespace tntu {
    api::api(token t) : token_(t), http_client_("https://dl.tntu.edu.ua") { 
        login();
    }

    api::~api() {
        logout();
    }

    int api::login() {
        http_request req = {
            .method = http_method::get,
            .path = "/login.php",
            .body = ""
        };

        http_client_.send(req);

        req = {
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
                token_.name,
                token_.password
            )
        };

        http_client_.send(req);

        req = {
            .method = http_method::get,
            .path = "/index.php",
            .body = ""
        };

        http_response response = http_client_.send(req);
        std::cout << response.body << std::endl;
        return 0;
    }

    int api::logout() {
        http_request req = {
            .method = http_method::get,
            .path = "/logout.php",
            .body = ""
        };
        http_client_.send(req);

        req.path="/index.php";
        http_client_.send(req);

        return 0;
    }
}
