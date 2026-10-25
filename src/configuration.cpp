#include "configuration.hpp"

#include <charconv>
#include <stdexcept>
#include <system_error>
#include <string>


namespace
{
    unsigned short parse_port(std::string_view const value)
    {
        unsigned int port = 0;

        auto const [end, error] = std::from_chars(
            value.data(),
            value.data() + value.size(),
            port
        );

        if ( error != std::errc{} || end != value.data() + value.size() || port == 0 || port > 65535 ) {
            throw std::invalid_argument("Port must be an integer between 1 and 65535.");
        }

        return static_cast<unsigned short>(port);
    }
}


Configuration parse_configuration(
    std::vector<std::string_view> const &arguments,
    std::unordered_map<std::string, std::string> const &environment
)
{
    Configuration configuration;

    if ( auto const port = environment.find("PTD1_PORT"); port != environment.end() ) {
        configuration.port = parse_port(port->second);
    }

    if ( auto const database_path = environment.find("PTD1_DB_PATH"); database_path != environment.end() ) {
        configuration.database_path = database_path->second;
    }

    for ( std::size_t index = 0; index < arguments.size(); ++index ) {
        std::string_view const argument = arguments[index];

        if ( argument == "--help" || argument == "-h" ) {
            configuration.show_help = true;
            continue;
        }

        if ( argument != "--port" && argument != "--db-path" ) {
            throw std::invalid_argument("Unknown argument: " + std::string(argument));
        }

        if ( index + 1 >= arguments.size() || arguments[index + 1].starts_with("--") ) {
            throw std::invalid_argument("Missing value for option: " + std::string(argument));
        }

        std::string_view const value = arguments[++index];

        if ( argument == "--port" ) {
            configuration.port = parse_port(value);
        }
        else {
            if ( value.empty() ) {
                throw std::invalid_argument("Database path must not be empty.");
            }

            configuration.database_path = value;
        }
    }

    return configuration;
}
