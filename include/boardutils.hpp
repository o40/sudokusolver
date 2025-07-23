#pragma once

#include <cstring>
#include <bitset>
#include "types.hpp"

/**
 * Remove elements from array a, that also exists in array b.
 */
inline void removeCandidates(std::shared_ptr<sudokuBoard_t> board, const std::shared_ptr<sudokuBoard_t> candidates)
{
    for (int row = 0; row < SUDOKU_BOARD_ROWS; ++row)
    {
        for (int col = 0; col < SUDOKU_BOARD_COLS; ++col)
        {
            board[row][col].candidates &= ~candidates[row][col].candidates;
        }
    }
}

inline bool csvRowToBoard(std::string boardString, std::shared_ptr<sudokuBoard_t> board)
{
    int i = 0;
    for (const char &c : boardString)
    {
        const int row = i / 9;
        const int col = i % 9;

        if (c == '0')
        {
            board[row][col].candidates = 0x1ff;
            board[row][col].finalized = false;
        }
        else
        {
            board[row][col].candidates = 1 << (std::stoi(std::string(1, c)) - 1);
            board[row][col].finalized = false;
        }
        ++i;
    }
    // TODO: Return false when fails
    return true;
}

inline std::string boardToString(std::shared_ptr<sudokuBoard_t> board)
{
    std::stringstream ss;

    for (size_t row = 0; row < SUDOKU_BOARD_ROWS; ++row)
    {
        for (size_t col = 0; col < SUDOKU_BOARD_COLS; ++col)
        {
            if (__builtin_popcount(board[row][col].candidates) != 1)
            {
                ss << "0";
            }
            else
            {
                ss << __builtin_ctz(board[row][col].candidates) + 1;
            }
        }
    }
    return ss.str();
}

inline void printBoard(std::shared_ptr<sudokuBoard_t> board)
{
    for (int row = 0; row < SUDOKU_BOARD_ROWS; ++row)
    {
        for (int col = 0; col < SUDOKU_BOARD_COLS; ++col)
        {
            std::cout << "[" << row << "][" << col << "]: " << std::bitset<16>(board[row][col].candidates) << std::endl;
        }
    }
}

// One candidate per cell, and no repeats in rows, columns or boxes
inline bool isSolved(std::shared_ptr<sudokuBoard_t> board)
{
    for (int row = 0; row < SUDOKU_BOARD_ROWS; ++row)
    {
        for (int col = 0; col < SUDOKU_BOARD_COLS; ++col)
        {
            if (__builtin_popcount(board[row][col].candidates) != 1) {
                return false;
            }
        }
    }

    // TODO: Do the rest of the check

    return true;
}