#include "tntu/api.h"
#include "tntu/auth.h"
#include "tntu/http/http_request.h"
#include "tntu/http/http_response.h"
#include <iostream>

namespace tntu {
    api::api(credentials cr) 
        : auth_api_(cr, http_client_) {}

    api::~api() = default;

    int api::login() {
        auth_api_.login();

        auto response = http_client_.send({
            .method = http_method::get,
            .path = "/index.php",
            .body = ""
        });
        std::cout << response.body << std::endl;
        return 0;
    }

    int api::logout() {
        auth_api_.logout();
        return 0;
    }
}
