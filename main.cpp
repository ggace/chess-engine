#include "./util/Util.hpp"
#include "./core/Board.hpp"
#include "./util/MoveLog.hpp"

int main() {
    Piece* piece = new King(WHITE);
    auto log = MoveLog(piece, Position(4,0), Position(2,0), nullptr, false, false);
    cout << log.toHumanReadable() << "\n";
    delete piece;
    return 0;
}