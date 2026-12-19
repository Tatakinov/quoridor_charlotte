#ifndef QUORIDOR_H_
#define QUORIDOR_H_

#include <bitset>
#include <cstdint>
#include <string>
#include <vector>

#include "misc.h"

class Quoridor {
    private:
        bool is_black_;
        size_t p_, o_, bar_p_, bar_o_;
        uint64_t h_, v_;
        distance_t distance() const;
        bool valid() const;
        void next();
        score_t evaluate() const;
        score_t searchInternal(int depth, score_t alpha, score_t beta) const;
    public:
        Quoridor() : is_black_(true), p_(0), o_(0), bar_p_(0), bar_o_(0), h_(0), v_(0) {}
        ~Quoridor() {}
        bool operator==(const Quoridor& rhs) {
            return is_black_ == rhs.is_black_ &&
                p_ == rhs.p_ && o_ == rhs.o_ &&
                bar_p_ == rhs.bar_p_ && bar_o_ == rhs.bar_o_ &&
                h_ == rhs.h_ && v_ == rhs.v_;
        }
        Quoridor& operator=(const Quoridor& rhs) {
            is_black_ = rhs.is_black_;
            p_ = rhs.p_;
            o_ = rhs.o_;
            bar_p_ = rhs.bar_p_;
            bar_o_ = rhs.bar_o_;
            h_ = rhs.h_;
            v_ = rhs.v_;
            return *this;
        }
        void initialize();
        data_t search(int depth) const;
        void move(move_t m);
        template<bool strict>
            std::vector<move_t> generateMoves() const;
        void debug() const;
        std::string dump() const;
        int isGameOver() const;
        inline bool isBlack() const { return is_black_; }
        inline size_t getPlayerPosition() const { return is_black_ ? p_ : o_; }
        inline uint64_t getHorizontalBar() const { return h_; }
        inline uint64_t getVerticalBar() const { return v_; }
};

void initialize();

#endif // QUORIDOR_H_
