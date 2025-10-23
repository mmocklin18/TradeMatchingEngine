#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>
#include "../engine/models/Order.hpp"
#include <chrono>

TEST_CASE("Order constructs correctly", "[Order]") {
    auto now = std::chrono::high_resolution_clock::now();

    Order order("AAPL", Side::BUY, OrderType::LIMIT, Status::NEW, 100, 150.5, 1, now);

    REQUIRE(order.ticker == "AAPL");
    REQUIRE(order.side == Side::BUY);
    REQUIRE(order.type == OrderType::LIMIT);
    REQUIRE(order.status == Status::NEW);
    REQUIRE(order.quantity == 100);
    REQUIRE(order.price == Catch::Approx(150.5));
    REQUIRE(order.id == 1);
}
