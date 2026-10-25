#pragma once

#include <string>

struct Account
{
    std::string username;
    std::string password_salt;
    std::string password_hash;
};
