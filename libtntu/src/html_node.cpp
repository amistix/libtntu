#include "html_node.h"

#include <HtmlParser/Parser.hpp>
#include <HtmlParser/Query.hpp>

#include <string>
#include <utility>
#include <vector>

namespace tntu {
    html_node::html_node(std::string html) : html_(std::move(html)) {}

    html_node::~html_node() = default;

    std::string html_node::get_html() { return html_; }

    std::string html_node::get_text() {
        auto document = HtmlParser::Parse(html_);
        return document.Root()->GetTextContent();
    }
    
    std::string html_node::get_attribute(const std::string attribute) {
        auto document = HtmlParser::Parse(html_);
        auto element = document.Root()->SelectFirst("["+attribute+"]");
        return element->GetAttribute(attribute);
    }

    html_node html_node::find(const std::string& selector) {
        HtmlParser::Parser parser;
        auto dom = parser.Parse(html_);

        HtmlParser::Query query(dom.Root());

        auto element = query.SelectFirst(selector);

        if (element) {
            return html_node(element->ToHtml());
        }
        return html_node("");
    }

    std::vector<html_node> html_node::find_all(const std::string& selector) {
        HtmlParser::Parser parser;
        auto dom = parser.Parse(html_);

        HtmlParser::Query query(dom.Root());

        auto elements = query.Select(selector);

        if (!elements.empty()) {
            std::vector<html_node> nodes;
            for (auto element : elements) {
                nodes.push_back(html_node(element->ToHtml()));
            }
            return nodes;
        }
        return std::vector<html_node>();
    }
} // namespace tntu
