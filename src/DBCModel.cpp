#include "../include/Model/DBCModel.h"
#include <algorithm>

DBCModel::DBCModel()
    : m_parser(std::make_unique<DBCParser>())
{
}

bool DBCModel::LoadDBCFile(const std::string& filePath)
{
    if (!m_parser->ParseFile(filePath))
    {
        return false;
    }

    m_filePath = filePath;

    // Extract file name from path
    size_t lastSlash = filePath.find_last_of("\\/");
    if (lastSlash != std::string::npos)
    {
        m_fileName = filePath.substr(lastSlash + 1);
    }
    else
    {
        m_fileName = filePath;
    }

    return true;
}

std::string DBCModel::GetFilePath() const
{
    return m_filePath;
}

std::string DBCModel::GetFileName() const
{
    return m_fileName;
}

std::string DBCModel::GetVersion() const
{
    // The version is stored in the parser but not exposed; for now return empty
    return "";
}

const std::vector<Message>& DBCModel::GetMessages() const
{
    return m_parser->GetMessages();
}

size_t DBCModel::GetMessageCount() const
{
    return m_parser->GetMessages().size();
}

size_t DBCModel::GetSignalCount() const
{
    size_t count = 0;
    for (const auto& msg : m_parser->GetMessages())
    {
        count += msg.signals.size();
    }
    return count;
}

const Message* DBCModel::GetMessageById(uint32_t messageId) const
{
    return m_parser->GetMessageById(messageId);
}

const Message* DBCModel::GetMessageByName(const std::string& messageName) const
{
    return m_parser->GetMessageByName(messageName);
}

std::string DBCModel::GetLastError() const
{
    return m_parser->GetLastError();
}

bool DBCModel::IsLoaded() const
{
    return !m_filePath.empty() && m_parser->GetMessages().size() > 0;
}

void DBCModel::Clear()
{
    m_parser->Clear();
    m_filePath.clear();
    m_fileName.clear();
}
