#pragma once

#include "../util/Util.hpp"
#include "../util/MoveLog.hpp"
#include "../pieces/Piece.hpp"
#include "../pieces/King.hpp"
#include "../pieces/Knight.hpp"
#include "../pieces/Bishop.hpp"
#include "../pieces/Rook.hpp"
#include "../pieces/Queen.hpp"
#include "../pieces/Pawn.hpp"
#include "../util/Position.hpp"

struct PossibleMovement {
    Type type;
    Position from;
    Position to;

    PossibleMovement(Type type, Position from, Position to) : type(type), from(from), to(to) {};
};

class Board {
private:
    array<array<unique_ptr<Piece>,8>, 8> board{};
    vector<MoveLog> movelogs;

    void initialize(); // DONE
    vector<PossibleMovement> getPossibleMoves(Color turn);
public:
    Board(); // DONE

    // Move대로 board 업데이트
    // Move 실행
    void movePiece(Position from, Position to);

    // Move 실행 취소용
    void unmovePiece();

    string boardToStringFen(); // DONE
    string boardToString(); // DONE

    Piece* getPieceByPosition(Position position); // DONE

    unique_ptr<Piece> movePieceByPosition(Position position); // DONE

    string getMoveLogs();

    vector<PossibleMovement> getLegalMoves(Color turn);

    bool isChecked(Color turn);
    bool isAttacked(Color turn, Position position);
    bool isMoveAndChecked(Color opposite, PossibleMovement position);
    bool isCheckMate(Color turn);

};
