#pragma once

#include <stdint.h>
#include "neighbors.h"

bool apply_singles_method(uint16_t board[][9], NeighborLookup *neighbors);
bool apply_hidden_singles_method(uint16_t board[][9], NeighborLookup *neighbors);
bool apply_pairs_method(uint16_t board[][9], NeighborLookup *neighbors);
bool apply_triplets_method(uint16_t board[][9], NeighborLookup *neighbors);
bool apply_quadruplets_method(uint16_t board[][9], NeighborLookup *neighbors);
bool apply_value_in_one_box_method(uint16_t board[][9], NeighborLookup *neighbors);
bool apply_pointing_method(uint16_t board[][9], NeighborLookup *neighbors);
bool apply_xwing_method(uint16_t board[][9], NeighborLookup *neighbors);
bool apply_xywing_method(uint16_t board[][9], NeighborLookup *neighbors);
bool apply_forcing_chain_method(uint16_t board[][9], NeighborLookup *neighbors);
typedef bool (*SolverMethod)(uint16_t[][9], NeighborLookup*);
bool apply_forcing_chain2_method(uint16_t board[][9], NeighborLookup *neighbors,
                               const SolverMethod *methods, int method_count);
bool apply_forcing_chain3_method(uint16_t board[][9], NeighborLookup *neighbors,
                               const SolverMethod *methods, int method_count);

