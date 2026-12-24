#include "Pawn.hpp"

Pawn::Pawn(Color owner): Piece(owner){
    type = PAWN;
}

vector<Position> Pawn::getPossibleMovement(array<array<unique_ptr<Piece>,8>, 8> &board, Position current_position) {
    vector<Position> result;
    int direction = (owner == WHITE ? 1: -1);
    int start_rank = (owner == WHITE ? 1: 6);

    auto file = current_position.getFile();
    auto rank = current_position.getRank();

    Position default_next_position= Position(file + 0,rank + direction);
    if(isInBoard(default_next_position) && 
       board[default_next_position.getFile()][default_next_position.getRank()] == nullptr) {
        result.push_back(default_next_position);

        
        //double move: 앞이 비어있다는 건 여기서 확정임.
        if(rank == start_rank) {
            Position double_next_position= Position(file + 0,rank + direction*2);
            if(isInBoard(double_next_position) && board[double_next_position.getFile()][double_next_position.getRank()] == nullptr) {
                result.push_back(double_next_position);
            }
        }
    }


    // attack move
    for(auto attack_moves : array{array{1,direction}, array{-1,direction}}) {
        Position attack_next_position= Position(file + attack_moves[0], rank + attack_moves[1]);
        if(isInBoard(attack_next_position) && isAttackable(board, attack_next_position, owner)) {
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