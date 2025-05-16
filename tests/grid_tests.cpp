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

TEST(GridTests, SameBlockTest)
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
                        ASSERT_TRUE(sameBlock(a, b));
                    }
                }
            }
            else
            {
                for (int a : allCells[i])
                {
                    for (int b : allCells[j])
                    {
                        ASSERT_FALSE(sameBlock(a, b)) << a << "==" << b;
                    }
                }
            }
        }
    }
}