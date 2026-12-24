#include "../pieces/Piece.hpp"
#include "Position.hpp"

class MoveLog {
private:
    

public:
    Piece* piece;
    Position from;
    Position to;
    bool isCapture;
    Piece* captured;
    bool isEnPassant;
    bool isCastling;
    bool isPromotion;
    MoveLog(Piece* piece, Position from, Position to, Piece* captured, bool isEnPassant, bool isPromotion);

    string toHumanReadable();
};