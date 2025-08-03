#include <stdint.h>
#include <stdbool.h>
#include "method.h"
#include "neighbors.h"

static void create_groups(uint16_t board[][9], uint16_t col_groups[][9], uint16_t row_groups[][9])
{
    for (int i = 0; i < 9; i++)
    {
        col_groups[0][i] = board[i][0] | board[i][1] | board[i][2];
        col_groups[1][i] = board[i][3] | board[i][4] | board[i][5];
        col_groups[2][i] = board[i][6] | board[i][7] | board[i][8];

        row_groups[0][i] = board[0][i] | board[1][i] | board[2][i];
        row_groups[1][i] = board[3][i] | board[4][i] | board[5][i];
        row_groups[2][i] = board[6][i] | board[7][i] | board[8][i];
    }
}

bool apply_value_in_one_box_method(uint16_t board[][9], NeighborLookup *neighbors)
{
    bool board_altered = false;
    uint16_t col_groups[3][9] = {0};
    uint16_t row_groups[3][9] = {0};

    create_groups(board, col_groups, row_groups);

    for (int value = 0; value < 9; value++)
    {
        const uint16_t val = 1 << value;

        for (int i = 0; i < 9; i++)
        {
            int col_count = 0;
            int col_index = -1;
            int row_count = 0;
            int row_index = -1;

            for (int group = 0; group < 3; group++)
            {
                if (val & col_groups[group][i])
                {
                    col_count++;
                    col_index = group * 3;
                }

                if (val & row_groups[group][i])
                {
                    row_count++;
                    row_index = group * 3;
                }
            }

            if (col_count == 1)
            {
                int count;
                const CellCoord *box_neighbors = get_neighbors(neighbors, i, col_index, NEIGHBOR_BOX, &count);
                bool candidate_found = false;

                for (int n = 0; n < count; n++)
                {
                    int neighbor_row = box_neighbors[n].row;
                    int neighbor_col = box_neighbors[n].col;

                    if (neighbor_row == i)
                    {
                        continue;
                    }

                    if (board[neighbor_row][neighbor_col] & val)
                    {
                        board[neighbor_row][neighbor_col] &= ~val;
                        candidate_found = true;
                    }
                }

                if (candidate_found)
                {
                    board_altered = true;
                }
            }

            if (row_count == 1)
            {
                int count;
                const CellCoord *box_neighbors = get_neighbors(neighbors, row_index, i, NEIGHBOR_BOX, &count);
                bool candidate_found = false;

                for (int n = 0; n < count; n++)
                {
                    int neighbor_row = box_neighbors[n].row;
                    int neighbor_col = box_neighbors[n].col;

                    if (neighbor_col == i)
                    {
                        continue;
                    }

                    if (board[neighbor_row][neighbor_col] & val)
                    {
                        board[neighbor_row][neighbor_col] &= ~val;
                        candidate_found = true;
                    }
                }

                if (candidate_found)
                {
                    board_altered = true;
                }
            }
        }
    }

    return board_altered;
}