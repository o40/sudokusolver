#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include "method.h"
#include "neighbors.h"

static void copy_board(uint16_t dest[][9], const uint16_t src[][9])
{
    memcpy(dest, src, 9 * 9 * sizeof(uint16_t));
}

static void find_singles_in_neighbors(int row, int col, uint16_t val,
                                      uint16_t board[][9], NeighborLookup *neighbors)
{
    int count;
    const CellCoord *cell_neighbors = get_neighbors(neighbors, row, col, NEIGHBOR_ALL, &count);

    for (int i = 0; i < count; i++)
    {
        int neighbor_row = cell_neighbors[i].row;
        int neighbor_col = cell_neighbors[i].col;
        uint16_t board_val = board[neighbor_row][neighbor_col];

        if (__builtin_popcount(board_val) == 2 && (board_val & val))
        {
            board[neighbor_row][neighbor_col] &= ~val;
            find_singles_in_neighbors(neighbor_row, neighbor_col,
                                      board[neighbor_row][neighbor_col],
                                      board, neighbors);
        }
    }
}

bool apply_forcing_chain_method(uint16_t board[][9], NeighborLookup *neighbors)
{
    bool board_altered = false;
    uint16_t lower_board[9][9];
    uint16_t upper_board[9][9];
    uint16_t result_board[9][9] = {0};

    for (int col = 0; col < 9; col++)
    {
        for (int row = 0; row < 9; row++)
        {
            if (__builtin_popcount(board[row][col]) != 2)
            {
                continue;
            }

            // Get the two candidate masks
            const uint16_t cell_value = board[row][col];
            const uint16_t lower_bit = cell_value & -cell_value;
            const uint16_t upper_bit = 1 << (31 - __builtin_clz(cell_value));

            // Create two copies of the board
            copy_board(lower_board, board);
            copy_board(upper_board, board);

            // Try both possibilities
            find_singles_in_neighbors(row, col, lower_bit, lower_board, neighbors);
            find_singles_in_neighbors(row, col, upper_bit, upper_board, neighbors);

            // Look for common singles between the two boards
            bool candidate_found = false;
            memset(result_board, 0, sizeof(result_board));

            for (int colb = 0; colb < 9; colb++)
            {
                for (int rowb = 0; rowb < 9; rowb++)
                {
                    if (__builtin_popcount(lower_board[rowb][colb]) != 1 ||
                        __builtin_popcount(upper_board[rowb][colb]) != 1 ||
                        __builtin_popcount(board[rowb][colb]) == 1 ||
                        lower_board[rowb][colb] != upper_board[rowb][colb] ||
                        (row == rowb && col == colb))
                    {
                        continue;
                    }

                    // Found a common single - remove other candidates
                    uint16_t to_remove = board[rowb][colb] ^ lower_board[rowb][colb];
                    if (to_remove & board[rowb][colb])
                    {
                        board[rowb][colb] &= ~to_remove;
                        board_altered = true;
                    }
                }
            }
        }
    }

    return board_altered;
}