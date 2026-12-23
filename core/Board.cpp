#include "Board.hpp"

Board::Board() {
    initialize();
}

void Board::initialize() {
    for(int rank = 0; rank < 8; rank++) {
        for(int file = 0; file < 8; file++) {
            board[file][rank] = nullptr;
        }
    }

    board[0][0] = new Rook( WHITE );
    board[1][0] = new Knight( WHITE );
    board[2][0] = new Bishop( WHITE );
    board[3][0] = new Queen( WHITE );
    board[4][0] = new King( WHITE );
    board[5][0] = new Bishop( WHITE );
    board[6][0] = new Knight( WHITE );
    board[7][0] = new Rook( WHITE );
    
    board[0][7] = new Rook( BLACK );
    board[1][7] = new Knight( BLACK );
    board[2][7] = new Bishop( BLACK );
    board[3][7] = new Queen( BLACK );
    board[4][7] = new King( BLACK );
    board[5][7] = new Bishop( BLACK );
    board[6][7] = new Knight( BLACK );
    board[7][7] = new Rook( BLACK );

    for(int file = 0; file < 8; file++) {
        board[file][1] = new Pawn( WHITE );
    }
    for(int file = 0; file < 8; file++) {
        board[file][6] = new Pawn( BLACK );
    }
}

Board::~Board() {
    for(int rank = 0; rank < 8; rank++) {
        for(int file = 0; file < 8; file++) {
            delete board[file][rank];
        }
    }
}

Piece* Board::getPieceByPosition(Position position) {
    return board[position.getFile()][position.getRank()];
}

string Board::boardToStringFen() {
    string result = "";
    for(int rank = 7; rank >= 0; rank--) {
        int empty_count = 0;
        for(int file = 0; file < 8; file++) {
            Piece* piece = board[file][rank];
            if(piece == nullptr) {
                empty_count++;
            } else {
                if(empty_count > 0) {
                    result += to_string(empty_count);
                    empty_count = 0;
                }
                result += typeToString(piece->getType());
            }
        }
        if(empty_count > 0) {
            result += to_string(empty_count);
        }
        if(rank != 0) {
            result += "/";
        }
    }
    return result;
}