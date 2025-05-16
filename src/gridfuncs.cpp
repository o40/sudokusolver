#include <cstdint>
#include "gridfuncs.hpp"

bool sameRow(int i, int j)
{
    return ((i / 9) % 9) == ((j / 9) % 9);
}

bool sameCol(int i, int j)
{
    return (i % 9) == (j % 9);
}

int blockIndex(int i)
{
    int row = i / 9;
    int col = i % 9;
    return (row / 3) * 3 + (col / 3);
}

int sameBlock(int i, int j)
{
    return blockIndex(i) == blockIndex(j);
}

int countBits(uint16_t value) {
    return __builtin_popcount(value);
}

bool getRemovableCellValuesFromSingles(const uint16_t *board, std::shared_ptr<uint16_t[81]> removableCellValues)
{
    // Remove all naked singles
    bool removedSingles = false;

    for (int i = 0; i < 81; ++i)
    {
        // if only one bit set, remove that bit from row and column
        if (countBits(board[i]) == 1)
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