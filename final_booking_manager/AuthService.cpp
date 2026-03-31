
#include "AuthService.h"

AuthService::AuthService(UserRepository& repo) : repo(repo) {}

bool AuthService::registerUser(const std::string& username, const std::string& password, const std::string& email)
{
    return repo.registerUser(username, password, email);
}

bool AuthService::loginUser(const std::string& username, const std::string& password) 
{
    return repo.loginUser(username, password);
}