
#include "UserRepository.h"
#include <sqlite3.h>
#include <iostream>

UserRepository::UserRepository(Database& db) : db(db) {}


bool UserRepository::registerUser(const std::string& username, const std::string& password, const std::string& email) {
    int count = 0;
    std::string checkSql = "SELECT COUNT(*) FROM users WHERE username = '" + username + "';";

    db.query(checkSql, [](void* data, int, char** argv, char**) {
        if (argv && argv[0]) *(int*)data = std::stoi(argv[0]);
        return 0;
        }, &count);

    if (count > 0)
    {
        return false;
    }

    std::string sql = "INSERT INTO users (username, password, email) VALUES ('" +username + "', '" + password + "', '" + email + "');";
    db.execute(sql);
    return true;
}

bool UserRepository::loginUser(const std::string& username, const std::string& password) {
    std::string sql = "SELECT COUNT(*) FROM users WHERE username='" + username + "' AND password='" + password + "';";

    std::cout << "[DEBUG] Твій запит: " << sql << std::endl;

    int count = 0;
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db.getDB(), sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "SQL Error: " << sqlite3_errmsg(db.getDB()) << std::endl;
        return false;
    }

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        count = sqlite3_column_int(stmt, 0);
    }

    sqlite3_finalize(stmt);

    std::cout << "[DEBUG] Знайдено користувачів: " << count << std::endl;
    return count > 0;
}