#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "neighbors.h"

bool apply_singles_method(uint16_t board[][9], NeighborLookup *neighbors)
{
    bool boardAltered = false;

    for (size_t cell = 0; cell < 81; ++cell)
    {
        const uint16_t col = cell % 9;
        const uint16_t row = cell / 9;

        const uint16_t val = board[row][col];
        if (__builtin_popcount(val) == 1)
        {
            int count;
            const CellCoord *cell_neighbors = get_neighbors(neighbors, row, col, NEIGHBOR_ALL, &count);
            for (int i = 0; i < count; i++)
            {
                // Process each neighbor
                int neighbor_row = cell_neighbors[i].row;
                int neighbor_col = cell_neighbors[i].col;

                if (val & board[neighbor_row][neighbor_col])
                {
                    board[neighbor_row][neighbor_col] &= ~val;
                    boardAltered = true;
                }
            }
        }
    }
    return boardAltered;
}
