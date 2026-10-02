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
        std::cout << "Logged in!" << std::endl;
        return 0;
    }

    int api::logout() {
        std::cout << "Logged out!" << std::endl;
        return 0;
    }
}
