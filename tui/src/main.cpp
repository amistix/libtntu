#include <tntu/api.h>

int main() {
    tntu::token token {
        "NAME",
        "PASSWORD"
    };
    tntu::api api(token);
    return 0;
}
