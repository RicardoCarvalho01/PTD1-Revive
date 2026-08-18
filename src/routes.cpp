#include "routes.hpp"

#include "account_service.hpp"

void register_routes(crow::SimpleApp &app, AccountService &account_service)
{
    (void)account_service;

    CROW_ROUTE(app, "/health")
        ([] {
            return crow::response(crow::json::wvalue{{"status", "ok"}});
        });
}
