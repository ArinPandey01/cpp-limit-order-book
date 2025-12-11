#pragma once
#include "Limit.hpp"
#include <map>
#include <vector>

struct Trade {
    double price;
    double quantity;
    int buyerId;
    int sellerId;
};

class OrderBook {
private:
    std::map<double, Limit> asks;
    std::map<double, Limit, std::greater<double>> bids;

public:
    std::vector<Trade> addOrder(Order order);
    void printBook();
};
