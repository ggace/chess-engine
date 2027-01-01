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

void Board::movePiece(PossibleMovement possibleMovement) {
    Position from = possibleMovement.from;
    Position to   = possibleMovement.to;

    if(possibleMovement.isCastle) {
        Piece* king = getPieceByPosition(from);
        doCastling(king->getOwner(), (to.getFile() - from.getFile()) == 2 ? KING_SIDE: QUEEN_SIDE);
        return; 
    }
    if(possibleMovement.isEnpassant) {
        doEnpassant(possibleMovement.from, possibleMovement.to);
        return;
    }

    unique_ptr<Piece> piece = movePieceByPosition(from);
    if(piece == nullptr) return;
    unique_ptr<Piece> captured = movePieceByPosition(to);
    if(piece == nullptr) {
        return;
    }
    piece.get()->increaseCount();
    
    if(captured == nullptr) 
        movelogs.push_back(MoveLog(piece.get(), from, to, nullptr, false, false));
    else 
        movelogs.push_back(MoveLog(piece.get(), from, to, move(captured), false, false));

    board[to.getFile()][to.getRank()] = move(piece);

}

string Board::toStringMoveLogs() {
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
    unique_ptr<Piece> piece   = movePieceByPosition(to);

    if(movelogs.back().isCastling) {
        piece.get()->decreaseCount();
        board[from.getFile()][from.getRank()] = move(piece);
        if(to.getFile() - from.getFile() == 2) {
            unique_ptr<Piece> rook = movePieceByPosition(Position(5,from.getRank()));
            board[7][from.getRank()] = move(rook);
        }
        else {
            unique_ptr<Piece> rook = movePieceByPosition(Position(3,from.getRank()));
            board[0][from.getRank()] = move(rook);
        }
        
        movelogs.pop_back();
        return;
    }
    if(movelogs.back().isEnPassant) {
        piece.get()->decreaseCount();
        board[from.getFile()][from.getRank()] = move(piece);
        
        board[to.getFile()][from.getRank()] = move(movelogs.back().captured);
        
        movelogs.pop_back();
        return;
    }

    unique_ptr<Piece> capture = move(movelogs.back().captured);
    
    piece.get()->decreaseCount();

    board[to.getFile()][to.getRank()] = move(capture);
    board[from.getFile()][from.getRank()] = move(piece);

    movelogs.pop_back();
}

vector<PossibleMovement> Board::getPossibleMoves(Color turn) {
    // 각각마다 가능한 기본 규칙.
    vector<PossibleMovement> positions;
    for(int i = 0; i < 8; i++) {
        for(int j = 0;j < 8; j++) {
            Position cur_position = Position(j,i);
            Piece* piece = getPieceByPosition(cur_position);
            if(piece == nullptr || piece->getOwner() != turn) continue;

            vector<Position> cur_piece_legal_moves = piece->getPossibleMovement(board, cur_position);
            for(auto legal_move : cur_piece_legal_moves) {
                positions.push_back(PossibleMovement(piece->getType(), cur_position, legal_move, false, false));
            }
        }
    }

    // castling
    int king_rank = turn == WHITE ? 0 : 7;
    if(isCastlable(turn, KING_SIDE)) {
        positions.push_back(PossibleMovement(KING, Position(4,king_rank), Position(6,king_rank), true, false));
    }
    if(isCastlable(turn, QUEEN_SIDE)) {
        positions.push_back(PossibleMovement(KING, Position(4,king_rank), Position(2,king_rank), true, false));
    }

    // enpassant
    if(!movelogs.empty() &&
        movelogs.back().piece->getType() == PAWN && 
        (
            movelogs.back().to.getRank() - movelogs.back().from.getRank() == 2 ||
            movelogs.back().to.getRank() - movelogs.back().from.getRank() == -2
        )
    ) {
        Position lastPawnPosition = movelogs.back().to;
        
        Position leftPosition = Position(lastPawnPosition.getFile()-1, lastPawnPosition.getRank());
        Position rightPosition = Position(lastPawnPosition.getFile()+1, lastPawnPosition.getRank());

        Piece* leftPiece = isInBoard(leftPosition) ? getPieceByPosition(leftPosition) : nullptr;
        Piece* rightPiece = isInBoard(rightPosition) ? getPieceByPosition(rightPosition) : nullptr;

        int direction = (turn == WHITE ? 1: -1);
        if(isInBoard(leftPosition) && 
            leftPiece != nullptr &&
            leftPiece->getType() == PAWN &&  
            leftPiece->getOwner() == turn
        ) {
            positions.push_back(PossibleMovement(PAWN, leftPosition, Position(lastPawnPosition.getFile(), lastPawnPosition.getRank() + direction), false, true));
        }
        if(isInBoard(rightPosition) && 
            rightPiece != nullptr &&
            rightPiece->getType() == PAWN &&  
            rightPiece->getOwner() == turn
        ) {
            positions.push_back(PossibleMovement(PAWN, rightPosition, Position(lastPawnPosition.getFile(), lastPawnPosition.getRank() + direction), false, true));
        }
    }

    return positions;
}

bool Board::isAttacked(Color opposite, Position position) {
    int file = position.getFile();
    int rank = position.getRank();

    vector<array<int, 2>> knight_direction = {
        { 1, 2},{ 2, 1},
        { 2,-1},{ 1,-2},
        {-1,-2},{-2,-1},
        {-2, 1},{-1, 2}
    };
    vector<array<int, 2>> bishop_direction = {
        { 1, 1},{ 1,-1},{-1,-1},{-1, 1}
    };
    vector<array<int, 2>> rook_direction = {
        { 1, 0},{ 0, 1},{-1, 0},{ 0,-1}
    };
    // cout << "knight\n";
    for(auto [dfile, drank] : knight_direction) {
        Position attack_position = Position(file+dfile, rank+drank);
        if(!isInBoard(attack_position)) continue;

        Piece* piece = getPieceByPosition(attack_position);
        if(piece == nullptr) continue;
        if(piece->getType() == KNIGHT && piece->getOwner() == opposite) return true;
    }
    // cout << "bishop\n";
    for(auto [dfile, drank] : bishop_direction) {
        for(int dt = 1; ; dt++) {
            Position attack_position = Position(file + dfile*dt, rank + drank*dt);
            if(!isInBoard(attack_position)) break;

            Piece* piece = getPieceByPosition(attack_position);
            if(piece == nullptr) continue;

            Type type = piece->getType();
            Color owner = piece->getOwner();
            if(owner == opposite && (type == BISHOP || type == QUEEN)) return true;
            else break;
        }
    }
    // cout << "rook\n";
    for(auto [dfile, drank] : rook_direction) {
        for(int dt = 1; ; dt++) {
            Position attack_position = Position(file + dfile*dt, rank + drank*dt);
            if(!isInBoard(attack_position)) break;

            Piece* piece = getPieceByPosition(attack_position);
            if(piece == nullptr) continue;

            Type type = piece->getType();
            Color owner = piece->getOwner();
            if(owner == opposite && (type == ROOK || type == QUEEN)) return true;
            else break;
        }
    }
    int pawn_way = opposite == WHITE ? -1 : 1;
    for(int dfile : {1,-1}) {
        Position attack_position = Position(file + dfile, rank + pawn_way);
        if(!isInBoard(attack_position)) continue;
        Piece* piece = getPieceByPosition(attack_position);
        if(piece == nullptr) continue;
        Type type = piece->getType();
        Color owner = piece->getOwner();
        if(type == PAWN && owner == opposite) return true;
    }
    for(int i = -1; i <= 1; i++) {
        for(int j = -1; j <= 1; j++) {
            if(i == 0 && j == 0) continue;
            Position attack_position = Position(file + i, rank + j);
            if(!isInBoard(attack_position)) continue;
            Piece* piece = getPieceByPosition(attack_position);
            if(piece == nullptr) continue;
            if(piece->getType() == KING && piece->getOwner() == opposite) return true;
        }
    }

    return false;
}

bool Board::isChecked(Color turn) {
    for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            Position position = Position(i,j);
            Piece* piece = getPieceByPosition(position);
            if(piece == nullptr) continue;
            if(piece->getOwner() == turn && piece->getType() == KING) {
                Color opposite = turn == WHITE ? BLACK:WHITE;
                return isAttacked(opposite, position);
            }
        }
    }
    return false;
}

bool Board::isMoveAndChecked(Color turn, PossibleMovement possible_move) {
    movePiece(possible_move);
    bool result = isChecked(turn);
    unmovePiece();
    return result;
}

vector<PossibleMovement> Board::getLegalMoves(Color turn) {
    vector<PossibleMovement> possible_moves = getPossibleMoves(turn);
    
    vector<PossibleMovement> result;
    for(auto possible_move : possible_moves) {
        if(!isMoveAndChecked(turn, possible_move)) result.push_back(possible_move);
    }

    return result;
}

bool Board::isCheckMate(Color turn) {
    return isChecked(turn) && getLegalMoves(turn).empty();
}

bool Board::isCastlable(Color turn, Side side) {
    int king_rank = turn == WHITE ? 0 : 7;
    Piece* king = getPieceByPosition(Position(4, king_rank));

    Piece *rook, *knight, *bishop, *queen;
    if(side == KING_SIDE) {
        rook = getPieceByPosition(Position(7,king_rank));
        knight = getPieceByPosition(Position(6,king_rank));
        bishop = getPieceByPosition(Position(5,king_rank));

        return (knight == nullptr && // 나이트 없고, 비숍없고, 룩 있고, 킹 있고
            bishop == nullptr && 
            rook != nullptr && 
            king != nullptr &&
            rook->getCount() == 0 && //룩이랑 킹 움직인적 없고
            king->getCount() == 0 &&
            !isAttacked(turn == WHITE ? BLACK : WHITE, Position(6,king_rank)) && // king 공격 안당했고, 그 사이 길 공격 안당하고 있다.
            !isAttacked(turn == WHITE ? BLACK : WHITE, Position(5,king_rank)) &&
            !isAttacked(turn == WHITE ? BLACK : WHITE, Position(4, king_rank))
        );
    }
    else {
        rook = getPieceByPosition(Position(0,king_rank));
        knight = getPieceByPosition(Position(1,king_rank));
        bishop = getPieceByPosition(Position(2,king_rank));
        queen =getPieceByPosition(Position(3,king_rank));

        return (knight == nullptr && // 나이트 없고, 비숍없고, 퀸 없고, 룩 있고, 킹 있고
            bishop == nullptr && 
            queen == nullptr && 
            rook != nullptr && 
            king != nullptr &&
            rook->getCount() == 0 && // 룩이랑 킹 움직인적 없고
            king->getCount() == 0 &&
            !isAttacked(turn == WHITE ? BLACK : WHITE, Position(2,king_rank)) && // king 공격 안당했고, 그 사이 길 공격 안당하고 있다.
            !isAttacked(turn == WHITE ? BLACK : WHITE, Position(3,king_rank)) &&
            !isAttacked(turn == WHITE ? BLACK : WHITE, Position(4,king_rank))
        );
    }
}

void Board::doCastling(Color turn, Side side) {
    int king_rank = turn == WHITE ? 0 : 7;
    if(isCastlable(turn, side)) {
        unique_ptr<Piece> king = movePieceByPosition(Position(4, king_rank));
        unique_ptr<Piece> rook;
        king.get()->increaseCount();
        if(side == KING_SIDE) {
            rook = movePieceByPosition(Position(7,king_rank));
            movelogs.push_back(MoveLog(king.get(), Position(4,king_rank), Position(6,king_rank), nullptr, false, false));

            board[6][king_rank] = move(king);
            board[5][king_rank] = move(rook);
        }
        else {
            rook = movePieceByPosition(Position(0,king_rank));
            movelogs.push_back(MoveLog(king.get(), Position(4,king_rank), Position(2,king_rank), nullptr, false, false));

            board[2][king_rank] = move(king);
            board[3][king_rank] = move(rook);
        }

        
    }
}

void Board::doEnpassant(Position from, Position to) {
    unique_ptr<Piece> attackPawn = movePieceByPosition(from);
    unique_ptr<Piece> capturePawn = movePieceByPosition(Position(to.getFile(), from.getRank()));
    attackPawn->increaseCount();
    movelogs.push_back(MoveLog(attackPawn.get(), from, to, move(capturePawn), true, false));

    board[to.getFile()][to.getRank()] = move(attackPawn);
}