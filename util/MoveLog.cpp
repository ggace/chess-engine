#include "MoveLog.hpp"

MoveLog::MoveLog(Piece* piece, 
        Position from, 
        Position to, 
        unique_ptr<Piece> captured, 
        bool isEnPassant, 
        bool isPromotion
    ) : piece(piece), from(from), to(to), captured(move(captured)), isEnPassant(isEnPassant), isPromotion(isPromotion) {
    isCapture = this->captured != nullptr;
    isCastling = piece -> getType() == KING && (from.getFile() - to.getFile() == 2 || from.getFile() - to.getFile() == -2);
    
}

string MoveLog::toHumanReadable() {
    if(isEnPassant) {
        return "P" + from.toString() + "x" + to.toString() + " e.p.";
    }
    if(isPromotion) {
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