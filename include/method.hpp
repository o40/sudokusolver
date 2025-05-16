#pragma once

#include <vector>
#include <cstdint>
#include <memory>

#include "types.hpp"
#include "gridfuncs.hpp"

int numBitsSet(uint16_t value)
{
    return __builtin_popcount(value);
}

class Method
{
public:
    static std::vector<std::shared_ptr<sudokuBoard_t>> GetResults(const std::shared_ptr<sudokuBoard_t> board);
};

class SinglesMethod : Method
{
public:
    static std::vector<std::shared_ptr<sudokuBoard_t>> GetResults(const std::shared_ptr<sudokuBoard_t> board)
    {
        std::vector<std::shared_ptr<sudokuBoard_t>> vec;
        std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();
        bool foundCandidates = getRemovableCandidates(board, removableCandidates);
        if (foundCandidates)
        {
            vec.push_back(removableCandidates);
        }
        return vec;
    }

private:
    static bool getRemovableCandidates(const std::shared_ptr<sudokuBoard_t> board,
                                       std::shared_ptr<sudokuBoard_t> removableCellValues)
    {
        // Remove all naked singles
        bool removedSingles = false;

        for (int i = 0; i < 81; ++i)
        {
            // if only one bit set, remove that bit from row and column
            if (numBitsSet(board[i]) == 1)
            {
                for (int j = 0; j < 81; ++j)
                {
                    if (i == j)
                    {
                        continue;
                    }

                    if ((board[i] & board[j]) && (sameRow(i, j) || sameCol(i, j) || sameBlock(i, j)))
                    {
                        removableCellValues[j] |= board[i];
                        removedSingles = true;
                    }
                }
            }
        }

        return removedSingles;
    }
};