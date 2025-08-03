#include <stdint.h>
#include <stdbool.h>
#include "method.h"
#include "neighbors.h"

static bool find_tuple_cells(uint16_t board[][9], int *cells, int tuple_size,
                             NeighborType type, int unit, int depth);

static bool check_tuple_cells(uint16_t board[][9], int *cells, int tuple_size,
                              NeighborLookup *neighbors, NeighborType type, int group_idx)
{
    bool removed = false;
    uint16_t combined_value = 0;
    uint16_t cell_values[4]; // Store individual cell values
    int count;

    // Get values and combined value
    for (int i = 0; i < tuple_size; i++)
    {
        cell_values[i] = board[cells[i] / 9][cells[i] % 9];
        combined_value |= cell_values[i];
    }

    // For a valid tuple:
    // 1. Combined value must have exactly tuple_size bits
    // 2. Each cell must only contain candidates from the combined value
    if (__builtin_popcount(combined_value) != tuple_size)
    {
        return false;
    }

    // Verify each cell only contains candidates from our tuple
    for (int i = 0; i < tuple_size; i++)
    {
        if ((cell_values[i] & ~combined_value) != 0)
        {
            return false;
        }
    }

    // Remove these candidates from other cells in the same unit
    const CellCoord *unit_cells = get_neighbors(neighbors, cells[0] / 9, cells[0] % 9, type, &count);
    for (int i = 0; i < count; i++)
    {
        bool is_tuple_cell = false;
        int cell_idx = unit_cells[i].row * 9 + unit_cells[i].col;

        // Skip if this is one of our tuple cells
        for (int j = 0; j < tuple_size; j++)
        {
            if (cell_idx == cells[j])
            {
                is_tuple_cell = true;
                break;
            }
        }

        if (!is_tuple_cell)
        {
            uint16_t old_value = board[unit_cells[i].row][unit_cells[i].col];
            board[unit_cells[i].row][unit_cells[i].col] &= ~combined_value;
            if (old_value != board[unit_cells[i].row][unit_cells[i].col])
            {
                removed = true;
            }
        }
    }

    return removed;
}

bool apply_pairs_method(uint16_t board[][9], NeighborLookup *neighbors)
{
    bool boardAltered = false;
    int cells[4]; // Max size for quadruplets

    // Check each unit type (row, column, box)
    for (NeighborType type = NEIGHBOR_ROW; type <= NEIGHBOR_BOX; type++)
    {
        // Check each unit of this type
        for (int unit = 0; unit < 9; unit++)
        {
            int base_row = (type == NEIGHBOR_BOX) ? (unit / 3) * 3 : (type == NEIGHBOR_ROW ? unit : 0);
            int base_col = (type == NEIGHBOR_BOX) ? (unit % 3) * 3 : (type == NEIGHBOR_COLUMN ? unit : 0);

            // Get cells with 2-4 candidates
            for (int i = 0; i < 9; i++)
            {
                int row = base_row + (type == NEIGHBOR_BOX ? i / 3 : (type == NEIGHBOR_ROW ? 0 : i));
                int col = base_col + (type == NEIGHBOR_BOX ? i % 3 : (type == NEIGHBOR_COLUMN ? 0 : i));
                int cell_idx = row * 9 + col;

                uint16_t val = board[row][col];
                int bits = __builtin_popcount(val);
                if (bits == 2)
                {
                    cells[0] = cell_idx;

                    // Try to find one more cell
                    if (find_pair_cell(board, cells, type, unit, 1))
                    {
                        if (check_pair_cells(board, cells, neighbors, type, unit))
                        {
                            boardAltered = true;
                        }
                    }
                }
            }
        }
    }

    return boardAltered;
}

static bool find_pair_cell(uint16_t board[][9], int *cells,
                          NeighborType type, int unit, int depth)
{
    static uint16_t combined_value;

    if (depth == 0)
    {
        combined_value = board[cells[0] / 9][cells[0] % 9];
    }

    if (depth == 2)  // Looking for pairs
    {
        return __builtin_popcount(combined_value) == 2;
    }

    int base_row = (type == NEIGHBOR_BOX) ? (unit / 3) * 3 : (type == NEIGHBOR_ROW ? unit : 0);
    int base_col = (type == NEIGHBOR_BOX) ? (unit % 3) * 3 : (type == NEIGHBOR_COLUMN ? unit : 0);

    // Start searching from the cell after our last found cell
    int last_cell = cells[depth - 1];
    int start = (last_cell / 9 - base_row) * 9 + (last_cell % 9 - base_col) + 1;

    for (int i = start; i < 9; i++)
    {
        int row = base_row + (type == NEIGHBOR_BOX ? i / 3 : (type == NEIGHBOR_ROW ? 0 : i));
        int col = base_col + (type == NEIGHBOR_BOX ? i % 3 : (type == NEIGHBOR_COLUMN ? 0 : i));
        int cell_idx = row * 9 + col;

        uint16_t val = board[row][col];
        int bits = __builtin_popcount(val);
        uint16_t new_combined = combined_value | val;

        // Check if:
        // 1. Cell has 2-tuple_size candidates
        // 2. Adding this cell's candidates wouldn't exceed tuple_size
        if (bits == 2 && __builtin_popcount(new_combined) == 2)
        {
            cells[depth] = cell_idx;
            uint16_t prev_combined = combined_value;
            combined_value = new_combined;

            if (find_pair_cell(board, cells, type, unit, depth + 1))
            {
                return true;
            }

            combined_value = prev_combined; // Backtrack
        }
    }

    return false;
}