#include <tntu/api.h>

#include <cstdlib>
#include <iostream>

#include "tntu/credentials.h"

int main() {

    const char* username = std::getenv("TNTU_USERNAME");
    const char* password = std::getenv("TNTU_PASSWORD");

    if (!username || !password) {
        std::cerr << "TNTU_USERNAME and TNTU_PASSWORD must be set\n";
        return 1;
    }

    tntu::credentials creds{.name = username, .password = password};

    tntu::api api(creds);

    api.login();
    api.logout();

    return 0;
}
