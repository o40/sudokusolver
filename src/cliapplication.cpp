#include <cstring>
#include <cstdint>
#include <stdio.h>

#include "types.hpp"
#include "method.hpp"
#include <string>
#include <iostream>
#include <fstream>
#include <memory>

void printBoard(std::string board)
{
    for (int i = 0; i < 81; i++)
    {
        if (i % 9 == 0)
        {
            std::cout << std::endl;
        }
        std::cout << board.at(i);
    }
    std::cout << std::endl;
}

int main(int argc, const char *argv[])
{
    if (argc != 2)
    {
        std::cout << "Supply a path to a csv or bin containing sudoku data" << std::endl;
    }

    std::cout << "Reading: " << argv[1] << std::endl;

    std::string path = argv[1];

    std::ifstream file(path, std::ios::in);

    std::string sudokudata;

    unsigned int correctlySolved = 0;
    unsigned int incorrectlySolved = 0;

    int i = 0;
    while (file >> sudokudata)
    {
        if (sudokudata.length() != 163)
        {
            std::cout << "skipping row: " << sudokudata << std::endl;
            continue;
        }
        std::string puzzle = sudokudata.substr(0, 81);
        std::string solution = sudokudata.substr(82, 81);
        // std::cout << puzzle << std::endl;
        // std::cout << solution << std::endl;

        // printBoard(puzzle);

        std::shared_ptr<sudokuBoard_t> board = std::make_shared<sudokuBoard_t>();
        cvsRowToBoard(puzzle, board);

        auto result = SinglesMethod::GetResults(board);
        while (result.size() > 0)
        {
            std::shared_ptr<sudokuBoard_t> candidates = result[0];
            for (size_t i = 0; i < SUDOKU_BOARD_LENGTH; ++i)
            {
                board[i] &= ~candidates[i];
            }

            // printBoard(boardToString(board));

            result = SinglesMethod::GetResults(board);
        }

        // std::cout << boardToString(board) << std::endl;
        std::string calculatedBoard = boardToString(board);
        if (calculatedBoard.compare(solution) == 0)
        {
            // std::cout << "Successfully solved" << std::endl;
            correctlySolved++;
        }
        else
        {
            incorrectlySolved++;
            /* std::cout << "Solve failed" << std::endl;
            std::cout << "Solution:" << solution << std::endl;
            std::cout << "Calculat:" << calculatedBoard << std::endl; */
        }
        ++i;
        if (i % 10000 == 0)
        {
            std::cout << i << std::endl;
        }
        if ( i > 10000) 
        {
            break;
        }
    }
    std::cout << "Correct:   " << correctlySolved << std::endl;
    std::cout << "Incorrect: " << incorrectlySolved << std::endl;
    std::cout << "Percentage: " <<  ((float)correctlySolved / (incorrectlySolved + correctlySolved)) * 100 << std::endl;

    return 0;

    /* printf("Board length: %zu, (%s)\n", boardInput.length(),  boardInput.c_str());

    // TODO: Error check that the input is 81 characters
    uint16_t board[81];

    int i = 0;
    for (const char& c: boardInput)
    {
        board[i] = std::stoi(std::string(1, c));
        i++;
    }

    return 0; */
}