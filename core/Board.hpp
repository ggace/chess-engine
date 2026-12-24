#pragma once

#include "../util/Util.hpp"
#include "../pieces/Piece.hpp"
#include "../pieces/King.hpp"
#include "../pieces/Knight.hpp"
#include "../pieces/Bishop.hpp"
#include "../pieces/Rook.hpp"
#include "../pieces/Queen.hpp"
#include "../pieces/Pawn.hpp"
#include "../util/Position.hpp"

class Board {
private:
    array<array<unique_ptr<Piece>,8>, 8> board{};

    void initialize(); // DONE
public:
    Board(); // DONE
    
    ~Board(); // DONE

    // Move대로 board 업데이트
    // Move 실행
    void move(); // Move를 받자.

    // Move 실행 취소용
    void unmove(); // Move 받자.

    string boardToStringFen(); // DONE

    Piece* getPieceByPosition(Position position); // DONE
};