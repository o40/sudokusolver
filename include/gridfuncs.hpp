#pragma once

#include <cstdint>
#include <memory>

bool sameRow(int i, int j);
bool sameCol(int i, int j);
int blockIndex(int i);
int sameBlock(int i, int j);
bool getRemovableCellValuesFromSingles(const uint16_t *board, std::shared_ptr<uint16_t[81]> removableCellValues);
