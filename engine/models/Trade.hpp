#pragma once
#include <string>

struct Trade {
    std::string ticker;
    double price;
    int quantity;
    int buyOrderID;
    int sellOrderID;
    std::chrono::high_resolution_clock::time_point timestamp;

    Trade(const std::string& ticker_,
        double price_,
        int quantity_,
        int buyOrderID_,
        int sellOrderID_,
        std::chrono::high_resolution_clock::time_point timestamp_)
      : ticker(ticker_),
        price(price_),
        quantity(quantity_),
        buyOrderID(buyOrderID_),
        sellOrderID(sellOrderID_),
        timestamp(timestamp_){}
};