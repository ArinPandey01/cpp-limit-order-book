#pragma once
#include <ctime>

enum class Side { Buy, Sell };

struct Order {
    int id;
    int userId;
    Side side;
    double price;
    double quantity;
    double initialQuantity;
    std::time_t timestamp;

    Order(int id, int uid, Side s, double p, double q)
        : id(id), userId(uid), side(s), price(p), quantity(q), initialQuantity(q) {
        timestamp = std::time(nullptr);
    }
};
