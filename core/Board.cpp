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

unique_ptr<Piece> Board::movePieceByPosition(Position position) {
    return move(board[position.getFile()][position.getRank()]);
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
                char tmpType = typeToString(piece->getType())[0];
                result += (piece->getOwner() == BLACK) ? tolower(tmpType) : tmpType;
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

string Board::boardToString() {
    string result = "";
    for(int i = 7; i >= 0; i--) {
        result += to_string(i+1) + " ";
        for(int j = 0; j < 8; j++) {
            Piece* piece = getPieceByPosition(Position(j,i));
            if(piece == nullptr){
                result += " # ";
                continue;
            }
            char type = typeToString(piece -> getType())[0];
            result += string(" ") + string(1,piece->getOwner() == BLACK ? tolower(type) : type) + string(" ");
        }
        result += "\n";
    }
    result += "   a  b  c  d  e  f  g  h\n";
    return result;
}

void Board::movePiece(Position from, Position to) {
    unique_ptr<Piece> piece = movePieceByPosition(from);
    if(piece == nullptr) return;
    unique_ptr<Piece> captured = movePieceByPosition(to);
    if(piece == nullptr) {
        return;
    }
    
    if(captured == nullptr) 
        movelogs.push_back(MoveLog(piece.get(), from, to, nullptr, false, false));
    else 
        movelogs.push_back(MoveLog(piece.get(), from, to, move(captured), false, false));

    board[to.getFile()][to.getRank()] = move(piece);

}

string Board::getMoveLogs() {
    string result = "";
    for(size_t i = 0; i < movelogs.size(); i++) {
        if(!result.empty()) result += " -> ";
        result += movelogs[i].toHumanReadable();
    }
    return result;
}

void Board::unmovePiece() {
    if(movelogs.empty()) return;
    Position from = movelogs.back().from;
    Position to   = movelogs.back().to;
    unique_ptr<Piece> capture = move(movelogs.back().captured);
    unique_ptr<Piece> piece   = movePieceByPosition(to);

    board[to.getFile()][to.getRank()] = move(capture);
    board[from.getFile()][from.getRank()] = move(piece);

    movelogs.pop_back();
}

vector<pair<Type, Position>> Board::getPossibleMoves(Color turn) {
    vector<pair<Type, Position>> positions;
    for(int i = 0; i < 8; i++) {
        for(int j = 0;j < 8; j++) {
            Position cur_position = Position(j,i);
            Piece* piece = getPieceByPosition(cur_position);
            if(piece == nullptr || piece->getOwner() != turn) continue;

            vector<Position> cur_piece_legal_moves = piece->getPossibleMovement(board, cur_position);
            for(auto legal_move : cur_piece_legal_moves) {
                positions.push_back(make_pair(piece->getType(), legal_move));
            }
        }
    }

    return positions;
}

bool Board::isChecked(Color turn) {
    vector<pair<Type, Position>> legal_moves = getPossibleMoves(turn == WHITE ? BLACK : WHITE);

    for(auto legal_move : legal_moves) {
        Position next_position = legal_move.second;
        Piece* target = getPieceByPosition(next_position);
        if(target != nullptr && target->getType() == KING && target->getOwner() == turn) {
            return true;
        }
    }
    return false;
}

bool Board::isMoveAndChecked(Color turn, Position position) {
    vector<pair<Type, Position>> legal_moves = getPossibleMoves(turn == WHITE ? BLACK : WHITE);

    for(auto legal_move : legal_moves) {
        Position next_position = legal_move.second;
        if(next_position.getFile() == position.getFile() && next_position.getRank() && position.getRank()) {
            return true;
        }
    }
    return false;
}

vector<pair<Type, Position>> Board::getLegalMoves(Color turn) {
    if(!isChecked(turn)) return getPossibleMoves(turn);

    vector<pair<Type, Position>> result;
    for(int i = 0;i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            Position position = Position(j,i);
            Piece* piece = getPieceByPosition(position);
            if(piece != nullptr && piece->getType() == KING && piece->getOwner() == turn) {
                auto cur_piece_legal_moves= piece->getPossibleMovement(board, position);
                for(auto legal_move : cur_piece_legal_moves) {
                    if(!isMoveAndChecked(turn, legal_move)) result.push_back(make_pair(piece->getType(), legal_move));
                }
            }
        }
    }
   
    return result;
}

bool Board::isCheckMate(Color turn) {
    if(!isChecked(turn)) return false;

    vector<pair<Type, Position>> result;
    for(int i = 0;i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            Position position = Position(j,i);
            Piece* piece = getPieceByPosition(position);
            if(piece != nullptr && piece->getType() == KING && piece->getOwner() == turn) {
                auto cur_piece_legal_moves= piece->getPossibleMovement(board, position);
                for(auto legal_move : cur_piece_legal_moves) {
                    if(!isMoveAndChecked(turn, legal_move)) result.push_back(make_pair(piece->getType(), legal_move));
                }
            }
        }
    }
   
    return result.empty();
}

