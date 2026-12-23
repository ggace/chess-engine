#include "Queen.hpp"

Queen::Queen(Color owner): Piece(owner){
    type = QUEEN;
}


vector<Position> Queen::getPossibleMovement(array<array<unique_ptr<Piece>,8>, 8> &board, Position current_position) {
    vector<Position> result;

    int rank = current_position.getRank();
    int file = current_position.getFile();

    bool downright = true, downleft = true, upright = true, upleft = true;
    bool uprank = true, downrank = true, upfile = true, downfile = true;
    int next = 1;
    while(downright || downleft || upright || upleft) {

        if(downright) {
            auto next_position = Position(file + next, rank + next);
            if(isInBoard(next_position) && board[next_position.getFile()][next_position.getRank()] == nullptr) {
                result.push_back(next_position);
            } else {
                downright = false;
            }
        }
        if(downleft) {
            auto next_position = Position(file - next, rank + next);
            if(isInBoard(next_position) && board[next_position.getFile()][next_position.getRank()] == nullptr) {
                result.push_back(next_position);
            } else {
                downleft = false;
            }
        }
        if(upright) {
            auto next_position = Position(file + next, rank - next);
            if(isInBoard(next_position) && board[next_position.getFile()][next_position.getRank()] == nullptr) {
                result.push_back(next_position);
            } else {        
                upright = false;
            }
        }
        if(upleft) {
            auto next_position = Position(file - next, rank - next);
            if(isInBoard(next_position) && board[next_position.getFile()][next_position.getRank()] == nullptr) {
                result.push_back(next_position);
            } else {
                upleft = false;
            }
        }
        if(uprank) {
            auto next_position = Position(file, rank + next);
            if(isInBoard(next_position) && board[next_position.getFile()][next_position.getRank()] == nullptr) {
                result.push_back(next_position);
            } else {
                uprank = false;
            }
        }
        if(downrank) {
            auto next_position = Position(file, rank - next);
            if(isInBoard(next_position) && board[next_position.getFile()][next_position.getRank()] == nullptr) {
                result.push_back(next_position);
            } else {
                downrank = false;
            }
        }
        if(upfile) {
            auto next_position = Position(file + next, rank);
            if(isInBoard(next_position) && board[next_position.getFile()][next_position.getRank()] == nullptr) {
                result.push_back(next_position);
            } else {        
                upfile = false;
            }
        }
        if(downfile) {
            auto next_position = Position(file - next, rank);
            if(isInBoard(next_position) && board[next_position.getFile()][next_position.getRank()] == nullptr) {
                result.push_back(next_position);
            } else {
                downfile = false;
            }
        }

        next++;
    }

    return result;
}

// TODO: 단순히 getPossibleMovement에서 볼거임?
bool Queen::isPossibleMovement(array<array<unique_ptr<Piece>,8>, 8> &board, Position current_position, Position next_position) {
    return true;
}