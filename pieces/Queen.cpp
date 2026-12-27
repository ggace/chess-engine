#include "Queen.hpp"

Queen::Queen(Color owner): Piece(owner){
    type = QUEEN;
}


vector<Position> Queen::getPossibleMovement(array<array<unique_ptr<Piece>,8>, 8> &board, Position current_position) {
    vector<Position> result;

    int rank = current_position.getRank();
    int file = current_position.getFile();

    int next = 1;
    vector<array<int, 2>> directions = {
        { 0, 1},
        { 1 ,1},
        { 1, 0},
        { 1,-1}
    };
    for(auto [dfile, drank] : directions) {
        for(int way : {1,-1}) {
            for(int dt = 1; ; dt++) {
                auto next_position = Position(file + dfile*dt*way, rank + drank*dt*way);
                if(isInBoard(next_position) && board[next_position.getFile()][next_position.getRank()] == nullptr) {
                    result.push_back(next_position);
                    continue;
                }
                else if(isAttackable(board, next_position, owner)) {
                    result.push_back(next_position);
                    break;
                }
                break;
            }
        }
    }

    return result;
}

// TODO: 단순히 getPossibleMovement에서 볼거임?
bool Queen::isPossibleMovement(array<array<unique_ptr<Piece>,8>, 8> &board, Position current_position, Position next_position) {
    return true;
}