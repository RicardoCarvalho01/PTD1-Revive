#include <gtest/gtest.h>

#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>

#include "account.hpp"
#include "account_repository.hpp"
#include "account_service.hpp"


class FakeAccountRepository final : public AccountRepository
{
public:

    std::optional<Account> find(std::string_view username) override
    {
        auto const iterator = accounts_.find(std::string(username));
        return iterator == accounts_.end() ? std::nullopt : std::optional<Account>(iterator->second);
    }

    bool create(Account const &account) override
    {
        return accounts_.emplace(account.username, account).second;
    }

    std::size_t size() const
    {
        return accounts_.size();
    }

private:

    std::unordered_map<std::string, Account> accounts_;
};

TEST(AccountService, RegistrationAndLoginUseStoredPasswordHash)
{
    FakeAccountRepository repository;
    AccountService service(repository);

    ASSERT_TRUE(service.register_account("trainer", "correct horse"));
    EXPECT_TRUE(service.login("trainer", "correct horse"));
    EXPECT_FALSE(service.login("trainer", "wrong password"));
}

TEST(AccountService, RegistrationRejectsDuplicateUsername)
{
    FakeAccountRepository repository;
    AccountService service(repository);

    ASSERT_TRUE(service.register_account("trainer", "password one"));
    EXPECT_FALSE(service.register_account("trainer", "password two"));
    EXPECT_EQ(repository.size(), 1U);
}

TEST(AccountService, RegistrationRejectsEmptyCredentials)
{
    FakeAccountRepository repository;
    AccountService service(repository);

    EXPECT_FALSE(service.register_account("", "password"));
    EXPECT_FALSE(service.register_account("trainer", ""));
    EXPECT_EQ(repository.size(), 0U);
}

TEST(AccountService, LoginFailsForUnknownAccount)
{
    FakeAccountRepository repository;
    AccountService service(repository);

    EXPECT_FALSE(service.login("unknown", "password"));
}

TEST(AccountService, PasswordHashesAreSalted)
{
    FakeAccountRepository repository;
    AccountService service(repository);

    ASSERT_TRUE(service.register_account("trainer-one", "same password"));
    ASSERT_TRUE(service.register_account("trainer-two", "same password"));

    auto const first = repository.find("trainer-one");
    auto const second = repository.find("trainer-two");

    ASSERT_TRUE(first.has_value());
    ASSERT_TRUE(second.has_value());
    EXPECT_NE(first->password_salt, second->password_salt);
    EXPECT_NE(first->password_hash, second->password_hash);
}
