#include "method.hpp"

/**
 * Values in groups of three column-wise and row-wise. To be used
 * to check if values only exists in one of the three groups.
 */
void createGroups(uint16_t colGroups[][9], uint16_t rowGroups[][9], const std::shared_ptr<sudokuBoard_t> board)
{
    for (int i = 0; i < 9; i++)
    {
        colGroups[0][i] = board[i][0] | board[i][1] | board[i][2];
        colGroups[1][i] = board[i][3] | board[i][4] | board[i][5];
        colGroups[2][i] = board[i][6] | board[i][7] | board[i][8];

        rowGroups[0][i] = board[0][i] | board[1][i] | board[2][i];
        rowGroups[1][i] = board[3][i] | board[4][i] | board[5][i];
        rowGroups[2][i] = board[6][i] | board[7][i] | board[8][i];
    }
}

std::vector<std::shared_ptr<sudokuBoard_t>> ValueOnlyInOneBoxMethod::GetResults(const std::shared_ptr<sudokuBoard_t> board)
{
    std::vector<std::shared_ptr<sudokuBoard_t>> results;

    // Row groups and col groups
    uint16_t colGroups[3][9];
    uint16_t rowGroups[3][9];
    createGroups(colGroups, rowGroups, board);

    for (int value = 0; value < 9; value++)
    {
        const uint16_t val = 1 << value;

        int colCount = 0;
        int colIndex = -1;
        int rowCount = 0;
        int rowIndex = -1;

        for (int i = 0; i < 9; i++)
        {
            for (int group = 0; group < 3; group++)
            {
                if (val & colGroups[group][i])
                {
                    colCount++;
                    colIndex = group * 3;
                }

                if (val & rowGroups[group][i])
                {
                    rowCount++;
                    rowIndex = group * 3;
                }
            }

            if (colCount == 1)
            {
                std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();
                bool candidateFound = false;
                const auto &neighbors = m_neighbors.GetNeighbors({i, colIndex}, Neighbors::BOX);
                for (const auto &[neighborRow, neighborCol] : neighbors)
                {
                    if (neighborRow == i)
                    {
                        continue;
                    }
                    if (board[neighborRow][neighborCol] & val)
                    {
                        removableCandidates[neighborRow][neighborCol] = val;
                        candidateFound = true;
                    }
                }

                if (candidateFound)
                {
                    results.push_back(removableCandidates);
                }
            }

            if (rowCount == 1)
            {
                std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();
                bool candidateFound = false;
                const auto &neighbors = m_neighbors.GetNeighbors({rowIndex, i}, Neighbors::BOX);
                for (const auto &[neighborRow, neighborCol] : neighbors)
                {
                    if (neighborCol == i)
                    {
                        continue;
                    }
                    if (board[neighborRow][neighborCol] & val)
                    {
                        removableCandidates[neighborRow][neighborCol] = val;
                        candidateFound = true;
                    }
                }

                if (candidateFound)
                {
                    results.push_back(removableCandidates);
                }
            }
        }
    }

    return results;
}