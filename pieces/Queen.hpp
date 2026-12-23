#pragma once

#include "Piece.hpp"

class Queen: public Piece {

public:
    Queen(Color owner);
    vector<Position> getPossibleMovement(array<array<unique_ptr<Piece>,8>, 8> &board, Position current_position) override;
    bool isPossibleMovement(array<array<unique_ptr<Piece>,8>, 8> &board, Position current_position, Position next_position) override;
};