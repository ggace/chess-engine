#include "Util.hpp"
#include "Position.hpp"

string typeToString(Type type) {
    switch(type) {
        case KING:
            return "K";
        case QUEEN:
            return "Q";
        case BISHOP:
            return "B";
        case KNIGHT:
            return "N";
        case ROOK:
            return "R";
        case PAWN:
            return "P";
        default:
            return "-";
    }
}
string turnToString(Color color) {
    switch(color) {
        case WHITE:
            return "white";
        case BLACK:
            return "black";
    }
    return "undefined";

}

bool isInBoard(Position position) {
    auto file = position.getFile();
    auto rank = position.getRank();
    return 0<= file && file <= 7 && 0 <= rank && rank <= 7;
}