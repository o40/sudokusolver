#include "types.hpp"
#include "method.hpp"
#include "gridfuncs.hpp"

Neighbors::Neighbors()
{
    // ROW neighbors
    for (int row = 0; row < SUDOKU_BOARD_ROWS; row++)
    {
        for (int col = 0; col < SUDOKU_BOARD_COLS; col++)
        {
            std::set<boardCoordinate_t> rowSet;
            for (int colb = 0; colb < SUDOKU_BOARD_COLS; colb++)
            {
                if (col != colb)
                {
                    rowSet.emplace(row, colb);
                }
            }
            std::vector<boardCoordinate_t> tempVec(rowSet.begin(), rowSet.end());
            m_neighbors[NeighborType::ROW][row][col] = std::move(tempVec);
        }
    }

    // COL neighbors
    for (int row = 0; row < SUDOKU_BOARD_ROWS; row++)
    {
        for (int col = 0; col < SUDOKU_BOARD_COLS; col++)
        {
            std::set<boardCoordinate_t> colSet;
            for (int rowb = 0; rowb < SUDOKU_BOARD_COLS; rowb++)
            {
                if (row != rowb)
                {
                     colSet.emplace(rowb, col);
                }
            }
            std::vector<boardCoordinate_t> tempVec(colSet.begin(), colSet.end());
            m_neighbors[NeighborType::COLUMN][row][col] = std::move(tempVec);
        }
    }

    // BOX neighbors
    for (int rowa = 0; rowa < SUDOKU_BOARD_ROWS; rowa++)
    {
        for (int cola = 0; cola < SUDOKU_BOARD_COLS; cola++)
        {
            std::set<boardCoordinate_t> boxSet;
            for (int rowb = 0; rowb < SUDOKU_BOARD_ROWS; rowb++)
            {
                for (int colb = 0; colb < SUDOKU_BOARD_COLS; colb++)
                {
                    const int boxIndexA = (rowa / 3) * 3 + (cola / 3);
                    const int boxIndexB = (rowb / 3) * 3 + (colb / 3);
                    const bool sameBox = boxIndexA == boxIndexB;
                    const bool sameCell = (rowa == rowb) && (cola == colb);

                    if (sameBox && !sameCell)
                    {
                        boxSet.emplace(rowb, colb);
                    }
                }
            }
            std::vector<boardCoordinate_t> tempVec(boxSet.begin(), boxSet.end());
            m_neighbors[NeighborType::BOX][rowa][cola] = std::move(tempVec);
        }
    }

    // ALL neighbors
    for (int row = 0; row < SUDOKU_BOARD_ROWS; row++)
    {
        for (int col = 0; col < SUDOKU_BOARD_COLS; col++)
        {
            std::set<boardCoordinate_t> allSet;

            allSet.insert(m_neighbors[NeighborType::ROW][row][col].begin(),
                          m_neighbors[NeighborType::ROW][row][col].end());
            allSet.insert(m_neighbors[NeighborType::COLUMN][row][col].begin(),
                          m_neighbors[NeighborType::COLUMN][row][col].end());
            allSet.insert(m_neighbors[NeighborType::BOX][row][col].begin(),
                          m_neighbors[NeighborType::BOX][row][col].end());
            m_neighbors[NeighborType::ALL][row][col].assign(allSet.begin(), allSet.end());
        }
    }
}

const std::vector<boardCoordinate_t>& Neighbors::GetNeighbors(const boardCoordinate_t cell, const NeighborType neighborType)
{
    return m_neighbors[neighborType][cell.first][cell.second];
}