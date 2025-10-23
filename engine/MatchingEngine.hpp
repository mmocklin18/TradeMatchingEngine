#pragma once

#include "./models/Order.hpp"
#include "./models/Trade.hpp"
#include "OrderBook.hpp"
#include <unordered_map>

class MatchingEngine {
public:
void submitOrder(const Order& order);
void cancelOrder(int orderId);
OrderBook& getOrCreateBook(const std::string& ticker);


private:
void matchMarketOrder(Order& order);
void matchLimitOrder(Order& order);
void executeMatch(Order& incoming, Order& resting, double matchPrice);

std::unordered_map<std::string, OrderBook> booksByTicker;

template <typename PriorityQueue>
void matchAgainstQueue(Order& order, PriorityQueue& queue);

};

template <typename PriorityQueue>
void MatchingEngine::matchAgainstQueue(Order& order, PriorityQueue& queue) {
    while (!queue.empty() && order.quantity > 0) {
        //Remove lowest sell order
        Order resting = queue.top();

        // Break early for limit orders if not matchable
        if (order.type == OrderType::LIMIT) {
            if ((order.side == Side::BUY && order.price < resting.price) ||
                (order.side == Side::SELL && order.price > resting.price)) {
                break; 
            }
        }

        queue.pop();

        //Take resting price
        int minQuantity = std::min(resting.quantity, order.quantity);
        double matchPrice = resting.price;
        
        //execute trade
        executeMatch(order, resting, matchPrice);

        //decrement
        order.quantity -= minQuantity;
        resting.quantity -= minQuantity;

        //Update status of resting order and push to queue if any left
        if (resting.quantity > 0) {
            resting.status = Status::PARTIAL_FILL;
            queue.push(resting);            
        } else {
            resting.status = Status::FILLED;
        }

        //Update status of incoming order
        if (order.quantity > 0) {
            order.status = Status::PARTIAL_FILL;
        } else {
            order.status = Status::FILLED;
        }
    }
}

