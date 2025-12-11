#include "engine/engine.hpp"
#include <iostream>
#include <algorithm>

bool canMatch(Side side, double price, double bestPrice) {
    if (side == Side::Buy) return price >= bestPrice;
    return price <= bestPrice;
}

std::vector<Trade> OrderBook::addOrder(Order order) {
    std::vector<Trade> trades;

    while (order.quantity > 0) {
        if (order.side == Side::Buy && asks.empty()) break;
        if (order.side == Side::Sell && bids.empty()) break;

        Limit& bestLimit = (order.side == Side::Buy) ? asks.begin()->second : bids.begin()->second;
        
        if (!canMatch(order.side, order.price, bestLimit.price)) break;

        auto it = bestLimit.orders.begin();
        while (it != bestLimit.orders.end() && order.quantity > 0) {
            Order& bookOrder = *it;
            double tradeQty = std::min(order.quantity, bookOrder.quantity);

            trades.push_back({bestLimit.price, tradeQty, 
                (order.side == Side::Buy ? order.userId : bookOrder.userId), 
                (order.side == Side::Sell ? order.userId : bookOrder.userId)
            });

            order.quantity -= tradeQty;
            bookOrder.quantity -= tradeQty;
            bestLimit.totalVolume -= tradeQty; 

            if (bookOrder.quantity == 0) {
                it = bestLimit.orders.erase(it); 
            } else {
                ++it;
            }
        }

        if (bestLimit.isEmpty()) {
            if (order.side == Side::Buy) asks.erase(asks.begin());
            else bids.erase(bids.begin());
        }
    }

    if (order.quantity > 0) {
        if (order.side == Side::Buy) {
            if (bids.find(order.price) == bids.end()) {
                bids.emplace(order.price, Limit(order.price));
            }
            bids.at(order.price).addOrder(order);
        } 
        else {
            if (asks.find(order.price) == asks.end()) {
                asks.emplace(order.price, Limit(order.price));
            }
            asks.at(order.price).addOrder(order);
        }
    }

    return trades;
}

void OrderBook::printBook() {
    std::cout << "\n--- ASKS (Sells) ---\n";
    for (auto it = asks.rbegin(); it != asks.rend(); ++it) {
        std::cout << "$" << it->first << " [Vol: " << it->second.totalVolume << "] : ";
        for (const auto& o : it->second.orders) std::cout << "(" << o.quantity << ") ";
        std::cout << "\n";
    }
    std::cout << "--- BIDS (Buys) ---\n";
    for (const auto& [price, limit] : bids) {
        std::cout << "$" << price << " [Vol: " << limit.totalVolume << "] : ";
        for (const auto& o : limit.orders) std::cout << "(" << o.quantity << ") ";
        std::cout << "\n";
    }
    std::cout << "--------------------\n";
}
