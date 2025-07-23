#include "method.hpp"

void ForcingChainMethod::FindSinglesInNeighbors(
    int row,
    int col,
    uint16_t val,
    std::shared_ptr<sudokuBoard_t> board)
{
    for (const auto &[neighborRow, neighborCol] : m_neighbors.GetNeighbors({row, col}, Neighbors::ALL))
    {
        uint16_t boardVal = board[neighborRow][neighborCol].candidates;
        if (__builtin_popcount(boardVal) == 2 && (boardVal & val))
        {
            board[neighborRow][neighborCol].candidates -= val;
            FindSinglesInNeighbors(neighborRow, neighborCol, board[neighborRow][neighborCol].candidates, board);
        }
    }
}

std::vector<std::shared_ptr<sudokuBoard_t>> ForcingChainMethod::GetResults(const std::shared_ptr<sudokuBoard_t> board)
{
    std::vector<std::shared_ptr<sudokuBoard_t>> results;

    for (int col = 0; col < SUDOKU_BOARD_COLS; ++col)
    {
        for (int row = 0; row < SUDOKU_BOARD_ROWS; ++row)
        {
            if (board[row][col].finalized)
            {
                continue;
            }
            if (__builtin_popcount(board[row][col].candidates) != 2)
            {
                continue;
            }
            // Get the two candidate masks
            const uint16_t cellValue = board[row][col].candidates;
            const uint16_t lowerBit = cellValue & -cellValue;
            const uint16_t upperBit = 1 << (31 - __builtin_clz(cellValue));

            std::shared_ptr<sudokuBoard_t> lowerBoard = std::make_shared<sudokuBoard_t>();
            std::shared_ptr<sudokuBoard_t> upperBoard = std::make_shared<sudokuBoard_t>();

            // TODO: Make this copy less ugly
            std::copy(&board[0][0], &board[0][0] + 81, &lowerBoard[0][0]);
            std::copy(&board[0][0], &board[0][0] + 81, &upperBoard[0][0]);

            FindSinglesInNeighbors(row, col, lowerBit, lowerBoard);
            FindSinglesInNeighbors(row, col, upperBit, upperBoard);

            // Check if lowerBoard and upperBoard has common singles that are not singles
            // in the original board
            bool candidateFound = false;
            std::shared_ptr<sudokuBoard_t> result = std::make_shared<sudokuBoard_t>();
            for (int colb = 0; colb < SUDOKU_BOARD_COLS; ++colb)
            {
                for (int rowb = 0; rowb < SUDOKU_BOARD_ROWS; ++rowb)
                {
                    if (__builtin_popcount(lowerBoard[rowb][colb].candidates) != 1) continue;
                    if (__builtin_popcount(upperBoard[rowb][colb].candidates) != 1) continue;
                    if (__builtin_popcount(board[rowb][colb].candidates) == 1) continue;
                    if (lowerBoard[rowb][colb].candidates != upperBoard[rowb][colb].candidates) continue;
                    if (row == rowb && col == colb) continue;

                    candidateFound = true;
                    // Exclude the bit that is not set
                    result[rowb][colb].candidates = board[rowb][colb].candidates ^ lowerBoard[rowb][colb].candidates;
                }
            }

            if (candidateFound)
            {
                results.push_back(result);
            }
        }
    }

    return results;
}