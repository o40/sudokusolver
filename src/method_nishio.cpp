#include "method.hpp"
#include "boardutils.hpp"

std::vector<std::shared_ptr<sudokuBoard_t>> NishioMethod::GetResults(const std::shared_ptr<sudokuBoard_t> board)
{
    std::vector<std::shared_ptr<sudokuBoard_t>> results;

    std::vector<std::shared_ptr<Method>> methods;
    methods.push_back(std::make_shared<SinglesMethod>());
    methods.push_back(std::make_shared<PairsMethod>());
    methods.push_back(std::make_shared<TripletsMethod>());
    methods.push_back(std::make_shared<PointingMethod>());
    methods.push_back(std::make_shared<HiddenSingleMethod>());
    methods.push_back(std::make_shared<ValueOnlyInOneBoxMethod>());
    methods.push_back(std::make_shared<XWingMethod>());
    methods.push_back(std::make_shared<XYWingMethod>());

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

            lowerBoard[row][col].candidates -= upperBit;
            upperBoard[row][col].candidates -= lowerBit;

            {
                bool candidatesRemoved = true;
                while (candidatesRemoved)
                {
                    candidatesRemoved = false;

                    for (const auto &method : methods)
                    {
                        auto result = method->GetResults(lowerBoard);
                        for (auto candidates : result)
                        {
                            removeCandidates(lowerBoard, candidates);
                            candidatesRemoved = true;
                            break;
                        }
                    }
                }
            }
            {
                bool candidatesRemoved = true;
                while (candidatesRemoved)
                {
                    candidatesRemoved = false;

                    for (const auto &method : methods)
                    {
                        auto result = method->GetResults(upperBoard);
                        for (auto candidates : result)
                        {
                            removeCandidates(upperBoard, candidates);
                            candidatesRemoved = true;
                            break;
                        }
                    }
                }
            }

            // If one of the two boards got solved. Keep it!
            if (isSolved(upperBoard))
            {
                std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();
                for (int rowb = 0; rowb < SUDOKU_BOARD_ROWS; ++rowb)
                {
                    for (int colb = 0; colb < SUDOKU_BOARD_COLS; ++colb)
                    {
                        removableCandidates[rowb][colb].candidates = board[rowb][colb].candidates ^ upperBoard[rowb][colb].candidates;
                    }
                }
                results.push_back(removableCandidates);
            }
            else if (isSolved(lowerBoard))
            {
                std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();
                for (int rowb = 0; rowb < SUDOKU_BOARD_ROWS; ++rowb)
                {
                    for (int colb = 0; colb < SUDOKU_BOARD_COLS; ++colb)
                    {
                        removableCandidates[rowb][colb].candidates = board[rowb][colb].candidates ^ lowerBoard[rowb][colb].candidates;
                    }
                }
                results.push_back(removableCandidates);
            }
        }
    }
    return results;
}