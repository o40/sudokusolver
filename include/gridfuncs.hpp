#pragma once

#include <cstdint>
#include "types.hpp"

inline int rowIndex(int i)
{
    return (i / 9);
}

inline bool sameRow(int i, int j)
{
    return rowIndex(i) == rowIndex(j);
}

inline int columnIndex(int i)
{
    return (i % 9);
}

inline bool sameCol(int i, int j)
{
    return columnIndex(i) == columnIndex(j);
}

inline int boxIndex(int row, int col)
{
    return (row / 3) * 3 + (col / 3);
}

/**
 * Get the index in the sudoku grid based on the box index and
 * cell index in that box.
 *
 * TODO: This can probably be optimized/simplified
 * TODO: Is this really needed? Seems not KISS
 */
inline int boxIndexAndCellIndexToBoardIndex(int boxIndex, int boxCellIndex)
{
    const int boxRow = boxIndex / 3;
    const int boxCellRow = boxCellIndex / 3;

    return (boxCellIndex % 3) + (boxIndex % 3) * 3 + boxRow * 27 + boxCellRow * 9;
}

inline boardCoordinate_t boxIndexAndCellIndexToBoardCoord(int boxIndex, int boxCellIndex)
{
    const int boxFirstRow = (boxIndex / 3) * 3;
    const int boxCellRow = boxCellIndex / 3;
    const int boxFirstCol = (boxIndex % 3) * 3;
    const int boxCellCol = boxCellIndex % 3;

    return {boxFirstRow + boxCellRow, boxFirstCol + boxCellCol};
}

/**
 * Check if the cell indexes are in the same sudoku box.
 */
inline bool sameBox(int arow, int acol, int brow, int bcol)
{
    return boxIndex(arow, acol) == boxIndex(brow, bcol);
}
