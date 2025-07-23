#include "method.hpp"
#include <bitset>

std::vector<std::shared_ptr<sudokuBoard_t>> XYWingMethod::GetResults(const std::shared_ptr<sudokuBoard_t> board)
{
    // Find cells that only has 2 candidates and put them in a list.
    // Loop through the list of cells with two candidates and check
    // if a cell with the value AB can see two other cells with the
    // values AC and BC. In this case C can be removed from the intersection
    // of the AC and BC cells.
    std::vector<std::shared_ptr<sudokuBoard_t>> results;

    std::vector<std::pair<int, int>> twoCandidateCells;
    for (int row = 0; row < SUDOKU_BOARD_ROWS; ++row)
    {
        for (int col = 0; col < SUDOKU_BOARD_COLS; ++col)
        {
            if (board[row][col].finalized)
            {
                continue;
            }
            if (__builtin_popcount(board[row][col].candidates) == 2)
            {
                twoCandidateCells.push_back({row, col});
            }
        }
    }

    for (const auto &[cellRow, cellCol] : twoCandidateCells)
    {
        // Get the two bit indexes for the cell
        const uint16_t cellValue = board[cellRow][cellCol].candidates;
        const uint16_t lowerBit = cellValue & -cellValue;

        // __builtin_clz promoting to 32 bit
        const uint16_t upperBit = 1 << (31 - __builtin_clz(cellValue));

        // Find other cells that the current cell can see, and that has the same
        // lower bit set
        std::vector<std::pair<int, int>> sameLowerDigit;
        for (const auto &[cellRowA, cellColA] : twoCandidateCells)
        {
            const auto comparisonCellValue = board[cellRowA][cellColA].candidates;
            const bool hasBitSet = lowerBit & comparisonCellValue;
            if (!hasBitSet)
                continue;

            // Pairs should be caught in other algo, this also takes care
            // of comparing the same cell
            const bool hasSameDigits = cellValue == comparisonCellValue;
            if (hasSameDigits)
                continue;

            // If the ref cell can see the comparison cell, add it
            if (cellCol == cellColA || cellRow == cellRowA || sameBox(cellRow, cellCol, cellRowA, cellColA))
            {
                sameLowerDigit.push_back({cellRowA, cellColA});
            }
        }

        std::vector<std::pair<int, int>> sameUpperDigit;
        for (const auto &[cellRowA, cellColA] : twoCandidateCells)
        {
            const auto comparisonCellValue = board[cellRowA][cellColA].candidates;
            const bool hasBitSet = upperBit & comparisonCellValue;
            if (!hasBitSet)
                continue;

            // Pairs should be caught in other algo, this also takes care
            // of comparing the same cell
            const bool hasSameDigits = cellValue == comparisonCellValue;
            if (hasSameDigits)
                continue;

            // If the ref cell can see the comparison cell, add it
            if (cellCol == cellColA || cellRow == cellRowA || sameBox(cellRow, cellCol, cellRowA, cellColA))
            {
                sameUpperDigit.push_back({cellRowA, cellColA});
            }
        }

        // For each cell with the lowest bit set, check if there is a cell that it can see
        // with the upper bit set, and that they have a common "third" bit set
        for (const auto &[cellRowA, cellColA] : sameLowerDigit)
        {
            for (const auto &[cellRowB, cellColB] : sameUpperDigit)
            {
                // Skip own cell
                if (cellColA == cellColB && cellRowA == cellRowB)
                    continue;

                const uint16_t valA = board[cellRowA][cellColA].candidates;
                const uint16_t valB = board[cellRowB][cellColB].candidates;
                const uint16_t thirdBitA = valA - lowerBit;
                const uint16_t thirdBitB = valB - upperBit;
                const bool hasCommonThirdBitSet = thirdBitA == thirdBitB;

                if (!hasCommonThirdBitSet)
                    continue;

                // Check if they can be seen by a common cell, that has the third value
                // which is not one of the cells that 
                for (int row = 0; row < SUDOKU_BOARD_ROWS; ++row)
                {
                    for (int col = 0; col < SUDOKU_BOARD_COLS; ++col)
                    {
                        if (!(board[row][col].candidates & thirdBitA)) continue;
                        const bool isA = (row == cellRowA && col == cellColA);
                        const bool isB = (row == cellRowB && col == cellColB);
                        const bool canSeeA = (row == cellRowA || col == cellColA || sameBox(row, col, cellRowA, cellColA));
                        const bool canSeeB = (row == cellRowB || col == cellColB || sameBox(row, col, cellRowB, cellColB));
                        if (canSeeA && canSeeB && !(isA || isB))
                        {
                            std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();
                            removableCandidates[row][col].candidates = thirdBitA;
                            results.push_back(removableCandidates);
                        }
                    }
                }
            }
        }
    }

    return results;
}