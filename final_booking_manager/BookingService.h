#pragma once
#include "Database.h"
#include <string>
#include <vector>
#include "Resource.h"

class BookingService {
    Database& db;

public:
    explicit BookingService(Database& database) : db(database) {}

    int getCount(const std::string& table, const std::string& where = "") {
        int result = 0;
        std::string sql = "SELECT COUNT(*) FROM " + table;
        if (!where.empty())
        {
            sql += " WHERE " + where;
        }

        db.query(sql, [](void* data, int, char** argv, char**){
            if (argv && argv[0])
            {
                int* countPtr = static_cast<int*>(data);
                *countPtr = std::stoi(argv[0]);
            }
            return 0;
            }, &result);
		return result;

    }
    std::vector<Resource> getAllResources() {
        std::vector<Resource> list;
        std::string sql = "SELECT r.*, (SELECT COUNT(*) FROM bookings b WHERE b.resource_id = r.id) FROM resources r;";

        db.query(sql, [](void* data, int argc, char** argv, char** col) -> int {
            auto* resList = static_cast<std::vector<Resource>*>(data);
            resList->push_back({
                std::stoi(argv[0]), argv[1], argv[2], argv[3],
                std::stod(argv[4]), argv[5], std::stoi(argv[6]) > 0
                });
            return 0;
            }, &list);

        return list;
    }

    void addBooking(int resId, int userId = 1)
    {
        std::string sql = "INSERT INTO bookings (user_id, resource_id) VALUES ("+ std::to_string(userId) + ", " + std::to_string(resId) + ");";
        db.execute(sql);
    }

    void cancelBooking(int bookingId) 
    {
        db.execute("DELETE FROM bookings WHERE id = " + std::to_string(bookingId) + ";");
    }
};