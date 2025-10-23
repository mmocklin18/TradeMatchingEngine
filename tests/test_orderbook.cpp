#include <catch2/catch_all.hpp>
#include "../engine/OrderBook.hpp"
#include <chrono>

TEST_CASE("OrderBook adds and prioritizes buy orders", "[OrderBook]") {
    OrderBook book("AAPL");
    auto now = std::chrono::high_resolution_clock::now();

    Order lowBid("AAPL", Side::BUY, OrderType::LIMIT, Status::NEW, 100, 100.0, 1, now);
    Order highBid("AAPL", Side::BUY, OrderType::LIMIT, Status::NEW, 100, 105.0, 2, now);

    book.addOrder(lowBid);
    book.addOrder(highBid);

    auto& buyQ = book.getBuyOrders();
    REQUIRE(!buyQ.empty());
    REQUIRE(buyQ.top().price == Catch::Approx(105.0)); // Highest price first
}

TEST_CASE("OrderBook adds and prioritizes sell orders", "[OrderBook]") {
    OrderBook book("AAPL");
    auto now = std::chrono::high_resolution_clock::now();

    Order highAsk("AAPL", Side::SELL, OrderType::LIMIT, Status::NEW, 100, 110.0, 1, now);
    Order lowAsk("AAPL", Side::SELL, OrderType::LIMIT, Status::NEW, 100, 101.0, 2, now);

    book.addOrder(highAsk);
    book.addOrder(lowAsk);

    auto& sellQ = book.getSellOrders();
    REQUIRE(!sellQ.empty());
    REQUIRE(sellQ.top().price == Catch::Approx(101.0)); // Lowest price first
}
