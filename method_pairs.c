#include <stdint.h>
#include <stdbool.h>
#include "method.h"
#include "neighbors.h"

bool apply_pairs_method(uint16_t board[][9], NeighborLookup *neighbors)
{
    bool board_altered = false;

    // Check each unit type (row, column, box)
    for (NeighborType type = NEIGHBOR_ROW; type <= NEIGHBOR_BOX; type++)
    {
        // Check each unit of this type
        for (int unit = 0; unit < 9; unit++)
        {
            int base_row = (type == NEIGHBOR_BOX) ? (unit / 3) * 3 : (type == NEIGHBOR_ROW ? unit : 0);
            int base_col = (type == NEIGHBOR_BOX) ? (unit % 3) * 3 : (type == NEIGHBOR_COLUMN ? unit : 0);

            // Look for cells with exactly 2 candidates
            for (int i = 0; i < 9; i++)
            {
                int row1 = base_row + (type == NEIGHBOR_BOX ? i / 3 : (type == NEIGHBOR_ROW ? 0 : i));
                int col1 = base_col + (type == NEIGHBOR_BOX ? i % 3 : (type == NEIGHBOR_COLUMN ? 0 : i));

                uint16_t val1 = board[row1][col1];
                if (__builtin_popcount(val1) != 2)
                    continue;

                // Look for another cell with the same two candidates
                for (int j = i + 1; j < 9; j++)
                {
                    int row2 = base_row + (type == NEIGHBOR_BOX ? j / 3 : (type == NEIGHBOR_ROW ? 0 : j));
                    int col2 = base_col + (type == NEIGHBOR_BOX ? j % 3 : (type == NEIGHBOR_COLUMN ? 0 : j));

                    uint16_t val2 = board[row2][col2];
                    if (val1 == val2)
                    {
                        // Found a pair! Remove these candidates from other cells in unit
                        int count;
                        const CellCoord *unit_cells = get_neighbors(neighbors, row1, col1, type, &count);

                        for (int k = 0; k < count; k++)
                        {
                            int test_row = unit_cells[k].row;
                            int test_col = unit_cells[k].col;

                            if ((test_row != row1 || test_col != col1) &&
                                (test_row != row2 || test_col != col2))
                            {
                                uint16_t old_val = board[test_row][test_col];
                                board[test_row][test_col] &= ~val1;
                                if (old_val != board[test_row][test_col])
                                {
                                    board_altered = true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return board_altered;
}