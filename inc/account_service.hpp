#pragma once

#include <string_view>

class AccountRepository;

class AccountService
{
public:

    explicit AccountService(AccountRepository &repository);

    bool login(std::string_view username, std::string_view password);

private:

    AccountRepository &repository_;
};
