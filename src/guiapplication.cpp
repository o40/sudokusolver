#include <bitset>

#include <wx/wx.h>
#include <wx/listctrl.h>
#include <wx/grid.h>
#include <wx/frame.h>
#include <wx/string.h>

#include <iostream>
#include <ranges>
#include "gridfuncs.hpp"
#include "guiapplication.hpp"
#include "boardutils.hpp"
#include <tuple>

void SudokuGridCellRenderer::Draw(wxGrid &grid, wxGridCellAttr &attr, wxDC &dc,
                                  const wxRect &rect, int row, int col, bool isSelected)
{
    wxString cellValue = grid.GetCellValue(row, col);

    wxColour bgColor = ((((col + ((row / 3) * 3)) / 3) % 2) == 0) ? *wxLIGHT_GREY : *wxWHITE;
    dc.SetBrush(wxBrush(bgColor));
    dc.DrawRectangle(rect);

    // Optionally, draw standard thin borders for other sides
    dc.SetPen(wxPen(*wxLIGHT_GREY, 1));
    dc.DrawLine(rect.GetLeft(), rect.GetTop(), rect.GetLeft(), rect.GetBottom());     // left
    dc.DrawLine(rect.GetLeft(), rect.GetTop(), rect.GetRight(), rect.GetTop());       // top
    dc.DrawLine(rect.GetLeft(), rect.GetBottom(), rect.GetRight(), rect.GetBottom()); // bottom

    // Draw numbers 1-9 centered in each mini cell
    dc.SetTextForeground(*wxBLACK);
    wxFont font = grid.GetDefaultCellFont();

    size_t pos = cellValue.find(',');
    if (pos == std::string::npos && cellValue.length() == 1 || pos == 1)
    {
        wxCoord tw, th;
        font.SetPointSize(24);
        dc.SetFont(font);
        dc.GetTextExtent(cellValue[0], &tw, &th);

        int cell_x = rect.x;
        int cell_y = rect.y;

        int tx = cell_x + tw / 2;
        int ty = cell_y;
        dc.DrawText(cellValue[0], tx, ty);
    }
    else
    {
        // Mini grid cell size
        int mini_w = rect.GetWidth() / 3;
        int mini_h = rect.GetHeight() / 3;
        font.SetPointSize(font.GetPointSize() - 2); // Slightly smaller font
        dc.SetFont(font);

        for (const auto &c : cellValue)
        {
            if (c == ',')
            {
                dc.SetTextForeground(*wxRED);
                continue;
            }
            int i = wxAtoi(c);

            int mini_row = (i - 1) / 3;
            int mini_col = (i - 1) % 3;
            wxString num = wxString::Format("%d", i);

            wxCoord tw, th;
            dc.GetTextExtent(num, &tw, &th);

            int cell_x = rect.x + mini_col * mini_w;
            int cell_y = rect.y + mini_row * mini_h;

            int tx = cell_x + (mini_w - tw) / 2;
            int ty = cell_y + (mini_h - th) / 2;

            dc.DrawText(num, tx, ty);
        }
    }
}

std::string set_bit_indexes(uint16_t value)
{
    std::string result;
    for (int i = 0; i < 16; ++i)
    {
        if (value & (1 << i))
        {
            result += std::to_string(i + 1);
        }
    }
    return result;
}

void SudokuFrame::OnLeftButton(wxListEvent &event)
{
    auto itemIndex = event.GetIndex();
    UpdateGrid(m_board, std::get<1>(m_methodResults[itemIndex]));
}

void SudokuFrame::OnRightButton(wxListEvent &event)
{
    auto itemIndex = event.GetIndex();
    if (itemIndex != -1)
    {
        ApplyMethod(itemIndex);
    }
}

void SudokuFrame::ApplyMethod(size_t methodIndex)
{
    std::cout << "Applying:" << std::get<0>(m_methodResults[methodIndex]) << std::endl;
    std::shared_ptr<sudokuBoard_t> removableCandidates = std::get<1>(m_methodResults[methodIndex]);
    if (removableCandidates != NULL)
    {
        removeCandidates(m_board, removableCandidates);
    }
    UpdateGrid(m_board, NULL);
    UpdateMethods();
}

void SudokuFrame::OnDeselect(wxListEvent &event)
{
    auto itemIndex = event.GetIndex();
    std::cout << "DESELECT! " << itemIndex << std::endl;

    UpdateGrid(m_board, NULL);
}

SudokuFrame::SudokuFrame() : wxFrame(NULL, wxID_ANY, "Sudoku Grid Example", wxDefaultPosition, wxSize(1000, 400))
{
    m_methods.push_back(std::make_shared<SinglesMethod>());
    m_methods.push_back(std::make_shared<PairsMethod>());
    m_methods.push_back(std::make_shared<TripletsMethod>());
    m_methods.push_back(std::make_shared<PointingMethod>());
    m_methods.push_back(std::make_shared<HiddenSingleMethod>());
    m_methods.push_back(std::make_shared<ValueOnlyInOneBoxMethod>());
    m_methods.push_back(std::make_shared<XWingMethod>());
    m_methods.push_back(std::make_shared<XYWingMethod>());
    const auto forcingChain2 = std::make_shared<ForcingChain2Method>(m_methods);
    const auto forcingChain3 = std::make_shared<ForcingChain3Method>(m_methods);
    m_methods.push_back(forcingChain2);
    m_methods.push_back(forcingChain3);
    m_methods.push_back(std::make_shared<ForcingChainMethod>());
    // m_methods.push_back(std::make_shared<NishioMethod>());

    m_board = std::make_shared<sudokuBoard_t>();

    CreateSudokuGrid();
    CreateMethodList();
    SetLayout();

    std::string sudokudata = "060050020095002600027006085750603240943000056206540007034700500002035000509064000,861457923495382671327196485758613249943278156216549837634721598182935764579864312";

    std::string puzzle = sudokudata.substr(0, 81);
    std::string solution = sudokudata.substr(82, 81);
    csvRowToBoard(puzzle, m_board);

    UpdateGrid(m_board, NULL);
    UpdateMethods();
}

SudokuFrame::~SudokuFrame()
{
    // TODO
}

void SudokuFrame::CreateSudokuGrid()
{
    m_grid = new wxGrid(this, wxID_ANY, wxDefaultPosition, wxSize(360, 360));
    m_grid->SetDefaultRenderer(new SudokuGridCellRenderer());
    m_grid->CreateGrid(m_gridsize, m_gridsize);
    m_grid->DisableDragGridSize();
    m_grid->DisableDragColSize();
    m_grid->DisableDragRowSize();
    m_grid->DisableCellEditControl();
    m_grid->EnableEditing(false);
    m_grid->SetRowLabelSize(0);
    m_grid->SetColLabelSize(0);
    m_grid->SetDefaultColSize(40, true);
    m_grid->SetDefaultRowSize(40, true);
    m_grid->SetCellBackgroundColour(0, 0, *wxYELLOW);
    m_grid->SetCellTextColour(0, 0, *wxRED);
}

void SudokuFrame::UpdateGrid(const std::shared_ptr<sudokuBoard_t> board,
                             const std::shared_ptr<sudokuBoard_t> updates)
{
    for (int r = 0; r < m_gridsize; ++r)
    {
        for (int c = 0; c < m_gridsize; ++c)
        {
            m_grid->SetCellAlignment(r, c, wxALIGN_CENTRE, wxALIGN_CENTRE);
            if (updates)
            {
                m_grid->SetCellValue(r, c, wxString::Format("%s,%s", set_bit_indexes(board[r][c].candidates), set_bit_indexes(updates[r][c].candidates)));
            }
            else
            {
                m_grid->SetCellValue(r, c, wxString::Format("%s", set_bit_indexes(board[r][c].candidates)));
            }
            m_grid->SetCellBackgroundColour(r, c, *wxWHITE);
            m_grid->SetCellTextColour(r, c, *wxBLACK);
            m_grid->SetCellFont(r, c, wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        }
    }
}

void SudokuFrame::CreateMethodList()
{
    m_methodList = new wxListCtrl(this, wxID_ANY, wxDefaultPosition, wxSize(600, 600), wxLC_LIST | wxLC_SINGLE_SEL);
    m_methodList->Bind(wxEVT_LIST_ITEM_SELECTED, &SudokuFrame::OnLeftButton, this);
    m_methodList->Bind(wxEVT_LIST_ITEM_DESELECTED, &SudokuFrame::OnDeselect, this);
    m_methodList->Bind(wxEVT_LIST_ITEM_RIGHT_CLICK, &SudokuFrame::OnRightButton, this);
    m_methodList->ClearAll();
}

void SudokuFrame::UpdateMethods()
{
    m_methodResults.clear();
    m_methodList->ClearAll();

    std::shared_ptr<sudokuBoard_t> candidates = std::make_shared<sudokuBoard_t>();

    const int maxResults = 10;
    for (const auto &method : m_methods)
    {
        if (m_methodResults.size() >= maxResults)
        {
            break;
        }
        std::cout << "Running method: " << method->GetDescription() << std::endl;
        auto result = method->GetResults(m_board);
        for (auto candidates : result)
        {
            if (m_methodResults.size() < maxResults)
            {
                m_methodResults.push_back(std::make_tuple(method->GetDescription(), candidates));
            }
        }
    }

    if (m_methodResults.size() == 0)
    {
        m_methodResults.push_back(std::make_tuple("No more methods available", candidates));
    }

    size_t i = 0;
    for (const auto &result : m_methodResults)
    {
        m_methodList->InsertItem(i, std::get<0>(result));
        ++i;
    }
}

void SudokuFrame::SetLayout()
{
    m_boxSizer = new wxBoxSizer(wxHORIZONTAL);
    m_boxSizer->Add(m_grid, 0, wxSHAPED | wxALL, 10);
    m_boxSizer->Add(m_methodList, 1, wxEXPAND | wxALL, 10);
    SetSizer(m_boxSizer);
}

class SudokuGuiApplication : public wxApp
{
public:
    virtual bool OnInit()
    {
        SudokuFrame *frame = new SudokuFrame();
        frame->SetSize(800, 600);
        frame->Show();
        return true;
    }
};

wxIMPLEMENT_APP(SudokuGuiApplication);
