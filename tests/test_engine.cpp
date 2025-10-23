#include <catch2/catch_all.hpp>
#include "../engine/MatchingEngine.hpp"
#include "../engine/models/Order.hpp"
#include <chrono>

TEST_CASE("MatchingEngine matches basic limit orders", "[MatchingEngine]") {
    MatchingEngine engine;
    auto now = std::chrono::high_resolution_clock::now();

    // Create a resting sell order at 100
    Order sell("AAPL", Side::SELL, OrderType::LIMIT, Status::NEW, 100, 100.0, 1, now);
    engine.submitOrder(sell);

    // Incoming buy order at 101 should match
    Order buy("AAPL", Side::BUY, OrderType::LIMIT, Status::NEW, 100, 101.0, 2, now);
    engine.submitOrder(buy);

    // After matching, both orders should be FILLED
    auto& book = engine.getOrCreateBook("AAPL");
    REQUIRE(book.getBuyOrders().empty());
    REQUIRE(book.getSellOrders().empty());
}
