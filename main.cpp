#include "./util/Util.hpp"
#include "./core/Board.hpp"

int main() {

    Board board = Board();

    cout << board.boardToStringFen() << endl;
    return 0;
}