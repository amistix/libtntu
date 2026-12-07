#pragma once
#include <expected>
#include <memory>
#include <string>

#include "credentials.h"
#include "error.h"

namespace tntu {
    class api {
    public:
        explicit api(const credentials& cr);
        ~api();

        std::expected<void, error> login();
        std::expected<void, error> logout();

        std::expected<void, error> fetch_path(const std::string path);
        std::expected<std::string, error> get_text_by_selector(const std::string selector);
        std::expected<std::string, error> get_attr_by_selector(const std::string selector, const std::string attribute);
    private:
        struct impl;
        std::unique_ptr<impl> pimpl_;
    };
} // namespace tntu
