#include "Piece.hpp"

bool isAttackable(array<array<unique_ptr<Piece>,8>, 8> &board, Position attackPosition, Color turn) {
    auto file = attackPosition.getFile();
    auto rank = attackPosition.getRank();
    return isInBoard(attackPosition) && board[file][rank] != nullptr && board[file][rank]->getOwner() != turn;
}

Piece::Piece(Color own) : owner(own), count(0) {}

// getter
Type Piece::getType() const {
    return type;
}
Color Piece::getOwner() const {
    return owner;
}

string Piece::toString() {
    return "{\n" \
        "\t'type': '" + typeToString(type) + "',\n" \
        "\t'owner': '" + turnToString(owner) + "', \n" \
        "\t'count': '" + to_string(count) + "', \n" \
    "}";
}

void Piece::increaseCount() {
    count++;
}
void Piece::decreaseCount() {
    if(count > 0) count--;
}
long long int Piece::getCount() {
    return count;
}