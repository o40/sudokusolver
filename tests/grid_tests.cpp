#include <gtest/gtest.h>
#include "gridfuncs.hpp"
#include <vector>

TEST(GridTests, SameRowCheck)
{
    for (int rowa = 0; rowa < 9; ++rowa)
    {
        for (int rowb = 0; rowb < 9; ++rowb)
        {
            for (int i = rowa * 9; i < rowa * 9 + 9; ++i)
            {
                for (int j = rowb * 9; j < rowb * 9 + 9; j++)
                {
                    if (rowa == rowb)
                    {
                        EXPECT_TRUE(sameRow(i, j));
                        EXPECT_TRUE(sameRow(j, i));
                    }
                    else
                    {
                        EXPECT_FALSE(sameRow(i, j)) << i << " same row as " << j;
                        EXPECT_FALSE(sameRow(j, i)) << i << " same row as " << j;
                    }
                }
            }
        }
    }
}

// TODO: Refactor test since the board now uses row/col indexing
TEST(GridTests, sameBoxTest)
{
    // Defining expected cell indexes for each sudoku block
    std::vector<int> a = {0, 1, 2, 9, 10, 11, 18, 19, 20};
    std::vector<int> b = {3, 4, 5, 12, 13, 14, 21, 22, 23};
    std::vector<int> c = {6, 7, 8, 15, 16, 17, 24, 25, 26};
    std::vector<int> d = {27, 28, 29, 36, 37, 38, 45, 46, 47};
    std::vector<int> e = {30, 31, 32, 39, 40, 41, 48, 49, 50};
    std::vector<int> f = {33, 34, 35, 42, 43, 44, 51, 52, 53};
    std::vector<int> g = {54, 55, 56, 63, 64, 65, 72, 73, 74};
    std::vector<int> h = {57, 58, 59, 66, 67, 68, 75, 76, 77};
    std::vector<int> i = {60, 61, 62, 69, 70, 71, 78, 79, 80};

    std::vector<std::vector<int>> allCells = {a, b, c, d, e, f, g, h, i};

    for (size_t i = 0; i < allCells.size(); ++i)
    {
        for (size_t j = 0; j < allCells.size(); ++j)
        {
            if (i == j)
            {
                for (int a : allCells[i])
                {
                    for (int b : allCells[j])
                    {
                        const int arow = a / 9;
                        const int acol = a % 9;
                        const int brow = b / 9;
                        const int bcol = b % 9;
                        ASSERT_TRUE(sameBox(arow, acol, brow, bcol));
                    }
                }
            }
            else
            {
                for (int a : allCells[i])
                {
                    for (int b : allCells[j])
                    {
                        const int arow = a / 9;
                        const int acol = a % 9;
                        const int brow = b / 9;
                        const int bcol = b % 9;
                        ASSERT_FALSE(sameBox(arow, acol, brow, bcol)) << a << "==" << b;
                    }
                }
            }
        }
    }
}

TEST(GridTests, TestBoxIndexAndCellIndexToBoardIndex)
{
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(0, 0), 0);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(0, 1), 1);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(0, 2), 2);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(0, 3), 9);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(0, 4), 10);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(0, 5), 11);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(0, 6), 18);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(0, 7), 19);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(0, 8), 20);

    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(1, 0), 3);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(1, 1), 4);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(1, 2), 5);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(1, 3), 12);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(1, 4), 13);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(1, 5), 14);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(1, 6), 21);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(1, 7), 22);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(1, 8), 23);

    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(3, 0), 27);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(3, 1), 28);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(3, 2), 29);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(3, 3), 36);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(3, 4), 37);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(3, 5), 38);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(3, 6), 45);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(3, 7), 46);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(3, 8), 47);

    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(8, 0), 60);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(8, 1), 61);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(8, 2), 62);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(8, 3), 69);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(8, 4), 70);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(8, 5), 71);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(8, 6), 78);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(8, 7), 79);
    ASSERT_EQ(boxIndexAndCellIndexToBoardIndex(8, 8), 80);
}