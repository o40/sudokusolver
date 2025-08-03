#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include "method.h"

typedef bool (*SolverMethod)(uint16_t[][9], NeighborLookup *);

static void copy_board(uint16_t dest[][9], const uint16_t src[][9])
{
    memcpy(dest, src, 9 * 9 * sizeof(uint16_t));
}

static bool apply_methods(uint16_t board[][9],
                          NeighborLookup *neighbors,
                          const SolverMethod *methods,
                          int method_count)
{
    bool candidates_removed = false;

    for (int i = 0; i < method_count; i++)
    {
        if (methods[i](board, neighbors)) {
            candidates_removed = true;
            break;
        }
    }

    return candidates_removed;
}

bool apply_forcing_chain2_method(uint16_t board[][9],
                                 NeighborLookup *neighbors,
                                 const SolverMethod *methods,
                                 int method_count)
{
    bool board_altered = false;
    uint16_t lower_board[9][9];
    uint16_t upper_board[9][9];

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

            // Create two board copies with one candidate removed in each
            copy_board(lower_board, board);
            copy_board(upper_board, board);

            lower_board[row][col] &= ~upper_bit;
            upper_board[row][col] &= ~lower_bit;

            // Apply methods to both boards until no more changes
            bool changes;
            do
            {
                changes = apply_methods(lower_board, neighbors, methods, method_count);
            } while (changes);

            do
            {
                changes = apply_methods(upper_board, neighbors, methods, method_count);
            } while (changes);

            // Check for values that are eliminated in both chains
            bool found_candidate = false;

            for (int value = 0; value < 9; value++)
            {
                const uint16_t val = 1 << value;
                for (int colb = 0; colb < 9; colb++)
                {
                    for (int rowb = 0; rowb < 9; rowb++)
                    {
                        if (board[rowb][colb] & val)
                        {
                            if (!(lower_board[rowb][colb] & val) &&
                                !(upper_board[rowb][colb] & val))
                            {
                                board[rowb][colb] &= ~val;
                                board_altered = true;
                                found_candidate = true;
                            }
                        }
                    }
                }
            }

            if (found_candidate)
            {
                return true; // Early exit on first found chain
            }
        }
    }

    return board_altered;
}