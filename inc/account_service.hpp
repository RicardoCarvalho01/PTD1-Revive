#pragma once

#include <string_view>


class AccountRepository;

class AccountService
{
    public:
        explicit AccountService(AccountRepository &repository);

        bool register_account(std::string_view username, std::string_view password);
        bool login(std::string_view username, std::string_view password);

    private:
        AccountRepository &repository_;
};
