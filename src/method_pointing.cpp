#include "method.hpp"
#include <set>

std::vector<std::shared_ptr<sudokuBoard_t>> PointingMethod::GetResults(const std::shared_ptr<sudokuBoard_t> board)
{
    std::vector<std::shared_ptr<sudokuBoard_t>> results;
    // Find digits in boxes that are tied to a row or column
    //
    for (int box = 0; box < 9; box++)
    {
        for (int val = 0; val < 9; val++)
        {
            std::set<int> rowSet;
            std::set<int> colSet;

            const auto bitVal = 1 << val;
            for (int boxCell = 0; boxCell < 9; boxCell++)
            {
                const auto cellIndex = boxIndexAndCellIndexToBoardIndex(box, boxCell);
                const int row = cellIndex / 9;
                const int col = cellIndex % 9;
                if (board[row][col].finalized)
                {
                    continue;
                }
                const uint16_t cellValue = board[row][col].candidates;

                // Value exists, but is not the only one
                if (cellValue & bitVal)
                {
                    colSet.insert(boxCell % 3);
                    rowSet.insert(boxCell / 3);
                }
            }

            if (colSet.size() == 1)
            {
                const int boxCol = *colSet.begin();
                const boardCoordinate_t coord = boxIndexAndCellIndexToBoardCoord(box, boxCol);
                const int refrow = coord.first;
                const int refcol = coord.second;
                bool candidateAdded = false;
                std::shared_ptr<sudokuBoard_t> result = std::make_shared<sudokuBoard_t>();
                for (int row = 0; row < 9; row++)
                {
                    const uint16_t bitVal = 1 << val;
                    if (!sameBox(refrow, refcol, row, refcol) 
                        && (bitVal & board[row][refcol].candidates)
                        && (bitVal != board[row][refcol].candidates))
                    {
                        result[row][refcol].candidates = bitVal;
                        candidateAdded = true;
                    }
                }
                if (candidateAdded)
                {
                    results.push_back(result);
                }
            }

            if (rowSet.size() == 1)
            {
                const int boxRow = *rowSet.begin();
                const boardCoordinate_t coord = boxIndexAndCellIndexToBoardCoord(box, boxRow * 3);
                const int refrow = coord.first;
                const int refcol = coord.second;
                bool candidateAdded = false;
                std::shared_ptr<sudokuBoard_t> result = std::make_shared<sudokuBoard_t>();
                for (int col = 0; col < 9; col++)
                {
                    const uint16_t bitVal = 1 << val;
                    if (!sameBox(refrow, col, refrow, refcol) && (board[refrow][col].candidates & bitVal) && (board[refrow][col].candidates != bitVal))
                    {
                        result[refrow][col].candidates = bitVal;
                        candidateAdded = true;
                    }
                }
                if (candidateAdded)
                {
                    results.push_back(result);
                }
            }
        }
    }
    return results;
}
