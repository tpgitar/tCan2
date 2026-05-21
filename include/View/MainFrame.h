#ifndef MAIN_FRAME_H
#define MAIN_FRAME_H

#include <wx/wx.h>
#include <wx/splitter.h>
#include <wx/treectrl.h>
#include <memory>
#include "../ViewModel/MainViewModel.h"

/**
 * @class MainFrame
 * @brief Main window for the application
 * 
 * This is the View layer in the MVVM architecture.
 * It displays the UI and communicates with the ViewModel for business logic.
 */
class MainFrame : public wxFrame
{
public:
    /// Constructor
    MainFrame(const wxString& title);

    /// Destructor
    virtual ~MainFrame() = default;

private:
    enum
    {
        ID_OpenDBC = wxID_HIGHEST + 1
    };

    /// Initialize the UI components
    void InitializeUI();

    /// Populate the DBC tree with parsed data
    void PopulateDBCTree();

    /// Event handlers
    void OnOpenDBC(wxCommandEvent& event);
    void OnUpdateButtonClick(wxCommandEvent& event);
    void OnClose(wxCloseEvent& event);

    /// UI Components
    wxSplitterWindow* m_splitter;
    wxPanel* m_leftPanel;
    wxPanel* m_rightPanel;
    wxTreeCtrl* m_dbcTree;
    wxStaticText* m_messageText;
    wxButton* m_updateButton;

    /// ViewModel
    std::unique_ptr<MainViewModel> m_viewModel;

    wxDECLARE_EVENT_TABLE();
};

#endif // MAIN_FRAME_H
