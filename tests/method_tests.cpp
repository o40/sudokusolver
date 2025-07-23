#include <gtest/gtest.h>
#include "method.hpp"
#include "types.hpp"
#include "boardutils.hpp"

TEST(SinglesMethodTest, CheckThatSinglesMethodCanSolveEasySudoku)
{
    std::string input = "070000043040009610800634900094052000358460020000800530080070091902100005007040802";
    std::string solution = "679518243543729618821634957794352186358461729216897534485276391962183475137945862";

    SinglesMethod singlesMethod = SinglesMethod();
    std::shared_ptr<sudokuBoard_t> board = std::make_shared<sudokuBoard_t>();
    csvRowToBoard(input, board);

    for (size_t i = 0; i < 10; i++)
    {
        std::vector<std::shared_ptr<sudokuBoard_t>> result = singlesMethod.GetResults(board);
        if (result.size() <= 0)
        {
            break;
        }
        std::shared_ptr<sudokuBoard_t> candidates = result[0];
        removeCandidates(board, candidates);
    }

    std::string resultingBoard = boardToString(board);

    ASSERT_EQ(resultingBoard, solution);
}

TEST(PairsMethodTests, TestPairsRemovesSameDigitsInRow)
{
    PairsMethod pairsMethod = PairsMethod();
    std::shared_ptr<sudokuBoard_t> board = std::make_shared<sudokuBoard_t>();
    board[0][0].candidates = 0b00001001;
    board[8][0].candidates = 0b00001001;
    board[1][0].candidates = 0b00011111;
    board[2][0].candidates = 0b00011111;
    board[3][0].candidates = 0b00011111;
    board[4][0].candidates = 0b00011111;
    board[5][0].candidates = 0b00011111;
    board[6][0].candidates = 0b00011111;
    board[7][0].candidates = 0b00011111;

    auto results = pairsMethod.GetResults(board);
    ASSERT_EQ(results.size(), 1);
    auto result = results[0];

    ASSERT_EQ(result[0][0].candidates, 0b00000000);
    ASSERT_EQ(result[8][0].candidates, 0b00000000);
    ASSERT_EQ(result[1][0].candidates, 0b00001001);
    ASSERT_EQ(result[2][0].candidates, 0b00001001);
    ASSERT_EQ(result[3][0].candidates, 0b00001001);
    ASSERT_EQ(result[4][0].candidates, 0b00001001);
    ASSERT_EQ(result[5][0].candidates, 0b00001001);
    ASSERT_EQ(result[6][0].candidates, 0b00001001);
    ASSERT_EQ(result[7][0].candidates, 0b00001001);

}

TEST(PairsMethodTests, TestFindPairsInBox)
{
   PairsMethod pairsMethod = PairsMethod();
    std::shared_ptr<sudokuBoard_t> board = std::make_shared<sudokuBoard_t>();
    board[0][0].candidates = 0b00001001;
    board[1][0].candidates = 0b00011111;
    board[2][0].candidates = 0b00011111;
    board[0][1].candidates = 0b00011111;
    board[1][1].candidates = 0b00011111;
    board[2][1].candidates = 0b00011111;
    board[0][2].candidates = 0b00011111;
    board[1][2].candidates = 0b00011111;
    board[2][2].candidates = 0b00001001;

    auto results = pairsMethod.GetResults(board);
    ASSERT_EQ(results.size(), 1);
    auto result = results[0];

    ASSERT_EQ(result[0][0].candidates, 0b00000000);
    ASSERT_EQ(result[1][0].candidates, 0b00001001);
    ASSERT_EQ(result[2][0].candidates, 0b00001001);
    ASSERT_EQ(result[0][1].candidates, 0b00001001);
    ASSERT_EQ(result[1][1].candidates, 0b00001001);
    ASSERT_EQ(result[2][1].candidates, 0b00001001);
    ASSERT_EQ(result[0][2].candidates, 0b00001001);
    ASSERT_EQ(result[1][2].candidates, 0b00001001);
    ASSERT_EQ(result[2][2].candidates, 0b00000000);
}

TEST(XYWingMethodTests, TestFindXYWing)
{
    XYWingMethod xyWingMethod = XYWingMethod();
    std::shared_ptr<sudokuBoard_t> board = std::make_shared<sudokuBoard_t>();
    board[0][0].candidates = 0b00001001;
    board[8][0].candidates = 0b00010001;
    board[0][8].candidates = 0b00011000;
    board[8][8].candidates = 0b00011001;

    auto results = xyWingMethod.GetResults(board);
    ASSERT_EQ(results.size(), 1);
    auto result = results[0];

    ASSERT_EQ(result[8][8].candidates, 0b00010000);
}

TEST(PointingMethodTests, TestFindPointing)
{
    PointingMethod pointingMethod = PointingMethod();
    std::shared_ptr<sudokuBoard_t> board = std::make_shared<sudokuBoard_t>();

    // Set up first cell to have one value tied to a row and one value tied
    // to a column, and check that those values are cleared from other boxes
    // In those columns and rows.
    board[0][0].candidates = 0b11101000;
    board[0][1].candidates = 0b11101010;
    board[0][2].candidates = 0b11101000;
    board[1][0].candidates = 0b11100000;
    board[1][1].candidates = 0b11100010;
    board[1][2].candidates = 0b11100000;
    board[2][0].candidates = 0b11100000;
    board[2][1].candidates = 0b11100010;
    board[2][2].candidates = 0b11100000;

    // Fill the opposite boxes with ones
    board[0][6].candidates = 0b11111111;
    board[0][7].candidates = 0b11111111;
    board[0][8].candidates = 0b11111111;
    board[1][6].candidates = 0b11111111;
    board[1][7].candidates = 0b11111111;
    board[1][8].candidates = 0b11111111;
    board[2][6].candidates = 0b11111111;
    board[2][7].candidates = 0b11111111;
    board[2][8].candidates = 0b11111111;

    board[6][0].candidates = 0b11111111;
    board[6][1].candidates = 0b11111111;
    board[6][2].candidates = 0b11111111;
    board[7][0].candidates = 0b11111111;
    board[7][1].candidates = 0b00000010;
    board[7][2].candidates = 0b11111111;
    board[8][0].candidates = 0b11111111;
    board[8][1].candidates = 0b11111111;
    board[8][2].candidates = 0b00000010;

    auto results = pointingMethod.GetResults(board);
    ASSERT_EQ(results.size(), 2);
    auto result = results[0];
    auto result2 = results[1];

    ASSERT_EQ(result[7][1].candidates, 0b00000000);
    ASSERT_EQ(result[8][1].candidates, 0b00000010);
    ASSERT_EQ(result2[0][8].candidates, 0b00001000);
}