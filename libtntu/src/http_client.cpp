#include <memory>
#include <string>

#include <cpr/session.h>
#include <cpr/cprtypes.h>

#include "tntu/http/http_client.h"
#include "cpr/payload.h"
#include "tntu/http/http_response.h"

namespace tntu {

    struct http_client::impl {
        std::string base_url_;
        cpr::Session session_;
    };

    http_client::http_client(std::string base_url) 
        : pimpl(std::make_unique<impl>()) {
        
        pimpl->base_url_ = base_url;
    }

    http_client::~http_client() = default;

    void http_client::set_redirect(bool enabled) {
        pimpl->session_.SetRedirect(
            cpr::Redirect{enabled ? 10L : 0L}
        );
    }

    http_response http_client::send(const http_request& request) {
        pimpl->session_.SetUrl(
            cpr::Url{pimpl->base_url_ + request.path}
        );

        if (!request.form.empty()) {
            cpr::Payload payload{};

            for (const auto& [key, value] : request.form) {
                payload.Add(cpr::Pair{key, value});
            }
            pimpl->session_.SetPayload(payload);
        }

        cpr::Response response;
        switch (request.method) {
            case http_method::get:
                response = pimpl->session_.Get();
                break;

            case http_method::post:
                response = pimpl->session_.Post();
                break;

            case http_method::put:
                response = pimpl->session_.Put();
                break;

            case http_method::patch:
                response = pimpl->session_.Patch();
                break;

            case http_method::del:
                response = pimpl->session_.Delete();
                break;
        }
        cpr::Header header = response.header;

        return http_response{
            .status_code = static_cast<int>(response.status_code),
            .body = response.text,
            .header = http_header(header.begin(), header.end()), 
        };
    }
}
