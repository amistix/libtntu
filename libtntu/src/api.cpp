#include "tntu/api.h"
#include <iostream>
#include <cpr/cpr.h>

namespace tntu {
    api::api(token t) : token_(t) { 
        login();
    }

    api::~api() {
        logout();
    }

    int api::login() {
        cpr::Payload payload{
            {"form_login_action", "true"},
            {"form_course_id", "0"},
            {"form_password_hidden", ""},
            {"form_hash_password", ""},
            {"form_password_ldap", ""},
            {"form_login", token_.name},
            {"form_password", token_.password},
            {"submit", "Login"}
        };
        std::cout << "Logged in!" << std::endl;
        session_.SetUrl(cpr::Url{"https://dl.tntu.edu.ua/login.php"});
        session_.Get();
        session_.SetPayload(payload);
        session_.Post();
        session_.SetUrl(cpr::Url{"https://dl.tntu.edu.ua/index.php"});
        cpr::Response response = session_.Get();
        std::cout << response.text << std::endl;
        return 0;
    }

    int api::logout() {
        session_.SetUrl(cpr::Url{"https://dl.tntu.edu.ua/logout.php"});
        session_.Get();
        session_.SetUrl(cpr::Url{"https://dl.tntu.edu.ua/index.php"});
        session_.Get();
        std::cout << "Logged out!" << std::endl;
        return 0;
    }
}
