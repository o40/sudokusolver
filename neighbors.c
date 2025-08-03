#include "neighbors.h"
#include <string.h>

static void add_neighbor(NeighborLookup *lookup, int row, int col,
                         NeighborType type, int neighbor_row, int neighbor_col)
{
    int idx = lookup->neighbor_counts[type][row][col];
    lookup->neighbors[type][row][col][idx].row = neighbor_row;
    lookup->neighbors[type][row][col][idx].col = neighbor_col;
    lookup->neighbor_counts[type][row][col]++;
}

void init_neighbors(NeighborLookup *lookup)
{
    memset(lookup, 0, sizeof(NeighborLookup));

    // Initialize ROW neighbors
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        for (int col = 0; col < BOARD_SIZE; col++)
        {
            for (int colb = 0; colb < BOARD_SIZE; colb++)
            {
                if (col != colb)
                {
                    add_neighbor(lookup, row, col, NEIGHBOR_ROW, row, colb);
                }
            }
        }
    }

    // Initialize COLUMN neighbors
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        for (int col = 0; col < BOARD_SIZE; col++)
        {
            for (int rowb = 0; rowb < BOARD_SIZE; rowb++)
            {
                if (row != rowb)
                {
                    add_neighbor(lookup, row, col, NEIGHBOR_COLUMN, rowb, col);
                }
            }
        }
    }

    // Initialize BOX neighbors
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        for (int col = 0; col < BOARD_SIZE; col++)
        {
            int box_row = (row / 3) * 3;
            int box_col = (col / 3) * 3;

            for (int r = box_row; r < box_row + 3; r++)
            {
                for (int c = box_col; c < box_col + 3; c++)
                {
                    if (r != row || c != col)
                    {
                        add_neighbor(lookup, row, col, NEIGHBOR_BOX, r, c);
                    }
                }
            }
        }
    }

    // Initialize ALL neighbors
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        for (int col = 0; col < BOARD_SIZE; col++)
        {
            bool added[BOARD_SIZE][BOARD_SIZE] = {false};

            // Add row neighbors
            for (int i = 0; i < lookup->neighbor_counts[NEIGHBOR_ROW][row][col]; i++)
            {
                CellCoord n = lookup->neighbors[NEIGHBOR_ROW][row][col][i];
                if (!added[n.row][n.col])
                {
                    add_neighbor(lookup, row, col, NEIGHBOR_ALL, n.row, n.col);
                    added[n.row][n.col] = true;
                }
            }

            // Add column neighbors
            for (int i = 0; i < lookup->neighbor_counts[NEIGHBOR_COLUMN][row][col]; i++)
            {
                CellCoord n = lookup->neighbors[NEIGHBOR_COLUMN][row][col][i];
                if (!added[n.row][n.col])
                {
                    add_neighbor(lookup, row, col, NEIGHBOR_ALL, n.row, n.col);
                    added[n.row][n.col] = true;
                }
            }

            // Add box neighbors
            for (int i = 0; i < lookup->neighbor_counts[NEIGHBOR_BOX][row][col]; i++)
            {
                CellCoord n = lookup->neighbors[NEIGHBOR_BOX][row][col][i];
                if (!added[n.row][n.col])
                {
                    add_neighbor(lookup, row, col, NEIGHBOR_ALL, n.row, n.col);
                    added[n.row][n.col] = true;
                }
            }
        }
    }
}

const CellCoord *get_neighbors(const NeighborLookup *lookup, int row, int col,
                               NeighborType type, int *count)
{
    *count = lookup->neighbor_counts[type][row][col];
    return lookup->neighbors[type][row][col];
}