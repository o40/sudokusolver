#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "method.h"
#include "neighbors.h"

#define MAX_TWO_CANDIDATE_CELLS 81

typedef struct
{
    int row;
    int col;
    uint16_t value;
} CellInfo;

static inline bool cells_can_see_each_other(int row1, int col1, int row2, int col2)
{
    return row1 == row2 || col1 == col2 ||
           ((row1 / 3) == (row2 / 3) && (col1 / 3) == (col2 / 3));
}

bool apply_xywing_method(uint16_t board[][9], NeighborLookup *neighbors)
{
    bool board_altered = false;
    CellInfo two_candidate_cells[MAX_TWO_CANDIDATE_CELLS];
    int cell_count = 0;

    // Find all cells with exactly 2 candidates
    for (int row = 0; row < 9; row++)
    {
        for (int col = 0; col < 9; col++)
        {
            if (__builtin_popcount(board[row][col]) == 2)
            {
                two_candidate_cells[cell_count].row = row;
                two_candidate_cells[cell_count].col = col;
                two_candidate_cells[cell_count].value = board[row][col];
                cell_count++;
            }
        }
    }

    // Check each potential pivot cell
    for (int i = 0; i < cell_count; i++)
    {
        const int pivot_row = two_candidate_cells[i].row;
        const int pivot_col = two_candidate_cells[i].col;
        const uint16_t pivot_value = two_candidate_cells[i].value;

        // Get the two bits
        const uint16_t lower_bit = pivot_value & -pivot_value;
        const uint16_t upper_bit = 1 << (31 - __builtin_clz(pivot_value));

        // Find cells that can see the pivot and share one digit
        for (int j = 0; j < cell_count; j++)
        {
            if (j == i)
                continue;

            const int wing1_row = two_candidate_cells[j].row;
            const int wing1_col = two_candidate_cells[j].col;
            const uint16_t wing1_value = two_candidate_cells[j].value;

            // Check if wing1 can see pivot and shares lower digit
            if (!cells_can_see_each_other(pivot_row, pivot_col, wing1_row, wing1_col))
            {
                continue;
            }
            if (!(wing1_value & lower_bit) || wing1_value == pivot_value)
            {
                continue;
            }

            // Look for second wing
            for (int k = 0; k < cell_count; k++)
            {
                if (k == i || k == j)
                    continue;

                const int wing2_row = two_candidate_cells[k].row;
                const int wing2_col = two_candidate_cells[k].col;
                const uint16_t wing2_value = two_candidate_cells[k].value;

                // Check if wing2 can see pivot and shares upper digit
                if (!cells_can_see_each_other(pivot_row, pivot_col, wing2_row, wing2_col))
                {
                    continue;
                }
                if (!(wing2_value & upper_bit) || wing2_value == pivot_value)
                {
                    continue;
                }

                // Check if wings share a digit (the one to eliminate)
                const uint16_t wing1_other = wing1_value & ~lower_bit;
                const uint16_t wing2_other = wing2_value & ~upper_bit;

                if (wing1_other != wing2_other)
                {
                    continue;
                }

                // Found XY-Wing pattern, eliminate shared digit from cells that see both wings
                const uint16_t eliminate_value = wing1_other;

                // Get cells that can see both wings
                for (int row = 0; row < 9; row++)
                {
                    for (int col = 0; col < 9; col++)
                    {
                        if ((row == wing1_row && col == wing1_col) ||
                            (row == wing2_row && col == wing2_col) ||
                            (row == pivot_row && col == pivot_col))
                        {
                            continue;
                        }

                        if (cells_can_see_each_other(row, col, wing1_row, wing1_col) &&
                            cells_can_see_each_other(row, col, wing2_row, wing2_col))
                        {
                            if (board[row][col] & eliminate_value)
                            {
                                board[row][col] &= ~eliminate_value;
                                board_altered = true;
                            }
                        }
                    }
                }
            }
        }
    }

    return board_altered;
}