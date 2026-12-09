#include<iostream>
#include<string>

struct Message {
    int orderId = 0;
    std::string orderType;
    std::string msgType;
    std::string side;
    double price = 0.0;
    int qty = 0;

};

int main() {
    std::cout << "Order Book v1\n";

    Message m;
    m.orderId = 1;
    m.orderType = "L";
    m.msgType = "N";
    m.side = "B";
    m.price = 101.2;
    m.qty = 200;

    std::cout << "id=" << m.orderId
            << "order-type=" << m.orderType << " "
            << "message-type=" << m.msgType << " "
            << "side=" << m.side << " "
            << "price" << m.price << " "
            << "quantity=" << m.qty << "\n";

    return 0;
}