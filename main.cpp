#include "./util/Util.hpp"
#include "./core/Board.hpp"
#include "./util/MoveLog.hpp"
#include "./pieces/Piece.hpp"
#include <cstdlib>
#include <thread>
#include <chrono>

void waitAndClear() {
    cout.flush();

    this_thread::sleep_for(chrono::milliseconds(1000));

    system("clear");
}

int main() {
    Board board = Board();

    board.movePiece(Position(4,1), Position(4,3));
    board.movePiece(Position(4,6), Position(4,4));
    board.movePiece(Position(6,0), Position(5,2));
    board.movePiece(Position(1,7), Position(2,5));

    cout << board.getMoveLogs() <<"\n";
    cout << board.boardToString() << "\n";

    board.unmovePiece();

    cout << board.getMoveLogs() <<"\n";
    cout << board.boardToString() << "\n";

    return 0;
}