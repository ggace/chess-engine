#include "./util/Util.hpp"
#include "./core/Board.hpp"
#include "./util/MoveLog.hpp"

int main() {
    Queen* piece = new Queen(WHITE);
    Rook* piece2 = new Rook(WHITE);
    auto log = MoveLog(piece, Position(0,0), Position(1,0), piece2, false, false);
    cout << log.toHumanReadable() << "\n";
    delete piece;
    delete piece2;
    return 0;
}