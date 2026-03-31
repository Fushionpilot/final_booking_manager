
#pragma once
#include "UserRepository.h"
#include <string>

class AuthService {
private:
    UserRepository& repo;

public:
    AuthService(UserRepository& repo);

    bool registerUser(const std::string& username, const std::string& password, const std::string& email);
    bool loginUser(const std::string& username, const std::string& password);
};
