#ifndef MISC_H_
#define MISC_H_

const int kSize = 9;
const int kBarSize = kSize - 1;
const int kBoardSize = kSize * kSize;
const int kInf = 9999;

enum Direction {
    Up, Right, Down, Left
};

using score_t = int;

enum class MoveType {
    Move, Horizontal, Vertical
};

struct move_t {
    MoveType type;
    int x, y;
};

struct data_t {
    score_t score;
    move_t move;
};

struct distance_t {
    int a, b;
};

#endif // MISC_H_
