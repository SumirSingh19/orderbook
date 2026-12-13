#pragma once
#include<string>

struct Message {
    std::string msgType;
    int orderId = 0;
    std::string side;
    std::string orderType;
    double price = 0.0;
    int qty = 0;

};