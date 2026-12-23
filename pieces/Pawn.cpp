#include "Pawn.hpp"

Pawn::Pawn(Color owner): Piece(owner){
    type = PAWN;
}

vector<Position> Pawn::getPossibleMovement(array<array<unique_ptr<Piece>,8>, 8> &board, Position current_position) {
    vector<Position> result;
    int direction = (owner == WHITE ? 1: -1);
    int start_rank = (owner == WHITE ? 1: 6);

    Position default_next_position= Position(current_position.getFile() + 0,current_position.getRank() + direction);
    if(isInBoard(default_next_position)) {
        result.push_back(default_next_position);
    }

    //double move
    if(current_position.getRank() == start_rank) {
        Position double_next_position= Position(current_position.getFile() + 0,current_position.getRank() + direction*2);
        if(isInBoard(double_next_position)) {
            result.push_back(double_next_position);
        }
    }

    // attack move
    for(auto attack_moves : array{array{1,direction}, array{-1,direction}}) {
        Position attack_next_position= Position(current_position.getFile() + attack_moves[0], current_position.getRank() + attack_moves[1]);
        if(isInBoard(attack_next_position) && board[attack_next_position.getFile()][attack_next_position.getRank()] != nullptr) {
            result.push_back(attack_next_position);
        }
    }

    // TODO: 앙파상 

    return result;
}

// TODO: 단순히 getPossibleMovement에서 볼거임?
bool Pawn::isPossibleMovement(array<array<unique_ptr<Piece>,8>, 8> &board, Position current_position, Position next_position) {
    return true;
}