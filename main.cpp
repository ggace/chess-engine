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
        board.movePiece(m);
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

    cout << perft(board, 5, WHITE) << "\n";
    

    // board.movePiece(PossibleMovement(PAWN, Position(4,1), Position(4,3), false, false));
    // board.movePiece(PossibleMovement(KNIGHT, Position(1,7), Position(2,5), false, false));
    // board.movePiece(PossibleMovement(PAWN, Position(4,3), Position(4,4), false, false));
    // board.movePiece(PossibleMovement(PAWN, Position(3,6), Position(3,4), false, false));
    // board.movePiece(PossibleMovement(PAWN, Position(4,4), Position(3,5), false, true));
    // board.unmovePiece();

    // auto legal_moves = board.getLegalMoves(WHITE);
    // for(auto legal_move : legal_moves) {
    //     cout << typeToString(legal_move.type) << legal_move.from.toString() << legal_move.to.toString() << " ";
    // }
    // cout << "\n";
    // cout << board.boardToString() << "\n";
    // cout << board.boardToStringFen() << "\n";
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