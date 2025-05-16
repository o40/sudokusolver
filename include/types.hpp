#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <memory>
#include <sstream>
#include <iostream>

const size_t SUDOKU_BOARD_LENGTH = 81;

typedef uint16_t sudokuBoard_t[SUDOKU_BOARD_LENGTH];

bool cvsRowToBoard(std::string boardString, std::shared_ptr<sudokuBoard_t> board)
{
    int i = 0;
    for (const char &c : boardString)
    {
        if (c == '0')
        {
            board[i] = 0x1ff;
        }
        else
        {
            board[i] = 1 << (std::stoi(std::string(1, c)) - 1);
        }
        ++i;
    }
    // TODO: Return false when fails
    return true;
}

std::string boardToString(std::shared_ptr<sudokuBoard_t> board)
{
    std::stringstream ss;

    uint16_t* boardData = board.get();
    for (size_t i = 0; i < SUDOKU_BOARD_LENGTH; ++i) {
        if (__builtin_popcount(boardData[i]) != 1)
        {
            ss << "0";
        }
        else
        {
            ss << __builtin_ctz(boardData[i]) + 1;
        }
    }
    // TODO: Return false when fails
    return ss.str();
}