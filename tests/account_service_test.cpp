#include <gtest/gtest.h>

#include "account_repository.hpp"
#include "account_service.hpp"

struct Account
{
};

class FakeAccountRepository final : public AccountRepository
{
public:

    Account const *find(std::string_view username) override
    {
        if (username == "test") {
            return &account_;
        }

        return nullptr;
    }

private:

    Account account_;
};

TEST(AccountService, LoginFailsForUnknownAccount)
{
    FakeAccountRepository repository;
    AccountService service(repository);

    EXPECT_FALSE(service.login("unknown", "test"));
}

TEST(AccountService, LoginSucceedsForTestAccount)
{
    FakeAccountRepository repository;
    AccountService service(repository);

    EXPECT_TRUE(service.login("test", "test"));
}
