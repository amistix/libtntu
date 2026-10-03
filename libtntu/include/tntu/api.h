#include <cpr/cpr.h>
#include <string>

namespace tntu {

    struct token {
        std::string name;
        std::string password;
    };

    class api {
    public:
        api(token t);
        ~api();

    private:
        const token token_;
        cpr::Session session_;

        int login();
        int logout();
    };
}
