#pragma once

#include "../pieces/Piece.hpp"
#include "Position.hpp"
#include <memory>

class MoveLog {
private:

public:
    Piece* piece;
    Position from;
    Position to;
    bool isCapture;
    unique_ptr<Piece> captured;
    bool isEnPassant;
    bool isCastling;
    bool isPromotion;
    MoveLog(Piece* piece, Position from, Position to, unique_ptr<Piece> captured, bool isEnPassant, bool isPromotion);

    string toHumanReadable();

    
};