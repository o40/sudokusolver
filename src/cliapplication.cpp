#include <cstring>
#include <cstdint>
#include <stdio.h>

#include "types.hpp"
#include "method.hpp"
#include "boardutils.hpp"
#include <string>
#include <iostream>
#include <fstream>
#include <memory>

struct PuzzleData {
    std::shared_ptr<sudokuBoard_t> board;
    std::string solution;
};

std::vector<std::shared_ptr<Method>> SetUpMethods()
{
    std::vector<std::shared_ptr<Method>> methods;
    methods.push_back(std::make_shared<SinglesMethod>());
    methods.push_back(std::make_shared<HiddenSingleMethod>());
    methods.push_back(std::make_shared<PairsMethod>());
    methods.push_back(std::make_shared<TripletsMethod>());
    methods.push_back(std::make_shared<PointingMethod>());
    methods.push_back(std::make_shared<ValueOnlyInOneBoxMethod>());
    methods.push_back(std::make_shared<XWingMethod>());
    methods.push_back(std::make_shared<XYWingMethod>());
    const auto forcingChain2 = std::make_shared<ForcingChain2Method>(methods);
    const auto forcingChain3 = std::make_shared<ForcingChain3Method>(methods);
    methods.push_back(std::make_shared<ForcingChainMethod>());
    methods.push_back(forcingChain2);
    methods.push_back(forcingChain3);
    // methods.push_back(std::make_shared<NishioMethod>());
    return methods;
}

int main(int argc, const char *argv[])
{
    if (argc != 2)
    {
        std::cout << "Supply a path to a csv or bin containing sudoku data" << std::endl;
    }

    std::string path = argv[1];
    std::ifstream file(path, std::ios::in);

    std::vector<std::shared_ptr<Method>> methods = SetUpMethods();

    std::vector<PuzzleData> puzzles;
    std::string line;
    while (std::getline(file, line))
    {
        if (line.length() == 163) {
            PuzzleData puzzle;
            puzzle.board = std::make_shared<sudokuBoard_t>();
            csvRowToBoard(line.substr(0, 81), puzzle.board);
            puzzle.solution = line.substr(82, 81);
            puzzles.push_back(std::move(puzzle));
        }
    }

    unsigned int correctlySolved = 0;
    unsigned int incorrectlySolved = 0;
    #pragma omp parallel for reduction(+ : correctlySolved, incorrectlySolved)
    for (int i = 0; i < puzzles.size(); ++i)
    {
        auto board = puzzles[i].board;

        bool candidatesRemoved = true;
        while (candidatesRemoved)
        {
            candidatesRemoved = false;

            for (const auto &method : methods)
            {
                auto result = method->GetResults(board);
                for (auto candidates : result)
                {
                    removeCandidates(board, candidates);
                    candidatesRemoved = true;
                }
                if (candidatesRemoved)
                {
                    break;
                }
            }
        }

        std::string calculatedBoard = boardToString(board);
        if (calculatedBoard.compare(puzzles[i].solution) == 0)
        {
            correctlySolved++;
        }
        else
        {
            incorrectlySolved++;
            std::cout << boardToString(puzzles[i].board) << "," << puzzles[i].solution << std::endl;
        }
    }
    std::cout << "Correct:   " << correctlySolved << std::endl;
    std::cout << "Incorrect: " << incorrectlySolved << std::endl;
    std::cout << "Percentage: " << ((float)correctlySolved / (incorrectlySolved + correctlySolved)) * 100 << std::endl;

    return 0;
}