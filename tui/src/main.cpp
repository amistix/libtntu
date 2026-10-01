#include <cpr/cpr.h>
#include "api.h"

int main(int argc, char** argv) {
    cpr::Response r = cpr::Get(cpr::Url{"https://api.github.com/repos/whoshuu/cpr/contributors"},
                      cpr::Authentication{"user", "pass", cpr::AuthMode::BASIC},
                      cpr::Parameters{{"anon", "true"}, {"key", "value"}});
    

    tntu::token token {
        .name = "NAME",
        .password = "PASSWORD"
    };
    tntu::api api(token);
    return 0;
}
