#pragma once
#include <string>

struct Resource {
    int id;
    std::string name;
    std::string type;
    std::string description;
    double price;
    std::string icon;
    bool occupied;
};