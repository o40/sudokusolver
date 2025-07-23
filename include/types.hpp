#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <memory>
#include <sstream>
#include <iostream>

const size_t SUDOKU_BOARD_ROWS = 9;
const size_t SUDOKU_BOARD_COLS = 9;
const size_t SUDOKU_BOARD_BOXS = 9;
const size_t SUDOKU_BOARD_VALS = 9;
const size_t SUDOKU_BOARD_CELLS = 81;

typedef std::pair<uint16_t, uint16_t> boardCoordinate_t;

// TODO: Check if this hash is good enough
namespace std {
    template <>
    struct hash<boardCoordinate_t> {
        std::size_t operator()(const boardCoordinate_t& coord) const noexcept {
            auto [a, b] = coord;
            return std::hash<uint16_t>{}(a) ^ (std::hash<uint16_t>{}(b) << 1);
        }
    };
}

struct Cell
{
    uint16_t candidates;
    bool finalized;
};

typedef Cell sudokuBoard_t[SUDOKU_BOARD_ROWS][SUDOKU_BOARD_COLS];

