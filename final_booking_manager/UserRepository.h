
#pragma once
#include "Database.h"
#include <string>

class UserRepository {
private:
    Database& db;

public:
    UserRepository(Database& db);

    bool registerUser(const std::string& username, const std::string& password, const std::string& email);
    bool loginUser(const std::string& username, const std::string& password);
};