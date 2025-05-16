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
    std::cout << "EVENT! " << itemIndex << std::endl;
    // TODO: Use real types you dummy!
    UpdateGrid(m_board, std::get<1>(m_methods[itemIndex]).get());
}

void SudokuFrame::OnRightButton(wxListEvent &event)
{
    auto itemIndex = event.GetIndex();
    ApplyMethod(itemIndex);
}

void SudokuFrame::ApplyMethod(size_t methodIndex)
{
    std::cout << "Applying:" << std::get<0>(m_methods[methodIndex]) << std::endl;
    // TODO: Use proper types
    auto removableCandidates = std::get<1>(m_methods[methodIndex]).get();
    for (size_t i = 0; i < 81; ++i) {
        m_board[i] &= ~removableCandidates[i];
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
    CreateSudokuGrid();
    CreateMethodList();
    SetLayout();

    std::string boardInput = "801000000"
                                "250070090"
                                "040008026"
                                "007805013"
                                "005043007"
                                "003790004"
                                "090407062"
                                "100586079"
                                "064012000";

    // TODO: Add test boards that requires more than naked singles
    printf("Board length: %zu, (%s)\n", boardInput.length(), boardInput.c_str());

    // TODO: Error check that the input is 81 characters
    uint16_t board[81];

    int i = 0;
    for (const char &c : boardInput)
    {
        if (c == '0')
        {
            m_board[i] = 0x1ff;
        }
        else
        {
            m_board[i] = 1 << (std::stoi(std::string(1, c)) - 1);
        }
        i++;
    }

    UpdateGrid(m_board, NULL);
    UpdateMethods();
}


SudokuFrame::~SudokuFrame()
{
    // TODO: Clean up resources!!!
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

void SudokuFrame::UpdateGrid(const uint16_t *board, const uint16_t *updates)
{
    for (int r = 0; r < m_gridsize; ++r)
    {
        for (int c = 0; c < m_gridsize; ++c)
        {
            m_grid->SetCellAlignment(r, c, wxALIGN_CENTRE, wxALIGN_CENTRE);
            if (updates) {
                m_grid->SetCellValue(r, c, wxString::Format("%s,%s", set_bit_indexes(board[r * 9 + c]), set_bit_indexes(updates[r * 9 + c])));
            }
            else{
                m_grid->SetCellValue(r, c, wxString::Format("%s", set_bit_indexes(board[r * 9 + c])));
            }
            m_grid->SetCellBackgroundColour(r, c, *wxWHITE);
            m_grid->SetCellTextColour(r, c, *wxBLACK);
            m_grid->SetCellFont(r, c, wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        }
    }
}

void SudokuFrame::CreateMethodList()
{
    m_methodList = new wxListCtrl(this, wxID_ANY, wxDefaultPosition, wxSize(400, 400), wxLC_LIST | wxLC_SINGLE_SEL);
    m_methodList->Bind(wxEVT_LIST_ITEM_SELECTED, &SudokuFrame::OnLeftButton, this);
    m_methodList->Bind(wxEVT_LIST_ITEM_DESELECTED, &SudokuFrame::OnDeselect, this);
    m_methodList->Bind(wxEVT_LIST_ITEM_RIGHT_CLICK, &SudokuFrame::OnRightButton, this);
    m_methodList->ClearAll();
}

void SudokuFrame::UpdateMethods()
{
    m_methods.clear();
    m_methodList->ClearAll();

    std::shared_ptr<uint16_t[81]> candidates = std::make_shared<uint16_t[81]>();
    bool hasRemovableCandidates = getRemovableCellValuesFromSingles(m_board, candidates);
    std::cout << hasRemovableCandidates << std::endl;

    if (hasRemovableCandidates)
    {
        m_methods.push_back(std::make_tuple("RemoveCandidatesFromSingles", candidates));
    }

    size_t i = 0;
    for (const auto &method : m_methods)
    {
        m_methodList->InsertItem(i, std::get<0>(method));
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
        frame->Show();
        return true;
    }
};

wxIMPLEMENT_APP(SudokuGuiApplication);
