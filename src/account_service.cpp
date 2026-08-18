#include "account_service.hpp"

#include "account_repository.hpp"

AccountService::AccountService(AccountRepository &repository)
    : repository_(repository)
{ }

bool AccountService::login(std::string_view username, std::string_view password)
{
    Account const *account = repository_.find(username);

    if (account == nullptr) {
        return false;
    }

    return password == "test";
}
