#include <iostream>

#include "tntu/api.h"

#include "tntu/auth.h"
#include "tntu/auth_status.h"

#include "tntu/http/http_request.h"
#include "tntu/http/http_response.h"

#include "tntu/html/html_node.h"

namespace tntu {
    api::api(credentials cr) 
        : auth_api_(cr, http_client_) {}

    api::~api() = default;

    int api::login() {
        auth_status status = auth_api_.login();
        if (status == auth_status::already_logged_in) {
            std::cout << "Already logged in!" << std::endl;
            return 1;
        }

        if (status == auth_status::invalid_credentials) {
            std::cout << "Invalid credentials!" << std::endl;
            return 1;
        }

        if (status == auth_status::unknown_error) {
            std::cout << "Unknown error!" << std::endl;
            return 1;
        }

        auto response = http_client_.send({
            .method = http_method::get,
            .path = "/index.php",
            .body = ""
        });

        if(response.status_code == 200)
            std::cout << "Logged successfully!" << std::endl;
        html_node node(response.body);
        std::cout << node.find("#header-main-logout-username").get_text() << '\n';

        return 0;
    }

    int api::logout() {
        auth_api_.logout();
        return 0;
    }
}
