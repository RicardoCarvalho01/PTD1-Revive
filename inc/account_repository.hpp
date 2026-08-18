#pragma once

#include <string_view>

struct Account;

class AccountRepository
{
public:

    virtual ~AccountRepository() = default;

    virtual Account const *find(std::string_view username) = 0;
};
