#include "Position.hpp"

Position::Position(int file, int rank) {
    if(file < 0 || file > 7 || rank < 0 || rank > 7) {
        position = -1;
        return;
    }
    position = file * 8 + rank;
}

void Position::setPosition(int file, int rank) {
    if(file < 0 || file > 7 || rank < 0 || rank > 7) {
        return;
    }
    position = file * 8 + rank;
}

int Position::getFile() {
    return position / 8;
}
int Position::getRank() {
    return position % 8;
}

void Position::setFile(int file) {
    if(file < 0 || file > 7) {
        return;
    }
    int rank = position % 8;
    position = file * 8 + rank;
}
void Position::setRank(int rank) {
    if(rank < 0 || rank > 7) {
        return;
    }
    int file = position / 8;
    position = file * 8 + rank;
}

string Position::toString() {
    int file = position / 8;
    int rank = position % 8;
    string result(1, (char)(file + 'a'));
    result += (char)(rank+'1');
    return result;
}