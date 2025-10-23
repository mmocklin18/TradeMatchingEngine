#include "OrderBook.hpp"
#include <iostream>
#include <iomanip>

#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define CYAN "\033[1;36m"
#define YELLOW "\033[1;33m"
#define RESET "\033[0m"



OrderBook::OrderBook(const std::string& ticker_) : ticker(ticker_) {}

void OrderBook::addOrder(const Order& order) {
    if (order.side == Side::BUY) {
        buyOrders.push(order);
    } else if (order.side == Side::SELL) {
        sellOrders.push(order);
    }
}

std::priority_queue<Order, std::vector<Order>, buyComparator>& OrderBook::getBuyOrders() {
    return buyOrders;
}

std::priority_queue<Order, std::vector<Order>, sellComparator>& OrderBook::getSellOrders() {
    return sellOrders;
}

void OrderBook::printBook() {
    std::cout << YELLOW << "Order Book for: " << ticker << "\n";

    std::cout << YELLOW << "--- BUY ORDERS ---\n";
    std::cout << YELLOW << std::left
              << std::setw(8)  << "Qty"
              << std::setw(10) << "Price"
              << std::setw(10) << "OrderID"
              << std::setw(15) << "Timestamp" << "\n";

    auto copyBuy = buyOrders;
    while (!copyBuy.empty()) {
        const auto& o = copyBuy.top();
        std::cout << std::left
                  << std::setw(8)  << o.quantity
                  << std::setw(10) << std::fixed << std::setprecision(2) << o.price
                  << std::setw(10) << o.id
                  << std::setw(15) << o.timestamp.time_since_epoch().count()
                  << "\n";
        copyBuy.pop();
    }

    std::cout << YELLOW << "--- SELL ORDERS ---\n";
    std::cout << YELLOW << std::left
              << std::setw(8)  << "Qty"
              << std::setw(10) << "Price"
              << std::setw(10) << "OrderID"
              << std::setw(15) << "Timestamp" << "\n";

    auto copySell = sellOrders;
    while (!copySell.empty()) {
        const auto& o = copySell.top();
        std::cout << std::left
                  << std::setw(8)  << o.quantity
                  << std::setw(10) << std::fixed << std::setprecision(2) << o.price
                  << std::setw(10) << o.id
                  << std::setw(15) << o.timestamp.time_since_epoch().count()
                  << "\n";
        copySell.pop();
    }
}