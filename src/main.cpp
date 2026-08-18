#include <crow.h>

#include "routes.hpp"

int main()
{
    crow::SimpleApp app;

    CROW_ROUTE(app, "/health")
        ([] {
            return crow::response(crow::json::wvalue{{"status", "ok"}});
        });

    app.port(8080).local().multithreaded().run();
}
