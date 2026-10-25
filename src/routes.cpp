#include "routes.hpp"

#include "account_service.hpp"

void register_routes(crow::SimpleApp &app, AccountService &account_service)
{
    CROW_ROUTE(app, "/api/accounts/register").methods(crow::HTTPMethod::Post)(
        [&account_service](crow::request const &request) {
            auto const body = crow::json::load(request.body);

            if (!body || !body.has("username") || !body.has("password") ||
                body["username"].t() != crow::json::type::String ||
                body["password"].t() != crow::json::type::String) {
                return crow::response(400, "Expected username and password strings");
            }

            std::string const username( body["username"].s() );
            std::string const password( body["password"].s() );

            bool const created = account_service.register_account(username, password);

            if (!created) {
                return crow::response(409, "Account could not be created");
            }

            crow::response response(201);
            response.set_header("Content-Type", "application/json");
            response.body = crow::json::wvalue{{"status", "created"}}.dump();
            return response;
        });

    CROW_ROUTE(app, "/api/accounts/login").methods(crow::HTTPMethod::Post)(
        [&account_service](crow::request const &request) {
            auto const body = crow::json::load(request.body);

            if (!body || !body.has("username") || !body.has("password") ||
                body["username"].t() != crow::json::type::String ||
                body["password"].t() != crow::json::type::String) {
                return crow::response(400, "Expected username and password strings");
            }

            std::string const username( body["username"].s() );
            std::string const password( body["password"].s() );

            if (!account_service.login(username, password)) {
                return crow::response(401, "Invalid username or password");
            }

            crow::response response(200);
            response.set_header("Content-Type", "application/json");
            response.body = crow::json::wvalue{{"status", "ok"}}.dump();
            return response;
        });
}
