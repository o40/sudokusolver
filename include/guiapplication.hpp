#pragma once

#include <cstdint>
#include <wx/wx.h>
#include <wx/frame.h>
#include <wx/grid.h>
#include <wx/listctrl.h>
#include <vector>
#include <tuple>
#include <memory>
#include "method.hpp"
#include "types.hpp"

class SudokuGridCellRenderer : public wxGridCellRenderer
{
public:
    void Draw(wxGrid &grid, wxGridCellAttr &attr, wxDC &dc,
              const wxRect &rect, int row, int col, bool isSelected);

    virtual wxGridCellRenderer *Clone() const override
    {
        return new SudokuGridCellRenderer(*this);
    }

    virtual wxSize GetBestSize(wxGrid &grid, wxGridCellAttr &attr, wxDC &dc,
                               int row, int col) override
    {
        return wxSize(80, 80);
    }
};

class SudokuFrame : public wxFrame
{
private:
    void OnLeftButton(wxListEvent &event);
    void OnRightButton(wxListEvent &event);
    void OnDeselect(wxListEvent &event);
    void ApplyMethod(size_t methodIndex);

    void CreateSudokuGrid();
    void CreateMethodList();
    void SetLayout();
    void UpdateGrid(const std::shared_ptr<sudokuBoard_t> board,
                    const std::shared_ptr<sudokuBoard_t> updates);

    void UpdateMethods();

    std::shared_ptr<sudokuBoard_t> m_board;

    std::vector<std::shared_ptr<Method>> m_methods;

    const int m_gridsize = {9};
    wxGrid *m_grid;
    wxListCtrl *m_methodList;
    wxBoxSizer *m_boxSizer;

    std::vector<std::tuple<std::string, std::shared_ptr<sudokuBoard_t>>> m_methodResults;

public:
    SudokuFrame();
    ~SudokuFrame();
};