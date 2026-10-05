#include <tntu/api.h>
#include <cstdlib>
#include <iostream>

int main() {

    const char* username = std::getenv("TNTU_USERNAME");
    const char* password = std::getenv("TNTU_PASSWORD");

    if (!username || !password) {
        std::cerr << "TNTU_USERNAME and TNTU_PASSWORD must be set\n";
        return 1;
    }

    tntu::token token {
        .name = username,
        .password = password
    };

    tntu::api api(token);
    return 0;
}
