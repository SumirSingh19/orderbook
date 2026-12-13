#include "parser.h"
#include<sstream>
#include<vector>
#include<string>


Message parseLine(const std::string& line) {
    Message m;
    
    std::stringstream ss(line);
    std::string token;

    std::vector<std::string> tokens;
    while(std::getline(ss, token, ',')) {
        tokens.push_back(token);
    }

    int totalPiece = tokens.size();

    if(totalPiece == 0 || totalPiece == 1) return m;
        

    if(stoi(tokens[1]) < 0 ) return m;
    if(totalPiece>=3 && tokens[2] != "B" && tokens[2] != "S") return m;
    if(totalPiece>=4 &&tokens[3] != "L" && tokens[3] != "M") return m;


    m.msgType = tokens[0];


    if(tokens[0] == "C" && totalPiece == 2) {
        m.orderId = stoi(tokens[1]);
    } else if(tokens[0] == "N" && totalPiece == 6) {
        if(tokens[3] == "L") {
            if(stod(tokens[4]) > 0.0 && stoi(tokens[5]) > 0) {
                m.orderId = stoi(tokens[1]), m.side = tokens[2], m.orderType = tokens[3];
                m.price = stod(tokens[4]), m.qty = stoi(tokens[5]);
            }
            else return m;
        } else if(tokens[3] == "M") {
            if(tokens[4] != "") return m;

            if(stoi(tokens[5]) > 0) {
                m.orderId = stoi(tokens[1]), m.side = tokens[2], m.orderType = tokens[3],
                m.qty = stoi(tokens[5]);
            } else return m;
        }
        
    } else return m;

    return m;
}