#include "Piece.hpp"

bool isAttackable(array<array<unique_ptr<Piece>,8>, 8> &board, Position attackPosition, Color turn) {
    auto file = attackPosition.getFile();
    auto rank = attackPosition.getRank();
    return isInBoard(attackPosition) && board[file][rank] != nullptr && board[file][rank]->getOwner() != turn;
}

Piece::Piece(Color own) : owner(own) {}

// getter
Type Piece::getType() const {
    return type;
}
Color Piece::getOwner() const {
    return owner;
}

string Piece::toString() {
    return "{\n" \
        "'type': '" + typeToString(type) + "',\n" \
        "'owner': '" + turnToString(owner) + "', \n" \
    "}";
}