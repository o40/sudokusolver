#include <stdint.h>
#include <stdbool.h>
#include "method.h"
#include "neighbors.h"

static inline int box_index_to_board_row(int box, int cell)
{
    return (box / 3) * 3 + (cell / 3);
}

static inline int box_index_to_board_col(int box, int cell)
{
    return (box % 3) * 3 + (cell % 3);
}

static inline bool same_box(int row1, int col1, int row2, int col2)
{
    return (row1 / 3 == row2 / 3) && (col1 / 3 == col2 / 3);
}

bool apply_pointing_method(uint16_t board[][9], NeighborLookup *neighbors)
{
    bool board_altered = false;

    // Check each box
    for (int box = 0; box < 9; box++)
    {
        // For each possible value (1-9)
        for (int val = 0; val < 9; val++)
        {
            const uint16_t bit_val = 1 << val;
            int row_counts[3] = {0}; // Count occurrences in each row of box
            int col_counts[3] = {0}; // Count occurrences in each col of box

            // Count occurrences in box rows/cols
            for (int cell = 0; cell < 9; cell++)
            {
                int row = box_index_to_board_row(box, cell);
                int col = box_index_to_board_col(box, cell);

                if (board[row][col] & bit_val)
                {
                    row_counts[cell / 3]++;
                    col_counts[cell % 3]++;
                }
            }

            // Check if value appears only in one column of the box
            for (int box_col = 0; box_col < 3; box_col++)
            {
                if (col_counts[box_col] > 0 &&
                    col_counts[(box_col + 1) % 3] == 0 &&
                    col_counts[(box_col + 2) % 3] == 0)
                {

                    int ref_col = (box % 3) * 3 + box_col;

                    // Remove value from other boxes in same column
                    for (int row = 0; row < 9; row++)
                    {
                        if (!same_box((box / 3) * 3, ref_col, row, ref_col) &&
                            (board[row][ref_col] & bit_val) &&
                            (board[row][ref_col] != bit_val))
                        {
                            board[row][ref_col] &= ~bit_val;
                            board_altered = true;
                        }
                    }
                }
            }

            // Check if value appears only in one row of the box
            for (int box_row = 0; box_row < 3; box_row++)
            {
                if (row_counts[box_row] > 0 &&
                    row_counts[(box_row + 1) % 3] == 0 &&
                    row_counts[(box_row + 2) % 3] == 0)
                {

                    int ref_row = (box / 3) * 3 + box_row;

                    // Remove value from other boxes in same row
                    for (int col = 0; col < 9; col++)
                    {
                        if (!same_box(ref_row, (box % 3) * 3, ref_row, col) &&
                            (board[ref_row][col] & bit_val) &&
                            (board[ref_row][col] != bit_val))
                        {
                            board[ref_row][col] &= ~bit_val;
                            board_altered = true;
                        }
                    }
                }
            }
        }
    }

    return board_altered;
}