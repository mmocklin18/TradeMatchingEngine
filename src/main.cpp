#include "../engine/MatchingEngine.hpp"
#include <iostream>
#include <random>
#include <chrono>

void simulateOrders(MatchingEngine& engine, int numOrders = 100) {
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> sideDist(0, 1);
    std::uniform_int_distribution<int> typeDist(0, 1);
    std::uniform_int_distribution<int> qtyDist(1, 100);
    std::uniform_real_distribution<double> priceDist(95.0, 105.0);

    std::string symbol = "AAPL";
    int idCounter = 1;

    for (int i = 0; i < numOrders; ++i) {
        Side side = sideDist(rng) == 0 ? Side::BUY : Side::SELL;
        OrderType type = typeDist(rng) == 0 ? OrderType::MARKET : OrderType::LIMIT;
        int quantity = qtyDist(rng);
        double price = priceDist(rng);
        auto now = std::chrono::high_resolution_clock::now();

        Order order(symbol, side, type, Status::NEW, quantity, price, idCounter++, now);
        engine.submitOrder(order);
    }
}

int main() {
    MatchingEngine engine;
    simulateOrders(engine, 200);

    engine.getOrCreateBook("AAPL").printBook();

    return 0;
}
