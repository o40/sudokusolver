#include <unordered_map>

#include "method.hpp"

PairsMethod::PairsMethod()
{
}

std::vector<std::shared_ptr<sudokuBoard_t>> PairsMethod::GetResults(const std::shared_ptr<sudokuBoard_t> board)
{
    std::vector<std::shared_ptr<sudokuBoard_t>> results;
    // For each box, line and column, check for pairs

    // TODO: Simplify, generalize
    // TODO: Add checking for triplets and quadruplets in this method (general tuplets)
    std::unordered_map<uint16_t, uint16_t> rowPairs[9];
    std::unordered_map<uint16_t, uint16_t> colPairs[9];
    std::unordered_map<uint16_t, uint16_t> boxPairs[9];

    for (int row = 0; row < 9; row++)
    {
        for (int col = 0; col < 9; col++)
        {
            if (board[row][col].finalized)
            {
                continue;
            }
            auto cellValue = board[row][col].candidates;
            int bitsSet = __builtin_popcount(cellValue);

            if (bitsSet == 2)
            {
                rowPairs[row][cellValue] += 1;
                colPairs[col][cellValue] += 1;
                boxPairs[boxIndex(row, col)][cellValue] += 1;
            }
        }
    }

    for (size_t rowIndex = 0; rowIndex < 9; rowIndex++)
    {
        const auto row = rowPairs[rowIndex];
        for (const auto &[key, value] : row)
        {
            if (value == 2)
            {
                bool candidateFound = false;
                std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();

                for (int colIndex = 0; colIndex < 9; colIndex++)
                {
                    uint16_t cellValue = board[rowIndex][colIndex].candidates;
                    if (cellValue != key && (cellValue & key))
                    {
                        removableCandidates[rowIndex][colIndex].candidates = key;
                        candidateFound = true;
                    }
                }
                if (candidateFound)
                    results.push_back(removableCandidates);
            }
        }
    }

    for (size_t colIndex = 0; colIndex < 9; colIndex++)
    {
        const auto col = colPairs[colIndex];
        // TODO: Rename variables. Break out to function???
        for (const auto &[key, value] : col)
        {
            if (value == 2)
            {
                std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();
                bool candidateFound = false;

                for (int rowIndex = 0; rowIndex < 9; rowIndex++)
                {
                    auto cellValue = board[rowIndex][colIndex].candidates;
                    if (cellValue != key && (cellValue & key))
                    {
                        candidateFound = true;
                        removableCandidates[rowIndex][colIndex].candidates = key;
                    }
                }
                if (candidateFound)
                    results.push_back(removableCandidates);
            }
        }
    }

    for (size_t boxIndex = 0; boxIndex < 9; boxIndex++)
    {
        const auto box = boxPairs[boxIndex];
        for (const auto &[key, value] : box)
        {
            if (value == 2)
            {
                bool candidateFound = false;
                std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();

                for (int cellIndex = 0; cellIndex < 9; cellIndex++)
                {
                    auto boardIndex = boxIndexAndCellIndexToBoardIndex(boxIndex, cellIndex);
                    // TODO: Refactor
                    const int row = boardIndex / 9;
                    const int col = boardIndex % 9;
                    auto cellValue = board[row][col].candidates;
                    if (cellValue != key && (cellValue & key))
                    {
                        candidateFound = true;
                        removableCandidates[row][col].candidates = key;
                    }
                }
                if (candidateFound)
                    results.push_back(removableCandidates);
            }
        }
    }

    return results;
}

