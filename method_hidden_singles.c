#include <stdint.h>
#include "method.h"
#include "neighbors.h"
#include <stddef.h>

bool unique_in_group(uint16_t board[][9],
                     uint16_t row,
                     uint16_t col,
                     uint16_t val,
                     NeighborLookup *neighbors,
                     NeighborType neighbor_type)
{
    int count;
    const CellCoord *cell_neighbors = get_neighbors(neighbors, row, col, neighbor_type, &count);
    for (int i = 0; i < count; i++)
    {
        // Process each neighbor
        int neighbor_row = cell_neighbors[i].row;
        int neighbor_col = cell_neighbors[i].col;

        if (val & board[neighbor_row][neighbor_col])
        {
            return false;
        }
    }

    return true;
}

bool apply_hidden_singles_method(uint16_t board[][9], NeighborLookup *neighbors)
{
    bool boardAltered = false;
    for (size_t cell = 0; cell < 81; ++cell)
    {
        const uint16_t col = cell % 9;
        const uint16_t row = cell / 9;
        for (uint16_t val = 1; val < (1 << 9); val <<= 1)
        {
            if (!(board[row][col] & val))
            {
                continue;
            }

            // This case is already handled
            if (board[row][col] == val)
            {
                continue;
            }

            bool uniqueInRow = unique_in_group(board, row, col, val, neighbors, NEIGHBOR_ROW);

            bool uniqueInCol = false;
            if (!uniqueInRow)
            {
                uniqueInCol = unique_in_group(board, row, col, val, neighbors, NEIGHBOR_COLUMN);
            }

            bool uniqueInBox = false;
            if (!uniqueInRow && !uniqueInCol)
            {
                uniqueInBox = unique_in_group(board, row, col, val, neighbors, NEIGHBOR_BOX);
            }

            if (uniqueInRow || uniqueInCol || uniqueInBox)
            {
                int count;
                const CellCoord *cell_neighbors = get_neighbors(neighbors, row, col, NEIGHBOR_ALL, &count);
                for (int i = 0; i < count; i++)
                {
                    int neighbor_row = cell_neighbors[i].row;
                    int neighbor_col = cell_neighbors[i].col;
                    if (board[neighbor_row][neighbor_col] & val)
                    {
                        board[neighbor_row][neighbor_col] &= ~val;
                        boardAltered = true;
                    }
                }
            }
        }
    }
    return boardAltered;
}