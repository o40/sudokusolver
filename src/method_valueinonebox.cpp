#include "method.hpp"

/**
 * Values in groups of three column-wise and row-wise. To be used
 * to check if values only exists in one of the three groups.
 */
void createGroups(uint16_t colGroups[][9], uint16_t rowGroups[][9], const std::shared_ptr<sudokuBoard_t> board)
{
    for (int i = 0; i < 9; i++)
    {
        colGroups[0][i] = board[i][0].candidates | board[i][1].candidates | board[i][2].candidates;
        colGroups[1][i] = board[i][3].candidates | board[i][4].candidates | board[i][5].candidates;
        colGroups[2][i] = board[i][6].candidates | board[i][7].candidates | board[i][8].candidates;

        rowGroups[0][i] = board[0][i].candidates | board[1][i].candidates | board[2][i].candidates;
        rowGroups[1][i] = board[3][i].candidates | board[4][i].candidates | board[5][i].candidates;
        rowGroups[2][i] = board[6][i].candidates | board[7][i].candidates | board[8][i].candidates;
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
                    if (board[neighborRow][neighborCol].candidates & val)
                    {
                        removableCandidates[neighborRow][neighborCol].candidates = val;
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
                    if (board[neighborRow][neighborCol].candidates & val)
                    {
                        removableCandidates[neighborRow][neighborCol].candidates = val;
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