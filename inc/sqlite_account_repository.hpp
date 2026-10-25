#pragma once

#include <sqlite3.h>

#include <string>
#include <string_view>

#include "account_repository.hpp"


class SqliteAccountRepository final : public AccountRepository
{
    public:
        explicit SqliteAccountRepository(std::string_view database_path);
        ~SqliteAccountRepository() override;

        SqliteAccountRepository(SqliteAccountRepository const &) = delete;
        SqliteAccountRepository &operator=(SqliteAccountRepository const &) = delete;

        std::optional<Account> find(std::string_view username) override;
        bool create(Account const &account) override;

    private:
        sqlite3 *database_;
};
