#include "method.hpp"

std::vector<std::shared_ptr<sudokuBoard_t>> TripletsMethod::GetResults(const std::shared_ptr<sudokuBoard_t> board)
{
    std::vector<std::shared_ptr<sudokuBoard_t>> results;

    // Iterate over all combinations of three cells to see if any has only
    // three bits in common.
    for (int row = 0; row < SUDOKU_BOARD_ROWS; row++)
    {
        for (int i = 0; i < 7; ++i)
        {
            if (__builtin_popcount(board[row][i].candidates) == 1)
                continue;
            for (int j = i + 1; j < 8; ++j)
            {
                if (__builtin_popcount(board[row][j].candidates) == 1)
                    continue;
                for (int k = j + 1; k < 9; ++k)
                {
                    if (__builtin_popcount(board[row][k].candidates) == 1)
                        continue;
                    const uint16_t commonBits = board[row][i].candidates | board[row][j].candidates | board[row][k].candidates;
                    if (__builtin_popcount(commonBits) <= 3)
                    {
                        // These commonBits can be removed from all cells in this row
                        std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();
                        bool candidateFound = false;
                        for (int col = 0; col < SUDOKU_BOARD_COLS; col++)
                        {
                            if (board[row][col].candidates & ~commonBits && board[row][col].candidates & commonBits)
                            {
                                removableCandidates[row][col].candidates = board[row][col].candidates & commonBits;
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
        }
    }

    for (int col = 0; col < SUDOKU_BOARD_ROWS; col++)
    {
        for (int i = 0; i < 7; ++i)
        {
            if (__builtin_popcount(board[i][col].candidates) == 1)
                continue;
            for (int j = i + 1; j < 8; ++j)
            {
                if (__builtin_popcount(board[j][col].candidates) == 1)
                    continue;
                for (int k = j + 1; k < 9; ++k)
                {
                    if (__builtin_popcount(board[k][col].candidates) == 1)
                        continue;
                    const uint16_t commonBits = board[i][col].candidates | board[j][col].candidates | board[k][col].candidates;
                    if (__builtin_popcount(commonBits) <= 3)
                    {
                        // These commonBits can be removed from all cells in this row
                        std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();
                        bool candidateFound = false;
                        for (int row = 0; row < SUDOKU_BOARD_COLS; row++)
                        {
                            if (board[row][col].candidates & ~commonBits && board[row][col].candidates & commonBits)
                            {
                                removableCandidates[row][col].candidates = board[row][col].candidates & commonBits;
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
        }
    }


    // TODO: Figure out how to nicely iterate over cells in a box
    for (int box = 0; box < SUDOKU_BOARD_BOXS; box++)
    {
        for (int i = 0; i < 7; ++i)
        {
            for (int j = i + 1; j < 8; ++j)
            {
                for (int k = j + 1; k < 9; ++k)
                {
                    const boardCoordinate_t coordi = boxIndexAndCellIndexToBoardCoord(box, i);
                    const boardCoordinate_t coordj = boxIndexAndCellIndexToBoardCoord(box, j);
                    const boardCoordinate_t coordk = boxIndexAndCellIndexToBoardCoord(box, k);
                    if (__builtin_popcount(board[coordi.first][coordi.second].candidates) == 1)
                        continue;
                    if (__builtin_popcount(board[coordj.first][coordj.second].candidates) == 1)
                        continue;
                    if (__builtin_popcount(board[coordk.first][coordk.second].candidates) == 1)
                        continue;
                    const uint16_t commonBits = board[coordi.first][coordi.second].candidates | board[coordj.first][coordj.second].candidates | board[coordk.first][coordk.second].candidates;
                    if (__builtin_popcount(commonBits) <= 3)
                    {
                        // These commonBits can be removed from all cells in this box
                        std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();
                        bool candidateFound = false;
                        for (int cell = 0; cell < SUDOKU_BOARD_COLS; cell++)
                        {
                            const auto coord = boxIndexAndCellIndexToBoardCoord(box, cell);
                            const auto row = coord.first;
                            const auto col = coord.second;
                            if (board[row][col].candidates & ~commonBits && board[row][col].candidates & commonBits)
                            {
                                removableCandidates[row][col].candidates = board[row][col].candidates & commonBits;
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
        }
    }

    return results;
}
