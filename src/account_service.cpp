#include "account_service.hpp"

#include <array>
#include <iomanip>
#include <sstream>
#include <string>
#include <utility>

#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

#include "account.hpp"
#include "account_repository.hpp"


namespace
{

constexpr int salt_size = 16;
constexpr int hash_size = 32;
constexpr int iteration_count = 210'000;

std::string to_hex(unsigned char const *bytes, std::size_t size)
{
    std::ostringstream stream;
    stream << std::hex << std::setfill('0');

    for (std::size_t i = 0; i < size; ++i) {
        stream << std::setw(2) << static_cast<unsigned int>(bytes[i]);
    }

    return stream.str();
}

bool from_hex(std::string_view value, unsigned char *output, std::size_t output_size)
{
    if (value.size() != output_size * 2) {
        return false;
    }

    for (std::size_t i = 0; i < output_size; ++i) {
        unsigned int byte = 0;
        std::istringstream stream(std::string(value.substr(i * 2, 2)));
        stream >> std::hex >> byte;

        if (stream.fail() || byte > 255) {
            return false;
        }

        output[i] = static_cast<unsigned char>(byte);
    }

    return true;
}

std::string hash_password(std::string_view password, std::string_view salt_hex)
{
    std::array<unsigned char, salt_size> salt{};

    if (!from_hex(salt_hex, salt.data(), salt.size())) {
        return {};
    }

    std::array<unsigned char, hash_size> hash{};

    if (PKCS5_PBKDF2_HMAC(password.data(), static_cast<int>(password.size()), salt.data(),
            static_cast<int>(salt.size()), iteration_count, EVP_sha256(), static_cast<int>(hash.size()),
            hash.data()) != 1) {
        return {};
    }

    return to_hex(hash.data(), hash.size());
}

std::string create_salt()
{
    std::array<unsigned char, salt_size> salt{};

    if (RAND_bytes(salt.data(), static_cast<int>(salt.size())) != 1) {
        return {};
    }

    return to_hex(salt.data(), salt.size());
}

bool valid_credentials(std::string_view username, std::string_view password)
{
    return !username.empty() && username.size() <= 64 && !password.empty() && password.size() <= 1024;
}

}

AccountService::AccountService(AccountRepository &repository)
    : repository_(repository)
{ }

bool AccountService::register_account(std::string_view username, std::string_view password)
{
    if (!valid_credentials(username, password)) {
        return false;
    }

    if (repository_.find(username).has_value()) {
        return false;
    }

    std::string salt = create_salt();

    if (salt.empty()) {
        return false;
    }

    std::string hash = hash_password(password, salt);

    if (hash.empty()) {
        return false;
    }

    return repository_.create(Account{
        .username = std::string(username),
        .password_salt = std::move(salt),
        .password_hash = std::move(hash),
    });
}

bool AccountService::login(std::string_view username, std::string_view password)
{
    if (!valid_credentials(username, password)) {
        return false;
    }

    std::optional<Account> account = repository_.find(username);

    if (!account.has_value()) {
        return false;
    }

    std::string candidate = hash_password(password, account->password_salt);

    if (candidate.empty() || candidate.size() != account->password_hash.size()) {
        return false;
    }

    return CRYPTO_memcmp(candidate.data(), account->password_hash.data(), candidate.size()) == 0;
}
