#pragma once
#include <string>
#include <vector>

namespace tntu {
    class html_node {
        public:
            html_node(std::string html);
            ~html_node();

            std::string get_text();
            std::string get_html();

            html_node find(std::string selector);
            std::vector<html_node> find_all(std::string selector);
        private:
            std::string html_;
    };
}
