// PAWN*, KING, QUEEN, BISHOP, KNIGHT, ROOK

#pragma once

#include "../util/Util.hpp"
#include "../util/Position.hpp"

class Board;

class Piece {
protected:
    Type type;
    Color owner;
    long long int count;
public:
    Piece(Color owner);

    void increaseCount();
    void decreaseCount();
    long long int getCount();

    virtual ~Piece() = default;

    // 오버라이딩 필요. 각각마다 다름.
    // 가능한 위치 말그대로 출력만 해줌. 기물 유무 판단 X
    virtual vector<Position> getPossibleMovement(array<array<unique_ptr<Piece>,8>, 8> &board, Position current_position) =0;

    // 가능한 위치 말그대로 출력만 해줌. 기물 유무 판단 X
    // next_position으로 갈수 있는지 판단만.
    virtual bool isPossibleMovement(array<array<unique_ptr<Piece>,8>, 8> &board, Position current_position, Position next_position)=0;
    
    // getter
    Type getType() const;
    Color getOwner() const;

    string toString(); // json 형식
};

bool isAttackable(array<array<unique_ptr<Piece>,8>, 8> &board, Position attackPosition, Color turn);