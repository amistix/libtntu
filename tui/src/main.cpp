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
    api.fetch_path("/index.php");
    while (true) {
        std::string selector, attr;
        std::cout<<"selector: ";std::cin>>selector;
        std::cout<<"attr: ";std::cin>>attr;

        if(selector == "q") break;
        std::expected<std::string, tntu::error> text;
        if(attr != "q")
            text = api.get_attr_by_selector(selector, attr);
        else
            text = api.get_text_by_selector(selector);
        std::cout << text.value() << '\n';
    }
    api.logout();

    return 0;
}
