#include "method.hpp"
#include "boardutils.hpp"

ForcingChain2Method::ForcingChain2Method(std::vector<std::shared_ptr<Method>> methods)
{
    m_methods = methods;
}


std::vector<std::shared_ptr<sudokuBoard_t>> ForcingChain2Method::GetResults(const std::shared_ptr<sudokuBoard_t> board)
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

            lowerBoard[row][col].candidates -= upperBit;
            upperBoard[row][col].candidates -= lowerBit;

            {
                bool candidatesRemoved = true;
                while (candidatesRemoved)
                {
                    candidatesRemoved = false;

                    for (const auto &method : m_methods)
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

                    for (const auto &method : m_methods)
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

            std::shared_ptr<sudokuBoard_t> removableCandidates = std::make_shared<sudokuBoard_t>();
            bool candidateFound = false;

            // Check for values that are set in the original board, but unset in both
            // chain boards
            for (int value = 0; value < 9; value++)
            {
                const uint32_t val = 1 << value;
                for (int colb = 0; colb < SUDOKU_BOARD_COLS; ++colb)
                {
                    for (int rowb = 0; rowb < SUDOKU_BOARD_ROWS; ++rowb)
                    {
                        if (board[rowb][colb].candidates & val)
                        {
                            if (!(lowerBoard[rowb][colb].candidates & val) && !(upperBoard[rowb][colb].candidates & val))
                            {
                                candidateFound = true;
                                removableCandidates[rowb][colb].candidates |= val;
                            }
                        }
                    }
                }
            }
            if (candidateFound)
            {
                results.push_back(removableCandidates);
                return results;
            }
        }
    }
    return results;
}