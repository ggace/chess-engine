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

    board[0][0] = make_unique<Rook>( WHITE );
    board[1][0] = make_unique<Knight>( WHITE );
    board[2][0] = make_unique<Bishop>( WHITE );
    board[3][0] = make_unique<Queen>( WHITE );
    board[4][0] = make_unique<King>( WHITE );
    board[5][0] = make_unique<Bishop>( WHITE );
    board[6][0] = make_unique<Knight>( WHITE );
    board[7][0] = make_unique<Rook>( WHITE );
    board[0][7] = make_unique<Rook>( BLACK );
    board[1][7] = make_unique<Knight>( BLACK );
    board[2][7] = make_unique<Bishop>( BLACK );
    board[3][7] = make_unique<Queen>( BLACK );
    board[4][7] = make_unique<King>( BLACK );
    board[5][7] = make_unique<Bishop>( BLACK );
    board[6][7] = make_unique<Knight>( BLACK );
    board[7][7] = make_unique<Rook>( BLACK );

    for(int file = 0; file < 8; file++) {
        board[file][1] = make_unique<Pawn>( WHITE );
    }
    for(int file = 0; file < 8; file++) {
        board[file][6] = make_unique<Pawn>( BLACK );
    }
}


Piece* Board::getPieceByPosition(Position position) {
    return board[position.getFile()][position.getRank()].get();
}

string Board::boardToStringFen() {
    string result = "";
    for(int rank = 7; rank >= 0; rank--) {
        int empty_count = 0;
        for(int file = 0; file < 8; file++) {
            Piece* piece = board[file][rank].get();
            if(piece == nullptr) {
                empty_count++;
            } else {
                if(empty_count > 0) {
                    result += to_string(empty_count);
                    empty_count = 0;
                }
                char pieceType = typeToString(piece->getType()).c_str()[0];
                if(piece->getOwner() == BLACK) {
                    pieceType += 'a'-'A';
                }
                result += string(1,pieceType);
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