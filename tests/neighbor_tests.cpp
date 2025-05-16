#include <gtest/gtest.h>
#include "method.hpp"

TEST(NeighborTests, CreateNeighborClass)
{
    Neighbors neighbors = Neighbors();
    boardCoordinate_t boardCoordinate(0, 0);

    ASSERT_EQ(neighbors.GetNeighbors(boardCoordinate, Neighbors::NeighborType::ROW).size(), 8);
    ASSERT_EQ(neighbors.GetNeighbors(boardCoordinate, Neighbors::NeighborType::COLUMN).size(), 8);
    ASSERT_EQ(neighbors.GetNeighbors(boardCoordinate, Neighbors::NeighborType::BOX).size(), 8);
    ASSERT_EQ(neighbors.GetNeighbors(boardCoordinate, Neighbors::NeighborType::ALL).size(), 20);
}