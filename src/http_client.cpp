#include "http_client.h"

#include <cpr/body.h>
#include <cpr/cprtypes.h>
#include <cpr/payload.h>
#include <cpr/session.h>

#include <memory>
#include <string>
#include <utility>

#include "cpr/response.h"
#include "http_request.h"
#include "http_response.h"

namespace tntu {

    struct http_client::impl {
        std::string base_url;
        cpr::Session session;
    };

    http_client::http_client(std::string base_url) : pimpl_(std::make_unique<impl>()) {

        pimpl_->base_url = std::move(base_url);
    }

    http_client::~http_client() = default;

    void http_client::set_redirect(bool enabled) {
        pimpl_->session.SetRedirect(cpr::Redirect{enabled ? 10L : 0L});
    }

    http_response http_client::send(const http_request& request) {
        pimpl_->session.SetUrl(cpr::Url{pimpl_->base_url + request.path});

        if (!request.form.empty()) {
            cpr::Payload payload{};

            for (const auto& [key, value] : request.form)
                payload.Add(cpr::Pair{key, value});
            pimpl_->session.SetPayload(payload);
        } else {
            pimpl_->session.SetBody(cpr::Body{""});
        }

        cpr::Response response;
        switch (request.method) {
        case http_method::get:
            response = pimpl_->session.Get();
            break;

        case http_method::post:
            response = pimpl_->session.Post();
            break;

        case http_method::put:
            response = pimpl_->session.Put();
            break;

        case http_method::patch:
            response = pimpl_->session.Patch();
            break;

        case http_method::del:
            response = pimpl_->session.Delete();
            break;
        }
        cpr::Header header = response.header;

        return http_response{
            .status_code = static_cast<int>(response.status_code),
            .body = response.text,
            .header = http_header(header.begin(), header.end()),
        };
    }
} // namespace tntu
