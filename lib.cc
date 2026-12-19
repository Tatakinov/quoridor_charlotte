#include "lib.h"

#include <iostream>

#include "bit.h"
#include "quoridor.h"
#include "saori.h"
#include "util.h"

namespace {
    Quoridor q;
}

bool __load(std::string path) {
    initialize();
    return true;
}

bool __unload() {
    return true;
}

std::string __request(std::string request) {
    saori::Request req = saori::Request::parse(request);
    // if (!req["Argument0"]) { と等価
    if (!req(0)) {
        saori::Response res{204, "No Content"};
        return res;
    }
    saori::Response res{200, "OK"};

    if (req(0).value() == "init") {
        q.initialize();
    }
    else if (req(0).value() == "teban") {
        if (q.isBlack()) {
            res() = "Player1";
        }
        else {
            res() = "Player2";
        }
    }
    else if (req(0).value() == "getPlayerPos") {
        size_t pos = q.getPlayerPosition();
        res() = "";
        res(0) = pos % kSize;
        res(1) = pos / kSize;
    }
    else if (req(0).value() == "getHBar") {
        int i = 0;
        for (auto bar = q.getHorizontalBar(); bar; i++, bar &= bar - 1) {
            auto index = bit::ntz(bar);
            std::ostringstream oss;
            oss << (index % kBarSize) << "," << (index / kBarSize);
            res(i) = oss.str();
        }
        res() = i;
    }
    else if (req(0).value() == "getVBar") {
        int i = 0;
        for (auto bar = q.getVerticalBar(); bar; i++, bar &= bar - 1) {
            auto index = bit::ntz(bar);
            std::ostringstream oss;
            oss << (index % kBarSize) << "," << (index / kBarSize);
            res(i) = oss.str();
        }
        res() = i;
    }
    else if (req(0).value() == "puttableHBar") {
        auto moves = q.generateMoves<true>();
        int i = 0;
        for (auto& m : moves) {
            if (m.type == MoveType::Horizontal) {
                std::ostringstream oss;
                oss << m.x << "," << m.y;
                res(i) = oss.str();
                i++;
            }
        }
        res() = i;
    }
    else if (req(0).value() == "puttableVBar") {
        auto moves = q.generateMoves<true>();
        int i = 0;
        for (auto& m : moves) {
            if (m.type == MoveType::Vertical) {
                std::ostringstream oss;
                oss << m.x << "," << m.y;
                res(i) = oss.str();
                i++;
            }
        }
        res() = i;
    }
    else if (req(0).value() == "put") {
        move_t m = {MoveType::Move, 0, 0};
        {
            std::istringstream iss(req(1).value());
            iss >> m.x;
        }
        {
            std::istringstream iss(req(2).value());
            iss >> m.y;
        }
        m.type = (req(3).value() == "H") ? (MoveType::Horizontal) : (MoveType::Vertical);
        q.move(m);
        res() = "True";
    }
    else if (req(0).value() == "genMoves") {
        size_t pos = q.getPlayerPosition();
        int x = pos % kSize, y = pos / kSize;
        auto moves = q.generateMoves<true>();
        int i = 0;
        for (auto& m : moves) {
            if (m.type == MoveType::Move) {
                std::ostringstream oss;
                oss << (x + m.x) << "," << (y + m.y);
                res(i) = oss.str();
                i++;
            }
        }
        res() = i;
    }
    else if (req(0).value() == "move") {
        size_t pos = q.getPlayerPosition();
        move_t m = {MoveType::Move, 0, 0};
        {
            std::istringstream iss(req(1).value());
            iss >> m.x;
            m.x -= pos % kSize;
        }
        {
            std::istringstream iss(req(2).value());
            iss >> m.y;
            m.y -= pos / kSize;
        }
        q.move(m);
        res() = "True";
    }
    else if (req(0).value() == "search") {
        int depth;
        {
            std::istringstream iss(req(1).value());
            iss >> depth;
        }
        if (depth < 1) {
            depth = 1;
        }
        size_t pos = q.getPlayerPosition();
        auto data = q.search(depth);
        std::ostringstream oss;
        switch (data.move.type) {
            case MoveType::Move:
                res() = "move";
                oss << (data.move.x + pos % kSize) << "," << (data.move.y + pos / kSize);
                break;
            case MoveType::Horizontal:
                res() = "put";
                res(1) = "H";
                oss << data.move.x << "," << data.move.y;
                break;
            case MoveType::Vertical:
                res() = "put";
                res(1) = "V";
                oss << data.move.x << "," << data.move.y;
                break;
        }
        res(0) = oss.str();
    }
    else if (req(0).value() == "board") {
        res() = q.dump();
    }
    else if (req(0).value() == "isGameOver") {
        switch (q.isGameOver()) {
            case 0:
                res() = "False";
                break;
            case 1:
                res() = "True";
                res(0) = "Player1";
                break;
            case 2:
                res() = "True";
                res(0) = "Player2";
                break;
        }
    }
    return res;
}
