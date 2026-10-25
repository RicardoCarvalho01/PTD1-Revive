#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>


#include <crow.h>


#include "account_service.hpp"
#include "configuration.hpp"
#include "routes.hpp"
#include "sqlite_account_repository.hpp"


namespace
{
    void print_help(char const *program_name)
    {
        std::cout
            << "Usage: " << program_name << " [options]\n\n"
            << "Options:\n"
            << "  --port PORT       HTTP port (default: 8080)\n"
            << "  --db-path PATH    SQLite database path (default: data/ptd1.db)\n"
            << "  -h, --help        Show this help message\n\n"
            << "Environment variables:\n"
            << "  PTD1_PORT         HTTP port\n"
            << "  PTD1_DB_PATH      SQLite database path\n";
    }


    std::unordered_map<std::string, std::string> read_environment()
    {
        std::unordered_map<std::string, std::string> environment;

        if ( char const *port = std::getenv("PTD1_PORT"); port != nullptr ) {
            environment.emplace("PTD1_PORT", port);
        }

        if ( char const *database_path = std::getenv("PTD1_DB_PATH"); database_path != nullptr ) {
            environment.emplace("PTD1_DB_PATH", database_path);
        }

        return environment;
    }
}


int main(int argc, char *argv[])
{
    try {
        std::vector<std::string_view> arguments;
        arguments.reserve(static_cast<std::size_t>(argc > 1 ? argc - 1 : 0));

        for ( int index = 1; index < argc; ++index ) {
            arguments.emplace_back(argv[index]);
        }

        Configuration const configuration = parse_configuration(arguments, read_environment());

        if ( configuration.show_help ) {
            print_help(argv[0]);
            return 0;
        }

        std::filesystem::path const path(configuration.database_path);

        if ( path.has_parent_path() ) {
            std::filesystem::create_directories(path.parent_path());
        }

        SqliteAccountRepository repository(configuration.database_path);
        AccountService account_service(repository);
        crow::SimpleApp app;

        CROW_ROUTE(app, "/health")(
            [] {
                return crow::response(crow::json::wvalue{{"status", "ok"}});
            }
        );

        register_routes(app, account_service);

        std::cout
            << "PTD1 Revive listening on http://127.0.0.1:"
            << configuration.port << '\n';

        app.bindaddr("127.0.0.1").port(configuration.port).multithreaded().run();
    }
    catch (std::exception const &exception) {
        std::cerr << "Failed to start PTD1 Revive: " << exception.what() << '\n';
        return 1;
    }
}
