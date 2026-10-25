#pragma once

#include <optional>
#include <string_view>

#include "account.hpp"


class AccountRepository
{
    public:
        virtual ~AccountRepository() = default;

        virtual std::optional<Account> find(std::string_view username) = 0;
        virtual bool create(Account const &account) = 0;
};
