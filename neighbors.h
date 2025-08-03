#pragma once

#include <stdint.h>
#include <stdbool.h>

#define BOARD_SIZE 9
#define MAX_NEIGHBORS 20  // Maximum possible neighbors for a cell

typedef struct {
    int row;
    int col;
} CellCoord;

typedef enum {
    NEIGHBOR_ROW,
    NEIGHBOR_COLUMN,
    NEIGHBOR_BOX,
    NEIGHBOR_ALL,
    NEIGHBOR_TYPE_COUNT
} NeighborType;

typedef struct {
    CellCoord neighbors[NEIGHBOR_TYPE_COUNT][BOARD_SIZE][BOARD_SIZE][MAX_NEIGHBORS];
    int neighbor_counts[NEIGHBOR_TYPE_COUNT][BOARD_SIZE][BOARD_SIZE];
} NeighborLookup;

void init_neighbors(NeighborLookup* lookup);
const CellCoord* get_neighbors(const NeighborLookup* lookup, int row, int col, 
                             NeighborType type, int* count);