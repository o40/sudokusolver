#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include "method.h"

static void copy_board(uint16_t dest[][9], const uint16_t src[][9])
{
    memcpy(dest, src, 9 * 9 * sizeof(uint16_t));
}

static bool apply_methods_until_stable(uint16_t board[][9],
                                       NeighborLookup *neighbors,
                                       const SolverMethod *methods,
                                       int method_count)
{
    bool changed;
    do
    {
        changed = false;
        for (int i = 0; i < method_count; i++)
        {
            if (methods[i](board, neighbors))
            {
                changed = true;
                break;
            }
        }
    } while (changed);
    return changed;
}

bool apply_forcing_chain3_method(uint16_t board[][9],
                                 NeighborLookup *neighbors,
                                 const SolverMethod *methods,
                                 int method_count)
{
    bool board_altered = false;
    uint16_t board_a[9][9];
    uint16_t board_b[9][9];
    int set_bit_indices[9]; // More than enough space for 2 indices

    // Check each digit (1-9)
    for (int val = 0; val < 9; val++)
    {
        const uint16_t bit_val = 1 << val;

        // Check columns first
        for (int col = 0; col < 9; col++)
        {
            int index_count = 0;

            // Find cells with this digit as candidate
            for (int row = 0; row < 9; row++)
            {
                if (index_count > 2)
                    break;
                if (board[row][col] & bit_val)
                {
                    set_bit_indices[index_count++] = row;
                }
            }

            if (index_count == 2)
            {
                // Create two board copies
                copy_board(board_a, board);
                copy_board(board_b, board);

                // Set digit in each position
                board_a[set_bit_indices[0]][col] = bit_val;
                board_b[set_bit_indices[1]][col] = bit_val;

                // Apply methods to both boards
                apply_methods_until_stable(board_a, neighbors, methods, method_count);
                apply_methods_until_stable(board_b, neighbors, methods, method_count);

                // Check for common eliminations
                bool found_candidate = false;
                for (int check_val = 0; check_val < 9; check_val++)
                {
                    const uint16_t check_bit = 1 << check_val;
                    for (int r = 0; r < 9; r++)
                    {
                        for (int c = 0; c < 9; c++)
                        {
                            if ((board[r][c] & check_bit) &&
                                !(board_a[r][c] & check_bit) &&
                                !(board_b[r][c] & check_bit))
                            {
                                board[r][c] &= ~check_bit;
                                board_altered = true;
                                found_candidate = true;
                            }
                        }
                    }
                }
                if (found_candidate)
                    return true;
            }
        }

        // Check rows
        for (int row = 0; row < 9; row++)
        {
            int index_count = 0;

            for (int col = 0; col < 9; col++)
            {
                if (index_count > 2)
                    break;
                if (board[row][col] & bit_val)
                {
                    set_bit_indices[index_count++] = col;
                }
            }

            if (index_count == 2)
            {
                copy_board(board_a, board);
                copy_board(board_b, board);

                board_a[row][set_bit_indices[0]] = bit_val;
                board_b[row][set_bit_indices[1]] = bit_val;

                apply_methods_until_stable(board_a, neighbors, methods, method_count);
                apply_methods_until_stable(board_b, neighbors, methods, method_count);

                bool found_candidate = false;
                for (int check_val = 0; check_val < 9; check_val++)
                {
                    const uint16_t check_bit = 1 << check_val;
                    for (int r = 0; r < 9; r++)
                    {
                        for (int c = 0; c < 9; c++)
                        {
                            if ((board[r][c] & check_bit) &&
                                !(board_a[r][c] & check_bit) &&
                                !(board_b[r][c] & check_bit))
                            {
                                board[r][c] &= ~check_bit;
                                board_altered = true;
                                found_candidate = true;
                            }
                        }
                    }
                }
                if (found_candidate)
                    return true;
            }
        }

        // TODO: Add box check later if needed
    }

    return board_altered;
}