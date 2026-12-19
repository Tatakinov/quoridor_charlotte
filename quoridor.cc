#include "quoridor.h"

#include <algorithm>
#include <cassert>
#include <random>
#include <sstream>

#include <iostream>

#include "bit.h"

#define PRUNING

namespace {
    const int kFactorDistance = 1;
    const int kFactorBar = 1;

    std::bitset<kBoardSize> kWallRight(0);
    std::bitset<kBoardSize> kWallLeft(0);

    std::random_device rd;
    std::mt19937 mt(rd());

    inline uint64_t shiftl(uint64_t a) {
        return (a & 0xfefefefefefefefe) >> 1;
    }

    inline uint64_t shiftr(uint64_t a) {
        return (a & 0x7f7f7f7f7f7f7f7f) << 1;
    }

    inline uint64_t u64(size_t index) {
        return static_cast<uint64_t>(1) << index;
    }

    inline uint64_t slice(uint64_t a, size_t shift) {
        return (a >> (shift << 3)) & 0xff;
    }

    inline std::bitset<kBoardSize> up(std::bitset<kBoardSize>& p, std::bitset<kBoardSize>& nh, std::bitset<kBoardSize>& nv) {
        return (p >> 9) & nh;
    }

    inline std::bitset<kBoardSize> right(std::bitset<kBoardSize>& p, std::bitset<kBoardSize>& nh, std::bitset<kBoardSize>& nv) {
        return (p & kWallRight & nv) << 1;
    }

    inline std::bitset<kBoardSize> down(std::bitset<kBoardSize>& p, std::bitset<kBoardSize>& nh, std::bitset<kBoardSize>& nv) {
        return (p & nh) << 9;
    }

    inline std::bitset<kBoardSize> left(std::bitset<kBoardSize>& p, std::bitset<kBoardSize>& nh, std::bitset<kBoardSize>& nv) {
        return ((p & kWallLeft) >> 1) & nv;
    }

    int distance(std::bitset<kBoardSize>& b, std::bitset<kBoardSize>& nh, std::bitset<kBoardSize>& nv, size_t index) {
        std::bitset<kBoardSize> p(0);
        std::bitset<kBoardSize> prev(0);
        p.set(index);
        for (int i = 0; ((~prev) & b).any(); i++) {
            prev = b;
            if ((b & p).any()) {
                return i;
            }
            b |=
                ((b >> 9) & nh) |
                (((b & kWallLeft) >> 1) & nv) |
                ((b & nh) << 9) |
                ((b & kWallRight & nv) << 1);
        }
        return -1;
    }
}

void initialize() {
    for (int i = 0; i < kSize; i++) {
        kWallRight.set(kSize * i + 8);
        kWallLeft.set(kSize * i + 0);
    }
    kWallRight = ~kWallRight;
    kWallLeft = ~kWallLeft;
}

void Quoridor::initialize() {
    is_black_ = true;
    p_ = 76;
    o_ = 4;
    bar_p_ = 10;
    bar_o_ = 10;
    h_ = 0;
    v_ = 0;
}

bool Quoridor::valid() const {
    auto [d1, d2] = distance();
    return d1 >= 0 && d2 >= 0;
}

distance_t Quoridor::distance() const {
    std::bitset<kBoardSize> h(0), v(0);
    for (int i = 0; i < kBarSize; i++) {
        std::bitset<kBoardSize> h_slice(slice(h_, i));
        std::bitset<kBoardSize> v_slice(slice(v_, i));
        h ^= h_slice << (i * kSize);
        v ^= v_slice << (i * kSize);
    }
    assert((h & (h << 1)).none());
    assert((v & (v << 9)).none());
    auto nh = ~(h ^ (h << 1));
    auto nv = ~(v ^ (v << 9));
    int d1, d2;
    {
        std::bitset<kBoardSize> b(0);
        for (int i = 0; i < kSize; i++) {
            b.set(i);
        }
        d1 = ::distance(b, nh, nv, p_);
    }
    {
        std::bitset<kBoardSize> b(0);
        for (int i = 0; i < kSize; i++) {
            b.set(kBoardSize - kSize + i);
        }
        d2 = ::distance(b, nh, nv, o_);
    }
    if (is_black_) {
        return {d1, d2};
    }
    else {
        return {d2, d1};
    }
}

template<bool strict>
std::vector<move_t> Quoridor::generateMoves() const {
    std::bitset<kBoardSize> h(0), v(0);
    for (int i = 0; i < kBarSize; i++) {
        std::bitset<kBoardSize> h_slice(slice(h_, i));
        std::bitset<kBoardSize> v_slice(slice(v_, i));
        h ^= h_slice << (i * kSize);
        v ^= v_slice << (i * kSize);
    }
    assert((h & (h << 1)).none());
    assert((v & (v << 9)).none());
    auto nh = ~(h ^ (h << 1));
    auto nv = ~(v ^ (v << 9));
    std::vector<move_t> moves;
    std::bitset<kBoardSize> p(0), o(0);
    if (is_black_) {
        p.set(p_);
        o.set(o_);
    }
    else {
        p.set(o_);
        o.set(p_);
    }
    auto u = up(p, nh, nv);
    if (u.any()) {
        if ((u & o).any()) {
            if (up(u, nh, nv).any()) {
                moves.push_back({MoveType::Move, 0, -2});
            }
            else {
                if (right(u, nh, nv).any()) {
                    moves.push_back({MoveType::Move, 1, -1});
                }
                if (left(u, nh, nv).any()) {
                    moves.push_back({MoveType::Move, -1, -1});
                }
            }
        }
        else {
            moves.push_back({MoveType::Move, 0, -1});
        }
    }
    auto r = right(p, nh, nv);
    if (r.any()) {
        if ((r & o).any()) {
            if (right(r, nh, nv).any()) {
                moves.push_back({MoveType::Move, 2, 0});
            }
            else {
                if (up(r, nh, nv).any()) {
                    moves.push_back({MoveType::Move, 1, -1});
                }
                if (down(r, nh, nv).any()) {
                    moves.push_back({MoveType::Move, 1, 1});
                }
            }
        }
        else {
            moves.push_back({MoveType::Move, 1, 0});
        }
    }
    auto d = down(p, nh, nv);
    if (d.any()) {
        if ((d & o).any()) {
            if (down(d, nh, nv).any()) {
                moves.push_back({MoveType::Move, 0, 2});
            }
            else {
                if (right(d, nh, nv).any()) {
                    moves.push_back({MoveType::Move, 1, 1});
                }
                if (left(d, nh, nv).any()) {
                    moves.push_back({MoveType::Move, -1, 1});
                }
            }
        }
        else {
            moves.push_back({MoveType::Move, 0, 1});
        }
    }
    auto l = left(p, nh, nv);
    if (l.any()) {
        if ((l & o).any()) {
            if (left(l, nh, nv).any()) {
                moves.push_back({MoveType::Move, -2, 0});
            }
            else {
                if (up(l, nh, nv).any()) {
                    moves.push_back({MoveType::Move, -1, -1});
                }
                if (down(l, nh, nv).any()) {
                    moves.push_back({MoveType::Move, -1, 1});
                }
            }
        }
        else {
            moves.push_back({MoveType::Move, -1, 0});
        }
    }
    size_t bar = is_black_ ? (bar_p_) : (bar_o_);
    if (bar) {
        for (int x = 0; x < kBarSize; x++) {
            for (int y = 0; y < kBarSize; y++) {
                int index = y * kBarSize + x;
                if (!((h_ | shiftl(h_) | shiftr(h_) | v_) & u64(index))) {
                    if constexpr (strict) {
                        auto b = *this;
                        b.move({MoveType::Horizontal, x, y});
                        if (b.valid()) {
                            moves.push_back({MoveType::Horizontal, x, y});
                        }
                    }
                    else {
                        moves.push_back({MoveType::Horizontal, x, y});
                    }
                }
                if (!((v_ | (v_ << 8) | (v_ >> 8) | h_) & u64(index))) {
                    if constexpr (strict) {
                        auto b = *this;
                        b.move({MoveType::Vertical, x, y});
                        if (b.valid()) {
                            moves.push_back({MoveType::Vertical, x, y});
                        }
                    }
                    else {
                        moves.push_back({MoveType::Vertical, x, y});
                    }
                }
            }
        }
    }
    assert(moves.size());
    return moves;
}

template std::vector<move_t> Quoridor::generateMoves<true>() const;
template std::vector<move_t> Quoridor::generateMoves<false>() const;

score_t Quoridor::evaluate() const {
    auto [d1, d2] = distance();
    if (is_black_) {
        return (d2 - d1) * kFactorDistance + (bar_p_ - bar_o_) * kFactorBar;
    }
    else {
        return (d2 - d1) * kFactorDistance + (bar_o_ - bar_p_) * kFactorBar;
    }
}

score_t Quoridor::searchInternal(int depth, score_t alpha, score_t beta) const {
    if (isGameOver()) {
        return -kInf;
    }

    if (depth <= 0) {
        return evaluate();
    }

    auto [orig_p, orig_o] = distance();

    score_t ret = -kInf;
    for (auto m : generateMoves<false>()) {
        auto b = *this;
        b.move(m);
        auto [d_p, d_o] = b.distance();
        if (d_p < 0 || d_o < 0) {
            continue;
        }
        // pruning
#ifdef PRUNING
        if (m.type == MoveType::Move && orig_p <= d_o) {
            continue;
        }
        if (m.type == MoveType::Horizontal || m.type == MoveType::Vertical) {
            bool touch = false;
            uint64_t valid = 0;
            if (m.type == MoveType::Horizontal) {
                valid |= shiftl(shiftl(h_)) | shiftr(shiftr(h_));
                uint64_t v = shiftl(v_) | shiftr(v_);
                valid |= (v << 8) | (v >> 8);
            }
            else {
                valid |= (v_ << 16) | (v_ >> 16);
                uint64_t h = shiftl(h_) | shiftr(h_);
                valid |= (h << 8) | (h >> 8);
            }
            for (; valid; valid &= valid - 1) {
                if ((m.x + kBarSize * m.y) == bit::ntz(valid)) {
                    touch = true;
                    break;
                }
            }
            if (d_p <= orig_o && !touch) {
                continue;
            }
        }
#endif

        score_t s = -b.searchInternal(depth - 1, -beta, -(std::max(alpha, ret)));
        if (ret < s) {
            ret = s;
            if (ret > beta) {
                break;
            }
        }
    }
    return ret;
}

data_t Quoridor::search(int depth) const {
    if (depth <= 0) {
        return {evaluate(), {MoveType::Move, 0, 0}};
    }

    auto [orig_p, orig_o] = distance();

    score_t alpha = -kInf, beta = kInf;
    score_t score = -kInf;
    std::vector<data_t> list;
    for (auto m : generateMoves<false>()) {
        auto b = *this;
        b.move(m);
        auto [d_p, d_o] = b.distance();
        if (d_p < 0 || d_o < 0) {
            continue;
        }
        // pruning
#ifdef PRUNING
        if (m.type == MoveType::Move && orig_p <= d_o) {
            continue;
        }
        if (m.type == MoveType::Horizontal || m.type == MoveType::Vertical) {
            bool touch = false;
            uint64_t valid = 0;
            if (m.type == MoveType::Horizontal) {
                valid |= shiftl(shiftl(h_)) | shiftr(shiftr(h_));
                uint64_t v = shiftl(v_) | shiftr(v_);
                valid |= (v << 8) | (v >> 8);
            }
            else {
                valid |= (v_ << 16) | (v_ >> 16);
                uint64_t h = shiftl(h_) | shiftr(h_);
                valid |= (h << 8) | (h >> 8);
            }
            for (; valid; valid &= valid - 1) {
                if ((m.x + kBarSize * m.y) == bit::ntz(valid)) {
                    touch = true;
                    break;
                }
            }
            if (d_p <= orig_o && !touch) {
                continue;
            }
        }
#endif

        score_t s = -b.searchInternal(depth - 1, -beta, -(std::max(alpha, score)));
        list.push_back({s, m});
        if (score < s) {
            score = s;
            if (score > beta) {
                break;
            }
        }
    }
    std::sort(list.begin(), list.end(), [](auto& a, auto& b) {
                return a.score > b.score;
            });
    score = list[0].score;
    int index = 0;
    for (int i = 0; i < list.size(); i++) {
        if (list[i].score < score) {
            index = i - 1;
            break;
        }
    }
    std::uniform_int_distribution<> dist(0, index);
    assert(list.size());
    return list[dist(mt)];
}

void Quoridor::move(move_t m) {
    if (m.type == MoveType::Horizontal || m.type == MoveType::Vertical) {
        if (is_black_) {
            bar_p_--;
        }
        else {
            bar_o_--;
        }
    }
    switch (m.type) {
        case MoveType::Move:
            if (is_black_) {
                p_ += m.x + kSize * m.y;
            }
            else {
                o_ += m.x + kSize * m.y;
            }
            break;
        case MoveType::Horizontal:
            assert(!((h_ | shiftl(h_) | shiftr(h_)) & u64(m.x + kBarSize * m.y)));
            h_ ^= u64(m.x + kBarSize * m.y);
            break;
        case MoveType::Vertical:
            assert(!((v_ | (v_ << 8) | (v_ >> 8)) & u64(m.x + kBarSize * m.y)));
            v_ ^= u64(m.x + kBarSize * m.y);
            break;
    }
    next();
}

void Quoridor::next() {
    is_black_ = !is_black_;
}

void Quoridor::debug() const {
    /*
    for (int y = 0; y < kSize; y++) {
        for (int x = 0; x < kSize; x++) {
            int i = x + kSize * y;
            int b = x + kBarSize * y;
            if (i == p_) {
                std::cout << "PP";
            }
            else if (i == o_) {
                std::cout << "OO";
            }
            else {
                std::cout << "  ";
            }
            if (x < kBarSize) {
                if ((v_ ^ (v_ << 8)) & u64(b)) {
                    std::cout << "||";
                }
                else {
                    std::cout << "  ";
                }
            }
        }
        std::cout << std::endl;
        if (y < kBarSize) {
            for (int x = 0; x < kBarSize; x++) {
                int b = x + kBarSize * y;
                if ((h_ ^ (h_ << 8)) & u64(b)) {
                    std::cout << "||";
                }
                else {
                    std::cout << "  ";
                }
                std::cout << "  ";
            }
            std::cout << std::endl;
        }
    }
    */
    std::cout << is_black_ << std::endl;
    std::cout << p_ << std::endl;
    std::cout << o_ << std::endl;
    std::cout << bar_p_ << std::endl;
    std::cout << bar_o_ << std::endl;
    std::cout << h_ << std::endl;
    std::cout << v_ << std::endl;
}

int Quoridor::isGameOver() const {
    auto [_, d] = distance();
    if (d) {
        return 0;
    }
    // 後手勝ち
    if (is_black_) {
        return 2;
    }
    // 先手勝ち
    else {
        return 1;
    }
}

std::string Quoridor::dump() const {
    std::ostringstream oss;
    for (int i = 0; i < kBoardSize; i++) {
        if (i == p_) {
            oss << "1,";
        }
        else if (i == o_) {
            oss << "2,";
        }
        else {
            oss << "0,";
        }
    }
    return oss.str();
}
