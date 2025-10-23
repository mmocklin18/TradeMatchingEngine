#include "MatchingEngine.hpp"
#include <iostream>
#include <algorithm>
#include <iomanip> 
#include <ctime>

//color codes for terminal
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define CYAN "\033[1;36m"
#define YELLOW "\033[1;33m"
#define RESET "\033[0m"



// Submit new market or limit order
void MatchingEngine::submitOrder(const Order& order) {
    Order copy = order;
    if (order.type == OrderType::MARKET) {
        matchMarketOrder(copy);
    } else {
        matchLimitOrder(copy);
    }
}

// Get or create an Order Book for the given ticker
OrderBook& MatchingEngine::getOrCreateBook(const std::string& ticker) {
    if (booksByTicker.count(ticker) == 0) {
        booksByTicker.insert({ticker, OrderBook(ticker)});
    }
    return booksByTicker.at(ticker);
}

void MatchingEngine::matchMarketOrder(Order& order) {
    OrderBook& book = getOrCreateBook(order.ticker);
   
    if (order.side == Side::BUY) {
        auto& sellOrders = book.getSellOrders();
        matchAgainstQueue(order, sellOrders);
    } else if (order.side == Side::SELL) {
        auto& buyOrders = book.getBuyOrders();
        matchAgainstQueue(order, buyOrders);
    }
}

void MatchingEngine::matchLimitOrder(Order& order) {
    OrderBook& book = getOrCreateBook(order.ticker);
   
    if (order.side == Side::BUY) {
        auto& sellOrders = book.getSellOrders();
        matchAgainstQueue(order, sellOrders);
    } else if (order.side == Side::SELL) {
        auto& buyOrders = book.getBuyOrders();
        matchAgainstQueue(order, buyOrders);
    }
    //add any remaining order back
    if (order.quantity > 0) {
        book.addOrder(order);
    }
}

void MatchingEngine::executeMatch(Order& incoming, Order& resting, double matchPrice) {
    static int tradeCount = 0;
    tradeCount++;

    int matchedQty = std::min(incoming.quantity, resting.quantity);
    auto now_c = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());

    std::cout << "\n=================  TRADE EXECUTED =================\n";

    std::cout << (incoming.side == Side::BUY ? GREEN : RED)
              << "TRADE: " << incoming.ticker
              << " | Qty: " << matchedQty
              << " @ $" << std::fixed << std::setprecision(2) << matchPrice
              << " | Buy ID: " << (incoming.side == Side::BUY ? incoming.id : resting.id)
              << " | Sell ID: " << (incoming.side == Side::SELL ? incoming.id : resting.id)
              << " | Time: " << std::put_time(std::localtime(&now_c), "%H:%M:%S")
              << RESET << "\n";

    // Print the incoming and resting order
    std::cout << CYAN << " Incoming Order: "
              << (incoming.side == Side::BUY ? "BUY" : "SELL")
              << " | ID: " << incoming.id
              << " | Qty: " << incoming.quantity
              << " | Price: $" << std::fixed << std::setprecision(2) << incoming.price
              << " | Type: " << (incoming.type == OrderType::LIMIT ? "LIMIT" : "MARKET")
              << RESET << "\n";

    std::cout << CYAN << " Resting Order:  "
              << (resting.side == Side::BUY ? "BUY" : "SELL")
              << " | ID: " << resting.id
              << " | Qty: " << resting.quantity
              << " | Price: $" << std::fixed << std::setprecision(2) << resting.price
              << " | Type: " << (resting.type == OrderType::LIMIT ? "LIMIT" : "MARKET")
              << RESET << "\n";

    if (tradeCount % 10 == 0) {
        std::cout << CYAN << "\n Order Book Snapshot After " << tradeCount << " Trades:\n" << RESET;
        getOrCreateBook(incoming.ticker).printBook();
    }
}


    
    