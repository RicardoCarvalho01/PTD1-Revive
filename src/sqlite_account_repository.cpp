#include "sqlite_account_repository.hpp"

#include <stdexcept>
#include <string>


namespace
{

void execute(sqlite3 *database, char const *sql)
{
    char *error_message = nullptr;

    if (sqlite3_exec(database, sql, nullptr, nullptr, &error_message) != SQLITE_OK) {
        std::string message = error_message == nullptr ? "SQLite operation failed" : error_message;
        sqlite3_free(error_message);
        throw std::runtime_error(message);
    }
}

class Statement
{
public:

    Statement(sqlite3 *database, char const *sql)
    {
        if (sqlite3_prepare_v2(database, sql, -1, &statement_, nullptr) != SQLITE_OK) {
            throw std::runtime_error(sqlite3_errmsg(database));
        }
    }

    ~Statement()
    {
        sqlite3_finalize(statement_);
    }

    Statement(Statement const &) = delete;
    Statement &operator=(Statement const &) = delete;

    sqlite3_stmt *get() const
    {
        return statement_;
    }

private:

    sqlite3_stmt *statement_ = nullptr;
};

void bind_text(sqlite3_stmt *statement, int index, std::string const &value)
{
    if (sqlite3_bind_text(statement, index, value.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK) {
        throw std::runtime_error("Failed to bind SQLite parameter");
    }
}

std::string column_text(sqlite3_stmt *statement, int column)
{
    auto const *value = sqlite3_column_text(statement, column);
    return value == nullptr ? std::string{} : reinterpret_cast<char const *>(value);
}

}

SqliteAccountRepository::SqliteAccountRepository(std::string_view database_path)
    : database_(nullptr)
{
    std::string path(database_path);

    if (sqlite3_open_v2(path.c_str(), &database_, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX, nullptr) != SQLITE_OK) {
        std::string message = database_ == nullptr ? "Failed to open SQLite database" : sqlite3_errmsg(database_);
        sqlite3_close(database_);
        database_ = nullptr;
        throw std::runtime_error(message);
    }

    try {
        execute(database_, "PRAGMA foreign_keys = ON;");
        execute(database_,
            "CREATE TABLE IF NOT EXISTS accounts ("
            "username TEXT PRIMARY KEY COLLATE NOCASE, "
            "password_salt TEXT NOT NULL, "
            "password_hash TEXT NOT NULL, "
            "created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP"
            ");");
    }
    catch (...) {
        sqlite3_close(database_);
        database_ = nullptr;
        throw;
    }
}

SqliteAccountRepository::~SqliteAccountRepository()
{
    sqlite3_close(database_);
}

std::optional<Account> SqliteAccountRepository::find(std::string_view username)
{
    Statement statement(database_, "SELECT username, password_salt, password_hash FROM accounts WHERE username = ?1;");
    std::string username_value(username);
    bind_text(statement.get(), 1, username_value);

    int const result = sqlite3_step(statement.get());

    if (result == SQLITE_DONE) {
        return std::nullopt;
    }

    if (result != SQLITE_ROW) {
        throw std::runtime_error(sqlite3_errmsg(database_));
    }

    return Account{
        .username = column_text(statement.get(), 0),
        .password_salt = column_text(statement.get(), 1),
        .password_hash = column_text(statement.get(), 2),
    };
}

bool SqliteAccountRepository::create(Account const &account)
{
    Statement statement(database_, "INSERT INTO accounts (username, password_salt, password_hash) VALUES (?1, ?2, ?3);");
    bind_text(statement.get(), 1, account.username);
    bind_text(statement.get(), 2, account.password_salt);
    bind_text(statement.get(), 3, account.password_hash);

    int const result = sqlite3_step(statement.get());

    if (result == SQLITE_DONE) {
        return true;
    }

    if (result == SQLITE_CONSTRAINT || result == SQLITE_CONSTRAINT_PRIMARYKEY || result == SQLITE_CONSTRAINT_UNIQUE) {
        return false;
    }

    throw std::runtime_error(sqlite3_errmsg(database_));
}
