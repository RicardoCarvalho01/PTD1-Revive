#include <gtest/gtest.h>

#include <chrono>
#include <filesystem>
#include <string>

#include "account_service.hpp"
#include "sqlite_account_repository.hpp"


namespace
{

std::filesystem::path temporary_database_path()
{
    auto const nonce = std::chrono::steady_clock::now().time_since_epoch().count();
    return std::filesystem::temp_directory_path() /
        ("ptd1-repository-test-" + std::to_string(nonce) + ".db");
}

}

TEST(SqliteAccountRepository, AccountsPersistAcrossRepositoryInstances)
{
    std::filesystem::path const database_path = temporary_database_path();

    {
        SqliteAccountRepository repository(database_path.string());
        AccountService service(repository);
        ASSERT_TRUE(service.register_account("persistent-trainer", "secret"));
    }

    {
        SqliteAccountRepository repository(database_path.string());
        AccountService service(repository);
        EXPECT_TRUE(service.login("persistent-trainer", "secret"));
        EXPECT_FALSE(service.login("persistent-trainer", "incorrect"));
    }

    std::filesystem::remove(database_path);
}
