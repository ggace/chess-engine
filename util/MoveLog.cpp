#include "MoveLog.hpp"

MoveLog::MoveLog(Piece* piece, 
        Position from, 
        Position to, 
        Piece* captured, 
        bool isEnPassant, 
        bool isPromotion
    ) : piece(piece), from(from), to(to), captured(captured), isEnPassant(isEnPassant), isPromotion(isPromotion) {
    isCapture = captured != nullptr;
    if(piece -> getType() == KING) {
        isCastling = from.getFile() - to.getFile() == 2 || from.getFile() - to.getFile() == -2;
    }
    else {
        isCastling = false;
    }
}

string MoveLog::toHumanReadable() {
    if(isPromotion && piece->getType() == KING) {
        string result = "P" + from.toString();
        if(isCapture) {
            result += "x";
        }
        result += to.toString();
        return result;
    }
    if(isCastling) {
        if(from.getFile() - to.getFile() == 2) {
            return "O-O-O";
        }
        else {
            return "O-O";
        }
    }

    string result = typeToString(piece->getType()) + from.toString();

    if(isCapture) {
        result += "x";
    }
    result += to.toString();

    return result;
    
}