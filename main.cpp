#include "./util/Util.hpp"
#include "./core/Board.hpp"
#include "./util/MoveLog.hpp"
#include "./pieces/Piece.hpp"
#include <cstdlib>
#include <thread>
#include <chrono>

// void waitAndClear() {
//     cout.flush();

//     this_thread::sleep_for(chrono::milliseconds(5));

//     system("clear");
// }
long perft(Board &board, int depth, Color turn) {
    if(depth == 0) return 1;
    long count = 0;
    for(auto m : board.getLegalMoves(turn)) {
        if(m.isCastle) {
            board.doCastling(turn, (m.to.getFile() - m.from.getFile()) == 2 ? KING_SIDE: QUEEN_SIDE);
            count += perft(board, depth - 1, turn == WHITE ? BLACK : WHITE);
            board.unmovePiece();
            continue;
        }
        board.movePiece(m.from, m.to);
        // cout << board.boardToString() << "\n";
        // waitAndClear();
        count += perft(board, depth - 1, turn == WHITE ? BLACK : WHITE);
        board.unmovePiece();
        // cout << board.boardToString() << "\n";
        // waitAndClear();
    }
    return count;
}

int main() {
    Board board = Board();

    // cout << perft(board, 5, WHITE) << "\n";
    

    board.movePiece(Position(4,1), Position(4,3));
    board.movePiece(Position(1,7), Position(2,5));
    board.movePiece(Position(4,3), Position(4,4));
    board.movePiece(Position(3,6), Position(3,4));
    // board.movePiece(Position(6,0), Position(5,2));
    // board.movePiece(Position(5,0), Position(1,4));
    // board.movePiece(Position(0,6), Position(0,5));
    // board.movePiece(Position(1,4), Position(0,3));
    // board.movePiece(Position(1,6), Position(1,4));
    // board.movePiece(Position(0,3), Position(1,2));
    // board.movePiece(Position(2,7), Position(1,6));
    // board.doCastling(WHITE, KING_SIDE);
    // board.movePiece(Position(3,7), Position(4,6));
    // board.movePiece(Position(1,0), Position(2,2));
    // board.doCastling(BLACK, QUEEN_SIDE);
    // board.unmovePiece();

    auto legal_moves = board.getLegalMoves(BLACK);
    for(auto legal_move : legal_moves) {
        cout << typeToString(legal_move.type) << legal_move.from.toString() << legal_move.to.toString() << " ";
    }
    cout << "\n";
    cout << board.boardToString() << "\n";
    cout << board.boardToStringFen() << "\n";
    // cout << (int)board.isCastlable(BLACK, QUEEN_SIDE) << "\n";

    // cout << board.toStringMoveLogs() <<"\n";
    
    // cout << to_string(board.isChecked(BLACK)) << "\n";
    // cout << to_string(board.isCheckMate(BLACK)) << "\n";
    

    // for(int i = 0; i < 8; i++) {
    //     for(int j = 0; j < 8; j++) {
    //         Piece* piece = board.getPieceByPosition(Position(i,j));
    //         if(piece == nullptr) continue;
    //         cout << "(" << i << "," << j << ") : " << piece->toString() << "\n";
    //     }
    // }

    return 0;
}