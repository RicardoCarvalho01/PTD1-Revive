#pragma once

#include <crow.h>

class AccountService;

void register_routes(crow::SimpleApp &app, AccountService &account_service);
