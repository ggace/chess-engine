#include "Piece.hpp"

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