#pragma once

#include <cstdint>
#include <memory>
#include <set>
#include <tuple>
#include <unordered_map>
#include <vector>

#include "gridfuncs.hpp"
#include "types.hpp"

/**
 * Helper class to methods to list all neighbor coordinates to a cell
 * in row, column, box or all.
 */
class Neighbors
{
public:
    Neighbors();
    enum NeighborType { ROW, COLUMN, BOX, ALL, NEIGHBOR_TYPE_COUNT /* Used for iterating */ };
    const std::vector<boardCoordinate_t>& GetNeighbors(const boardCoordinate_t cell, const NeighborType neighborType);
private:
    std::vector<boardCoordinate_t> m_neighbors[NEIGHBOR_TYPE_COUNT][9][9];
};

/**
 * Base class for methods.
 */
class Method
{
public:
    /**
     * Return a vector of boards containing digits that can be removed
     * according to the various methods.
     */
    virtual std::vector<std::shared_ptr<sudokuBoard_t>> GetResults(const std::shared_ptr<sudokuBoard_t> board) = 0;

    /**
     * Method description to be shown in the UI.
     */
    virtual std::string GetDescription() = 0;
};

/**
 * For each single in the board, check if it can see its value
 * in its neighboring cells.
 */
class SinglesMethod : public Method
{
public:
    std::vector<std::shared_ptr<sudokuBoard_t>> GetResults(const std::shared_ptr<sudokuBoard_t> board);
    std::string GetDescription() { return "Singles"; }
private:
    bool getRemovableCandidates(const std::shared_ptr<sudokuBoard_t> board,
                                std::shared_ptr<sudokuBoard_t> removableCellValues);
    Neighbors m_neighbors;
};

/**
 * Look for pairs for cells in a row, column or box. If a pair is found
 * those candidates can be removed from that group.
 */
class PairsMethod : public Method
{
public:
    PairsMethod();
    std::vector<std::shared_ptr<sudokuBoard_t>> GetResults(const std::shared_ptr<sudokuBoard_t> board);
    std::string GetDescription() { return "Pairs"; }
private:
    bool getRemovableCandidates(const std::shared_ptr<sudokuBoard_t> board,
                                std::shared_ptr<sudokuBoard_t> removableCellValues);
};

/**
 * Look for triplets for cells in a row, column or box. If a triplet is found
 * those candidates can be removed from that group.
 */
class TripletsMethod : public Method
{
public:
    std::vector<std::shared_ptr<sudokuBoard_t>> GetResults(const std::shared_ptr<sudokuBoard_t> board);
    std::string GetDescription() { return "Triplets"; }
private:
    Neighbors m_neighbors;
};


/**
 * Check for digits that are locked in to a row or a column in a box,
 * candidates can then be exluded from the rows or colums the digits
 * points to.
 */
class PointingMethod : public Method
{
public:
    std::vector<std::shared_ptr<sudokuBoard_t>> GetResults(const std::shared_ptr<sudokuBoard_t> board);
    std::string GetDescription() { return "Pointing digits"; }
};

/**
 * Check for digits that are only in one cell for a row, column or box.
 * If found the other candidates can be removed from that cell, and the
 * digit can also be removed from the cells seen from that cell.
 */
class HiddenSingleMethod : public Method
{
public:
    std::vector<std::shared_ptr<sudokuBoard_t>> GetResults(const std::shared_ptr<sudokuBoard_t> board);
    std::string GetDescription() { return "Hidden single"; }
    Neighbors m_neighbors;
private:
    bool UniqueInGroup(uint16_t row, uint16_t col, uint16_t val, const std::shared_ptr<sudokuBoard_t> board, Neighbors::NeighborType group);
};

/**
 * X-wing method. Digits that are locked to the same two rows in two columns
 * can exclude that digit from other columns for those rows.
 */
class XWingMethod : public Method
{
public:
    std::vector<std::shared_ptr<sudokuBoard_t>> GetResults(const std::shared_ptr<sudokuBoard_t> board);
    std::string GetDescription() { return "X Wing"; }
};

/**
 * XY-wing method. If a cell that contains the digits AB sees cells with the
 * values AC and BC, the digit C can be removed from cells seen from both the
 * AC and BC cell.
 */
class XYWingMethod : public Method
{
public:
    std::vector<std::shared_ptr<sudokuBoard_t>> GetResults(const std::shared_ptr<sudokuBoard_t> board);
    std::string GetDescription() { return "XY Wing"; }
};

/**
 * For each two candidate cell, create two copies of the board where this cell
 * has one of each of the two candidates as the value. Then use the now single
 * values on that cell to exclude values from seen cells. Keep doing this until
 * there are no more singles created.
 * From the resulting boards some removed candidates will be common, and
 * therefore those values can be removed.
 */
class ForcingChainMethod : public Method
{
public:
    std::vector<std::shared_ptr<sudokuBoard_t>> GetResults(const std::shared_ptr<sudokuBoard_t> board);
    std::string GetDescription() { return "Forcing chain"; }
private:
    void FindSinglesInNeighbors(
        int row,
        int col,
        uint16_t val,
        std::shared_ptr<sudokuBoard_t> board);
    Neighbors m_neighbors;
};

/**
 * When there are only two options for a cell, use all other methods to
 * solve both those paths, and check for cells with the same solution.
 */
class ForcingChain2Method : public Method
{
public:
    ForcingChain2Method(std::vector<std::shared_ptr<Method>> methods);
    std::vector<std::shared_ptr<sudokuBoard_t>> GetResults(const std::shared_ptr<sudokuBoard_t> board);
    std::string GetDescription() { return "Forcing chain 2 (expensive)"; }
private:
    std::vector<std::shared_ptr<Method>> m_methods;
};

/**
 * When there are only two available positions for a value in a row, column or box,
 * calculate the possible boards for each and check for common deductions.
 */
class ForcingChain3Method : public Method
{
public:
    ForcingChain3Method(std::vector<std::shared_ptr<Method>> methods);
    std::vector<std::shared_ptr<sudokuBoard_t>> GetResults(const std::shared_ptr<sudokuBoard_t> board);
    std::string GetDescription() { return "Forcing chain 3 (expensive)"; }
private:
    std::vector<std::shared_ptr<Method>> m_methods;
};


/**
 * Values in columns and rows restricted to one box makes it possible to
 * remove this value from the rest of the box.
 */
class ValueOnlyInOneBoxMethod : public Method
{
public:
    std::vector<std::shared_ptr<sudokuBoard_t>> GetResults(const std::shared_ptr<sudokuBoard_t> board);
    std::string GetDescription() { return "Values restricted to box"; }
private:
    Neighbors m_neighbors;
};

/**
 * Nishio (guessing)
 */
class NishioMethod : public Method
{
public:
    std::vector<std::shared_ptr<sudokuBoard_t>> GetResults(const std::shared_ptr<sudokuBoard_t> board);
    std::string GetDescription() { return "Nishio"; }
};
