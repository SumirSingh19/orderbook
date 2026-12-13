#include<iostream>
#include<vector>
#include<string>
#include "parser.h"

int main() {
    std::vector<std::string> lines = {
        "N,1,B,L,101.2,200",
        "N,2,S,M,,5",
        "C,1",
        "N,1,B",
        "N,3,B,L,101.2,0",
        "N,4,S,L,-5,10",
        "C",              
        "N,0,B,L,100,10",  
        "N,5,B,X,100,10",  
        "N,6,X,L,100,10",
        "N,2,S,M,100,5" 
    };

    for(const std::string& line : lines) {
        Message m = parseLine(line);
        if(m.orderId == 0) std::cout << "Invalid Message" << "\n";
        else {
            std::cout << "id = " << m.orderId << " "
            << "order-type = " << m.orderType << " "
            << "message-type = " << m.msgType << " "
            << "side =" << m.side << " "
            << "price = " << m.price << " "
            << "quantity = " << m.qty << "\n";
        }
    }

    return 0;
}