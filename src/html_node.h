#pragma once
#include <string>
#include <vector>

namespace tntu {
    class html_node {
    public:
        explicit html_node(std::string html);
        ~html_node();

        std::string get_text();
        std::string get_attribute(std::string attribute);
        std::string get_html();

        html_node find(const std::string& selector);
        std::vector<html_node> find_all(const std::string& selector);

    private:
        std::string html_;
    };
} // namespace tntu
