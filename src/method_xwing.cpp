#include "method.hpp"

std::vector<std::shared_ptr<sudokuBoard_t>> XWingMethod::GetResults(const std::shared_ptr<sudokuBoard_t> board)
{
    // For each column, check if a value only has two possible locations
    // and if there is another column with the same two candidates, in that
    // case, remove those values from all other columns in those rows if
    // there are any.
    std::vector<std::shared_ptr<sudokuBoard_t>> results;

    for (uint16_t bitShift = 0; bitShift < 9; bitShift++)
    {
        const auto val = 1 << bitShift;

        std::vector<uint16_t> valuesInCol[SUDOKU_BOARD_COLS];

        for (int col = 0; col < SUDOKU_BOARD_COLS; ++col)
        {
            for (int row = 0; row < SUDOKU_BOARD_ROWS; ++row)
            {
                if (board[row][col].finalized)
                {
                    continue;
                }
                if (board[row][col].candidates & val)
                {
                    valuesInCol[col].emplace_back(row);
                }
            }
        }

        // TODO: Can this be extended to blowfish or whatever its called?
        for (int cola = 0; cola < SUDOKU_BOARD_COLS; ++cola)
        {
            if (valuesInCol[cola].size() != 2)
            {
                continue;
            }
            for (int colb = 0; colb < SUDOKU_BOARD_COLS; ++colb)
            {
                if (cola == colb)
                {
                    continue;
                }
                if (valuesInCol[colb].size() != 2)
                {
                    continue;
                }

                if ((valuesInCol[cola][0] == valuesInCol[colb][0]) && (valuesInCol[cola][1] == valuesInCol[colb][1]))
                {
                    // XWing found
                    std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();

                    const int rowa = valuesInCol[cola][0];
                    const int rowb = valuesInCol[cola][1];

                    bool add = false;
                    for (int col = 0; col < SUDOKU_BOARD_COLS; col++)
                    {
                        if (col == cola || col == colb)
                        {
                            continue;
                        }
                        if (board[rowa][col].candidates & val)
                        {
                            removableCandidates[rowa][col].candidates = board[rowa][col].candidates & val;
                            add = true;
                        }
                        if (board[rowb][col].candidates & val)
                        {
                            removableCandidates[rowb][col].candidates = board[rowb][col].candidates & val;
                            add = true;
                        }
                    }
                    if (add)
                    {
                        results.emplace_back(removableCandidates);
                    }
                }
            }
        }
    }

    return results;
}