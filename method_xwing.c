#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "method.h"

#define MAX_POSITIONS 9

typedef struct
{
    uint16_t positions[MAX_POSITIONS];
    size_t count;
} PositionList;

bool apply_xwing_method(uint16_t board[][9], NeighborLookup *neighbors)
{
    bool board_altered = false;

    // For each candidate value (1-9)
    for (uint16_t bit_shift = 0; bit_shift < 9; bit_shift++)
    {
        const uint16_t val = 1 << bit_shift;
        PositionList values_in_col[9] = {0}; // Track positions in each column

        // Find positions of current value in each column
        for (int col = 0; col < 9; col++)
        {
            values_in_col[col].count = 0;
            for (int row = 0; row < 9; row++)
            {
                if (board[row][col] & val)
                {
                    values_in_col[col].positions[values_in_col[col].count++] = row;
                }
            }
        }

        // Look for X-Wing pattern
        for (int cola = 0; cola < 9; cola++)
        {
            if (values_in_col[cola].count != 2)
            {
                continue;
            }

            for (int colb = cola + 1; colb < 9; colb++)
            {
                if (values_in_col[colb].count != 2)
                {
                    continue;
                }

                // Check if columns share same two row positions
                if ((values_in_col[cola].positions[0] == values_in_col[colb].positions[0]) &&
                    (values_in_col[cola].positions[1] == values_in_col[colb].positions[1]))
                {

                    const int rowa = values_in_col[cola].positions[0];
                    const int rowb = values_in_col[cola].positions[1];

                    // Remove candidates from other positions in these rows
                    for (int col = 0; col < 9; col++)
                    {
                        if (col == cola || col == colb)
                        {
                            continue;
                        }

                        if (board[rowa][col] & val)
                        {
                            board[rowa][col] &= ~val;
                            board_altered = true;
                        }
                        if (board[rowb][col] & val)
                        {
                            board[rowb][col] &= ~val;
                            board_altered = true;
                        }
                    }
                }
            }
        }
    }

    return board_altered;
}