#include "tntu/http/http_client.h"
#include "tntu/http/http_request.h"
#include "tntu/http/http_response.h"
#include <string>

namespace tntu {
    http_client::http_client(std::string base_url)
        : base_url_(base_url) 
    {
                
    }

    http_response http_client::send(const http_request& request) {
        session_.SetUrl(cpr::Url{base_url_ + request.path});
        session_.SetBody(cpr::Body{request.body});
        cpr::Response response;

        switch (request.method) {
        case http_method::get:
            response = session_.Get();
            break;

        case http_method::post:
            response = session_.Post();
            break;

        case http_method::put:
            response = session_.Put();
            break;

        case http_method::patch:
            response = session_.Patch();
            break;

        case http_method::del:
            response = session_.Delete();
            break;
    }

    return http_response{
        .status_code = static_cast<int>(response.status_code),
        .body = response.text,
    };
    }
}
