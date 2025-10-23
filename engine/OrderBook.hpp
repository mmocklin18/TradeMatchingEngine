#pragma once
#include "models/Order.hpp"
#include <queue>
#include <vector>
#include <string>

struct buyComparator {
    bool operator() (const Order& a, const Order& b) {
        if (a.price != b.price) {
            return a.price < b.price;
        }
        return a.timestamp > b.timestamp;
    }
};

struct sellComparator {
    bool operator() (const Order& a, const Order& b) {
        if (a.price != b.price) {
            return a.price > b.price;
        }
        return a.timestamp > b.timestamp;
    }
};


class OrderBook {
    public:
    OrderBook(const std::string& ticker);
    void addOrder(const Order& order);
    void printBook();
    std::priority_queue<Order, std::vector<Order>, buyComparator>& getBuyOrders();
    std::priority_queue<Order, std::vector<Order>, sellComparator>& getSellOrders();

    private:

    std::string ticker;

    std::priority_queue<Order, std::vector<Order>, buyComparator> buyOrders;
    std::priority_queue<Order, std::vector<Order>, sellComparator> sellOrders;

};