#pragma once
#include <string>

enum class Side {
    BUY,
    SELL
};

enum class OrderType {
    MARKET,
    LIMIT
};

enum class Status {
    NEW,
    PARTIAL_FILL,
    FILLED
};

struct Order {
    //variables
    std::string ticker;
    Side side;
    OrderType type;
    Status status;
    int quantity;
    double price;
    int id;
    std::chrono::high_resolution_clock::time_point timestamp;

    //constructor
    Order(const std::string& ticker_,
        Side side_,
        OrderType type_,
        Status status_,
        int quantity_,
        double price_,
        int id_,
        std::chrono::high_resolution_clock::time_point timestamp_)
      : ticker(ticker_),
        side(side_),
        type(type_),
        status(status_),
        quantity(quantity_),
        price(price_),
        id(id_),
        timestamp(timestamp_) {}
};


