#include "method.hpp"
#include "boardutils.hpp"

ForcingChain3Method::ForcingChain3Method(std::vector<std::shared_ptr<Method>> methods)
{
    m_methods = methods;
}

std::vector<std::shared_ptr<sudokuBoard_t>> ForcingChain3Method::GetResults(const std::shared_ptr<sudokuBoard_t> board)
{
    std::vector<std::shared_ptr<sudokuBoard_t>> results;

    for (int val = 0; val < SUDOKU_BOARD_VALS; ++val)
    {
        const int bitVal = 1 << val;
        for (int col = 0; col < SUDOKU_BOARD_COLS; ++col)
        {
            std::vector<int> setBitIndex;
            for (int row = 0; row < SUDOKU_BOARD_ROWS; ++row)
            {
                if (board[row][col].finalized)
                {
                    continue;
                }
                if (setBitIndex.size() > 2)
                {
                    break;
                }
                if (board[row][col].candidates & bitVal)
                {
                    setBitIndex.push_back(row);
                }
            }
            if (setBitIndex.size() == 2)
            {
                std::shared_ptr<sudokuBoard_t> boardA = std::make_shared<sudokuBoard_t>();
                std::shared_ptr<sudokuBoard_t> boardB = std::make_shared<sudokuBoard_t>();
                std::copy(&board[0][0], &board[0][0] + 81, &boardA[0][0]);
                std::copy(&board[0][0], &board[0][0] + 81, &boardB[0][0]);
                boardA[setBitIndex[0]][col].candidates = bitVal;
                boardB[setBitIndex[1]][col].candidates = bitVal;

                {
                    bool candidatesRemoved = true;
                    while (candidatesRemoved)
                    {
                        candidatesRemoved = false;

                        for (const auto &method : m_methods)
                        {
                            auto result = method->GetResults(boardA);
                            for (auto candidates : result)
                            {
                                removeCandidates(boardA, candidates);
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
                            auto result = method->GetResults(boardB);
                            for (auto candidates : result)
                            {
                                removeCandidates(boardB, candidates);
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
                                if (!(boardA[rowb][colb].candidates & val) && !(boardB[rowb][colb].candidates & val))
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

        // Iterate over cols
        for (int row = 0; row < SUDOKU_BOARD_ROWS; ++row)
        {
            std::vector<int> setBitIndex;
            for (int col = 0; col < SUDOKU_BOARD_COLS; ++col)
            {
                if (setBitIndex.size() > 2)
                {
                    break;
                }
                if (board[row][col].candidates & bitVal)
                {
                    setBitIndex.push_back(col);
                }
            }
            if (setBitIndex.size() == 2)
            {
                std::shared_ptr<sudokuBoard_t> boardA = std::make_shared<sudokuBoard_t>();
                std::shared_ptr<sudokuBoard_t> boardB = std::make_shared<sudokuBoard_t>();
                std::copy(&board[0][0], &board[0][0] + 81, &boardA[0][0]);
                std::copy(&board[0][0], &board[0][0] + 81, &boardB[0][0]);
                boardA[row][setBitIndex[0]].candidates = bitVal;
                boardB[row][setBitIndex[1]].candidates = bitVal;

                {
                    bool candidatesRemoved = true;
                    while (candidatesRemoved)
                    {
                        candidatesRemoved = false;

                        for (const auto &method : m_methods)
                        {
                            auto result = method->GetResults(boardA);
                            for (auto candidates : result)
                            {
                                removeCandidates(boardA, candidates);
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
                            auto result = method->GetResults(boardB);
                            for (auto candidates : result)
                            {
                                removeCandidates(boardB, candidates);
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
                                if (!(boardA[rowb][colb].candidates & val) && !(boardB[rowb][colb].candidates & val))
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
    }

    // TODO: Add the same for box
    return results;
}