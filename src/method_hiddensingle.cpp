#include "method.hpp"

bool HiddenSingleMethod::UniqueInGroup(uint16_t row, uint16_t col, uint16_t val, const std::shared_ptr<sudokuBoard_t> board, Neighbors::NeighborType group)
{
    bool foundOther = false;
    for (const auto &[neighborRow, neighborCol] : m_neighbors.GetNeighbors({row, col}, group))
    {
        if (board[neighborRow][neighborCol].candidates & val)
        {
            return false;
        }
    }
    return true;
}

std::vector<std::shared_ptr<sudokuBoard_t>> HiddenSingleMethod::GetResults(const std::shared_ptr<sudokuBoard_t> board)
{
    std::vector<std::shared_ptr<sudokuBoard_t>> results;

    for (int row = 0; row < SUDOKU_BOARD_ROWS; row++)
    {
        for (int col = 0; col < SUDOKU_BOARD_COLS; col++)
        {
            if (board[row][col].finalized)
            {
                continue;
            }
            for (uint16_t bitShift = 0; bitShift < 9; bitShift++)
            {
                const auto val = 1 << bitShift;

                if (!(board[row][col].candidates & val))
                {
                    continue;
                }

                // This case is already handled
                if (board[row][col].candidates == val)
                {
                    continue;
                }

                // If a bit exists in the cell, check its row, col and box neighbors.
                // If unique in any of these groups, remove from all neighbors of these
                // groups.
                bool uniqueInRow = UniqueInGroup(row, col, val, board, Neighbors::ROW);

                bool uniqueInCol = false;
                if (!uniqueInRow)
                {
                    uniqueInCol = UniqueInGroup(row, col, val, board, Neighbors::COLUMN);
                }

                bool uniqueInBox = false;
                if (!uniqueInRow && !uniqueInCol)
                {
                    uniqueInBox = UniqueInGroup(row, col, val, board, Neighbors::BOX);
                }

                if (uniqueInRow || uniqueInCol || uniqueInBox)
                {
                    std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();
                    removableCandidates[row][col].candidates = board[row][col].candidates & ~val;
                    for (const auto &[neighborRow, neighborCol] : m_neighbors.GetNeighbors({row, col}, Neighbors::ALL))
                    {
                        if (board[neighborRow][neighborCol].candidates & val)
                        {
                            removableCandidates[neighborRow][neighborCol].candidates = val;
                        }
                    }

                    results.emplace_back(removableCandidates);
                }
            }
        }
    }
    return results;
}