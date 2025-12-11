#pragma once
#include "Order.hpp"
#include <list>
#include <iostream>

struct Limit {
    double price;
    double totalVolume;
    std::list<Order> orders;

    Limit(double p) : price(p), totalVolume(0) {}

    void addOrder(const Order& order) {
        orders.push_back(order);
        totalVolume += order.quantity;
    }

    void removeOrder(std::list<Order>::iterator it) {
        totalVolume -= it->quantity;
        orders.erase(it);
    }
    
    bool isEmpty() const {
        return orders.empty();
    }
};
