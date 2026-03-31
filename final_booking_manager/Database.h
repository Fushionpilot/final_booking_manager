#pragma once
#include "sqlite3.h"
#include <iostream>
#include <string>
#include <functional>


class Database
{
private:
	sqlite3* db;

public:
	Database(const std::string& dbName) 
	{
		if (sqlite3_open(dbName.c_str(), &db)) 
		{
			std::cerr << "Error opening DB";
		}
		else
		{
			std::cout << "Database opened successfully";
		}
	}
	sqlite3* getDB() 
	{
		return db;
	}

	void execute(const std::string& sql) {
		char* errMsg = 0;

		if (sqlite3_exec(db, sql.c_str(), 0, 0, &errMsg) != SQLITE_OK)
		{
			std::cerr << "SQL error: " << errMsg << std::endl;
			sqlite3_free(errMsg);
		}
	}

	void query(const std::string& sql, int (*callback)(void*, int, char**, char**), void* data = nullptr) {
		char* errMsg = nullptr;
		int result = sqlite3_exec(db, sql.c_str(), callback, data, &errMsg);

		if (result != SQLITE_OK) {
			std::string errorText;
			if (errMsg != nullptr)
			{
				errorText = errMsg;
			}
			else {
				errorText = "Невідома помилка";
			}
			std::cerr << "SQL Помилка: " << errorText << std::endl;
			sqlite3_free(errMsg);
		}
	}

	~Database() {
		sqlite3_close(db);
	}
};