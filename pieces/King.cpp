#include "King.hpp"

King::King(Color owner) : Piece(owner) {
    type = KING;
}

vector<Position> King::getPossibleMovement(array<array<unique_ptr<Piece>,8>, 8> &board, Position current_position) {
    vector<Position> result;

    int rank = current_position.getRank();
    int file = current_position.getFile();

    for(int i = -1; i <= 1; i++) {
        for(int j = -1; j <= 1; j++) {
            if(i == 0 && j == 0) continue;

            auto next_position = Position(file + i, rank + j);
            if(isInBoard(next_position) && 
               (board[next_position.getFile()][next_position.getRank()] == nullptr ||
               isAttackable(board, next_position, owner))) {
                result.push_back(next_position);
            }
        }
    }
    
    //TODO: Castling

    return result;
}

// TODO: 단순히 getPossibleMovement에서 볼거임?
bool King::isPossibleMovement(array<array<unique_ptr<Piece>,8>, 8> &board, Position current_position, Position next_position) {
    return true;
}