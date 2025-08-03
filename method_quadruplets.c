#include <stdint.h>
#include <stdbool.h>
#include "method.h"
#include "neighbors.h"

bool apply_quadruplets_method(uint16_t board[][9], NeighborLookup *neighbors)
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

            // Look for cells with 2-4 candidates
            for (int i = 0; i < 9; i++)
            {
                int row1 = base_row + (type == NEIGHBOR_BOX ? i / 3 : (type == NEIGHBOR_ROW ? 0 : i));
                int col1 = base_col + (type == NEIGHBOR_BOX ? i % 3 : (type == NEIGHBOR_COLUMN ? 0 : i));

                uint16_t val1 = board[row1][col1];
                int bits1 = __builtin_popcount(val1);
                if (bits1 < 2 || bits1 > 4)
                    continue;

                for (int j = i + 1; j < 9; j++)
                {
                    int row2 = base_row + (type == NEIGHBOR_BOX ? j / 3 : (type == NEIGHBOR_ROW ? 0 : j));
                    int col2 = base_col + (type == NEIGHBOR_BOX ? j % 3 : (type == NEIGHBOR_COLUMN ? 0 : j));

                    uint16_t val2 = board[row2][col2];
                    int bits2 = __builtin_popcount(val2);
                    if (bits2 < 2 || bits2 > 4)
                        continue;

                    uint16_t combined12 = val1 | val2;
                    if (__builtin_popcount(combined12) > 4)
                        continue;

                    for (int k = j + 1; k < 9; k++)
                    {
                        int row3 = base_row + (type == NEIGHBOR_BOX ? k / 3 : (type == NEIGHBOR_ROW ? 0 : k));
                        int col3 = base_col + (type == NEIGHBOR_BOX ? k % 3 : (type == NEIGHBOR_COLUMN ? 0 : k));

                        uint16_t val3 = board[row3][col3];
                        int bits3 = __builtin_popcount(val3);
                        if (bits3 < 2 || bits3 > 4)
                            continue;

                        uint16_t combined123 = combined12 | val3;
                        if (__builtin_popcount(combined123) > 4)
                            continue;

                        for (int l = k + 1; l < 9; l++)
                        {
                            int row4 = base_row + (type == NEIGHBOR_BOX ? l / 3 : (type == NEIGHBOR_ROW ? 0 : l));
                            int col4 = base_col + (type == NEIGHBOR_BOX ? l % 3 : (type == NEIGHBOR_COLUMN ? 0 : l));

                            uint16_t val4 = board[row4][col4];
                            int bits4 = __builtin_popcount(val4);
                            if (bits4 < 2 || bits4 > 4)
                                continue;

                            uint16_t quad = combined123 | val4;
                            if (__builtin_popcount(quad) == 4)
                            {
                                // Found a quadruplet! Remove these candidates from other cells
                                int count;
                                const CellCoord *unit_cells = get_neighbors(neighbors, row1, col1, type, &count);

                                for (int n = 0; n < count; n++)
                                {
                                    int test_row = unit_cells[n].row;
                                    int test_col = unit_cells[n].col;

                                    if ((test_row != row1 || test_col != col1) &&
                                        (test_row != row2 || test_col != col2) &&
                                        (test_row != row3 || test_col != col3) &&
                                        (test_row != row4 || test_col != col4))
                                    {
                                        uint16_t old_val = board[test_row][test_col];
                                        board[test_row][test_col] &= ~quad;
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
        }
    }
    return board_altered;
}