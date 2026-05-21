#include "../include/ViewModel/MainViewModel.h"

MainViewModel::MainViewModel()
    : m_model(std::make_unique<HelloModel>()),
      m_dbcModel(std::make_unique<DBCModel>())
{
}

std::string MainViewModel::GetHelloMessage() const
{
    return m_model->GetMessage();
}

void MainViewModel::SetHelloMessage(const std::string& message)
{
    m_model->SetMessage(message);
}

std::string MainViewModel::GetGreeting() const
{
    return "Welcome to " + m_model->GetMessage();
}

bool MainViewModel::LoadDBCFile(const std::string& filePath)
{
    return m_dbcModel->LoadDBCFile(filePath);
}

DBCModel* MainViewModel::GetDBCModel()
{
    return m_dbcModel.get();
}

const DBCModel* MainViewModel::GetDBCModel() const
{
    return m_dbcModel.get();
}

std::string MainViewModel::GetDBCStatus() const
{
    if (!m_dbcModel->IsLoaded())
    {
        return "No DBC file loaded";
    }

    std::string status = "Loaded: " + m_dbcModel->GetFileName();
    status += " | Messages: " + std::to_string(m_dbcModel->GetMessageCount());
    status += " | Signals: " + std::to_string(m_dbcModel->GetSignalCount());

    return status;
}

