#include "method.hpp"

std::vector<std::shared_ptr<sudokuBoard_t>> SinglesMethod::GetResults(const std::shared_ptr<sudokuBoard_t> board)
{
    std::vector<std::shared_ptr<sudokuBoard_t>> results;
    std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();
    bool foundCandidates = this->getRemovableCandidates(board, removableCandidates);
    if (foundCandidates)
    {
        results.push_back(removableCandidates);
    }
    return results;
}

bool SinglesMethod::getRemovableCandidates(const std::shared_ptr<sudokuBoard_t> board,
                                           std::shared_ptr<sudokuBoard_t> removableCellValues)
{
    bool removedSingles = false;

    for (int row = 0; row < SUDOKU_BOARD_ROWS; ++row)
    {
        for (int col = 0; col < SUDOKU_BOARD_COLS; ++col)
        {
            if (board[row][col].finalized)
            {
                continue;
            }
            const auto val = board[row][col].candidates;
            if (__builtin_popcount(val) == 1)
            {
                const auto& neighbors = m_neighbors.GetNeighbors({row, col}, Neighbors::ALL);
                for (const auto &[neighborRow, neighborCol] : neighbors)
                {
                    if (val & board[neighborRow][neighborCol].candidates)
                    {
                        removableCellValues[neighborRow][neighborCol].candidates |= val;
                        removedSingles = true;
                        board[row][col].finalized = true;
                    }
                }
            }
        }
    }

    return removedSingles;
}
