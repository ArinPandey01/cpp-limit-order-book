#include "engine/engine.hpp"
#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <cmath>

int main() {
    OrderBook book;
    const int NUM_ORDERS = 1000000;

    std::cout << "Generating " << NUM_ORDERS << " orders..." << std::endl;

    std::vector<Order> orders;
    orders.reserve(NUM_ORDERS);

    std::mt19937 gen(42); 
    std::normal_distribution<> priceDist(100.0, 5.0); 
    std::bernoulli_distribution sideDist(0.5); 
    
    for (int i = 0; i < NUM_ORDERS; ++i) {
        double price = priceDist(gen);
        price = std::round(price * 100.0) / 100.0;
        
        Side side = sideDist(gen) ? Side::Buy : Side::Sell;
        orders.emplace_back(i, 1, side, price, 10.0);
    }

    std::cout << "Starting Simulation..." << std::endl;

    auto start = std::chrono::high_resolution_clock::now();

    for (const auto& order : orders) {
        book.addOrder(order);
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff = end - start;

    std::cout << "--------------------------------\n";
    std::cout << "Processed " << NUM_ORDERS << " orders in " << diff.count() << " seconds.\n";
    std::cout << "Throughput: " << (NUM_ORDERS / diff.count()) << " orders/second.\n";
    std::cout << "Latency: " << (diff.count() / NUM_ORDERS) * 1e6 << " microseconds/order.\n";
    std::cout << "--------------------------------\n";

    return 0;
}
