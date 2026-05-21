#include "../include/View/MainFrame.h"

wxBEGIN_EVENT_TABLE(MainFrame, wxFrame)
    EVT_MENU(ID_OpenDBC, MainFrame::OnOpenDBC)
    EVT_BUTTON(wxID_ANY, MainFrame::OnUpdateButtonClick)
    EVT_CLOSE(MainFrame::OnClose)
wxEND_EVENT_TABLE()

MainFrame::MainFrame(const wxString& title)
    : wxFrame(nullptr, wxID_ANY, title, wxDefaultPosition, wxSize(400, 300)),
      m_viewModel(std::make_unique<MainViewModel>())
{
    InitializeUI();
}

void MainFrame::InitializeUI()
{
    // Create menu bar
    wxMenu* fileMenu = new wxMenu;
    fileMenu->Append(ID_OpenDBC, "Open DBC...\tCtrl+O", "Open a DBC file");

    wxMenuBar* menuBar = new wxMenuBar;
    menuBar->Append(fileMenu, "&File");
    SetMenuBar(menuBar);

    // Create splitter window
    m_splitter = new wxSplitterWindow(this, wxID_ANY);
    m_splitter->SetMinimumPaneSize(50);

    // Create left panel (20% - navigation/info)
    m_leftPanel = new wxPanel(m_splitter, wxID_ANY);
    m_leftPanel->SetBackgroundColour(*wxLIGHT_GREY);
    wxBoxSizer* leftSizer = new wxBoxSizer(wxVERTICAL);

    wxStaticText* navTitle = new wxStaticText(m_leftPanel, wxID_ANY, "DBC Structure");
    wxFont navFont = navTitle->GetFont();
    navFont.SetWeight(wxFONTWEIGHT_BOLD);
    navTitle->SetFont(navFont);
    leftSizer->Add(navTitle, 0, wxALL, 10);

    // Create tree control for DBC structure
    m_dbcTree = new wxTreeCtrl(m_leftPanel, wxID_ANY, wxDefaultPosition, wxDefaultSize,
                               wxTR_DEFAULT_STYLE | wxTR_HIDE_ROOT);
    m_dbcTree->AddRoot("DBC");
    leftSizer->Add(m_dbcTree, 1, wxEXPAND | wxALL, 5);

    leftSizer->AddStretchSpacer(0);
    m_leftPanel->SetSizer(leftSizer);

    // Create right panel (80% - main content)
    m_rightPanel = new wxPanel(m_splitter, wxID_ANY);
    wxBoxSizer* rightSizer = new wxBoxSizer(wxVERTICAL);

    // Add title
    wxStaticText* titleText = new wxStaticText(m_rightPanel, wxID_ANY, 
        wxString::FromUTF8("tCan2 - Hello World MVVM Application"));
    wxFont titleFont = titleText->GetFont();
    titleFont.SetPointSize(14);
    titleFont.SetWeight(wxFONTWEIGHT_BOLD);
    titleText->SetFont(titleFont);
    rightSizer->Add(titleText, 0, wxALL | wxCENTER, 10);

    // Add message display
    m_messageText = new wxStaticText(m_rightPanel, wxID_ANY, 
        wxString::FromUTF8(m_viewModel->GetGreeting()));
    wxFont messageFont = m_messageText->GetFont();
    messageFont.SetPointSize(12);
    m_messageText->SetFont(messageFont);
    rightSizer->Add(m_messageText, 0, wxALL | wxCENTER, 10);

    // Add update button
    m_updateButton = new wxButton(m_rightPanel, wxID_ANY, "Update Message");
    rightSizer->Add(m_updateButton, 0, wxALL | wxCENTER, 10);

    // Add some spacing
    rightSizer->AddStretchSpacer();

    // Add info text
    wxStaticText* infoText = new wxStaticText(m_rightPanel, wxID_ANY,
        wxString::FromUTF8("MVVM Architecture Pattern Demo"));
    wxFont infoFont = infoText->GetFont();
    infoFont.MakeItalic();
    infoText->SetFont(infoFont);
    rightSizer->Add(infoText, 0, wxALL | wxCENTER, 5);

    m_rightPanel->SetSizer(rightSizer);

    // Split the window: 20% left, 80% right
    m_splitter->SplitVertically(m_leftPanel, m_rightPanel);
    m_splitter->SetSashPosition(GetClientSize().x / 5);  // 1/5 = 20%
}

void MainFrame::OnUpdateButtonClick(wxCommandEvent& WXUNUSED(event))
{
    m_viewModel->SetHelloMessage("Updated from tCan2!");
    m_messageText->SetLabel(wxString::FromUTF8(m_viewModel->GetGreeting()));
    Refresh();
}

void MainFrame::OnOpenDBC(wxCommandEvent& event)
{
    (void)event;

    wxFileDialog openFileDialog(this, "Open DBC File", "", "", "DBC files (*.dbc)|*.dbc|All files (*.*)|*.*", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
    if (openFileDialog.ShowModal() == wxID_CANCEL)
    {
        return;
    }

    wxString filePath = openFileDialog.GetPath();
    std::string filePathStr(filePath.mb_str());

    // Load and parse the DBC file
    if (m_viewModel->LoadDBCFile(filePathStr))
    {
        // Successfully parsed the DBC file
        std::string statusMsg = m_viewModel->GetDBCStatus();
        m_messageText->SetLabel(wxString::FromUTF8(statusMsg));

        // Populate the tree with DBC structure
        PopulateDBCTree();
    }
    else
    {
        // Failed to parse
        DBCModel* dbcModel = m_viewModel->GetDBCModel();
        std::string errorMsg = "Failed to parse DBC file: " + dbcModel->GetLastError();
        m_messageText->SetLabel(wxString::FromUTF8(errorMsg));

        // Clear the tree on error
        m_dbcTree->DeleteAllItems();
        m_dbcTree->AddRoot("DBC");
    }

    Refresh();
}

void MainFrame::PopulateDBCTree()
{
    // Clear existing tree
    m_dbcTree->DeleteAllItems();

    // Get the DBC model
    const DBCModel* dbcModel = m_viewModel->GetDBCModel();
    if (!dbcModel || !dbcModel->IsLoaded())
    {
        m_dbcTree->AddRoot("DBC");
        return;
    }

    // Create root node for DBC file
    wxTreeItemId rootId = m_dbcTree->AddRoot(
        wxString::FromUTF8("DBC: " + dbcModel->GetFileName())
    );

    // Get messages from the model
    const auto& messages = dbcModel->GetMessages();

    // Add each message (frame) as a child of root
    for (const auto& message : messages)
    {
        // Create message node
        std::string msgLabel = message.name + " (0x" + 
            std::to_string(message.id) + ")";
        wxTreeItemId msgId = m_dbcTree->AppendItem(rootId, 
            wxString::FromUTF8(msgLabel));

        // Add each signal as a child of the message
        for (const auto& signal : message.signals)
        {
            std::string sigLabel = signal.name + " [" + 
                std::to_string(signal.length) + " bits]";
            m_dbcTree->AppendItem(msgId, wxString::FromUTF8(sigLabel));
        }
    }

    // Expand all nodes
    m_dbcTree->ExpandAll();
}

void MainFrame::OnClose(wxCloseEvent& event)
{
    (void)event;
    Destroy();
}
