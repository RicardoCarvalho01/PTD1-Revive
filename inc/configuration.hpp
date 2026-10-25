#pragma once

#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>


struct Configuration
{
    unsigned short port = 8080;
    std::string database_path = "data/ptd1.db";
    bool show_help = false;
};


Configuration parse_configuration(
    std::vector<std::string_view> const &arguments,
    std::unordered_map<std::string, std::string> const &environment = {}
);
