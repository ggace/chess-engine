#include "Knight.hpp"

Knight::Knight(Color owner) : Piece(owner) {
    type = KNIGHT;
}

vector<Position> Knight::getPossibleMovement(array<array<unique_ptr<Piece>,8>, 8> &board, Position current_position) {
    vector<Position> result;

    int rank = current_position.getRank();
    int file = current_position.getFile();

    vector<pair<int, int>> moves = {
        {1, 2}, {1, -2}, {-1, 2}, {-1, -2},
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1}
    };
    for(auto move : moves) {
        auto next_position = Position(file + move.first, rank + move.second);
        if(isInBoard(next_position) && 
           (board[next_position.getFile()][next_position.getRank()] == nullptr ||
           isAttackable(board, next_position, owner))) {
            result.push_back(next_position);
        }
    }


    return result;
}

// TODO: 단순히 getPossibleMovement에서 볼거임?
bool Knight::isPossibleMovement(array<array<unique_ptr<Piece>,8>, 8> &board, Position current_position, Position next_position) {
    return true;
}