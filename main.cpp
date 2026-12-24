#include "./util/Util.hpp"
#include "./core/Board.hpp"
#include "./util/MoveLog.hpp"

int main() {
    Piece* piece = new Queen(WHITE);
    unique_ptr piece2 = make_unique< Queen>(WHITE);
    auto log = MoveLog(piece, Position(4,0), Position(2,0), piece2.get(), false, false);
    cout << log.toHumanReadable() << "\n";
    delete piece;
    return 0;
}