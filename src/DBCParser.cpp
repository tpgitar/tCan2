#include "../include/Model/DBCParser.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

DBCParser::DBCParser()
    : m_currentMessageId(0)
{
}

bool DBCParser::ParseFile(const std::string& filePath)
{
    std::ifstream file(filePath);
    if (!file.is_open())
    {
        m_lastError = "Failed to open file: " + filePath;
        return false;
    }

    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
    file.close();

    return ParseContent(content);
}

bool DBCParser::ParseContent(const std::string& content)
{
    Clear();

    std::istringstream stream(content);
    std::string line;

    while (std::getline(stream, line))
    {
        // Trim the line
        line = Trim(line);

        // Skip empty lines and comments
        if (line.empty() || line[0] == ';')
            continue;

        // Parse different sections
        if (line.find("VERSION") == 0)
        {
            if (!ParseVersion(line))
                return false;
        }
        else if (line.find("NS_") == 0)
        {
            if (!ParseNS(line))
                return false;
        }
        else if (line.find("BS_") == 0)
        {
            if (!ParseBS(line))
                return false;
        }
        else if (line.find("BO_") == 0)
        {
            if (!ParseMessage(line))
                return false;
        }
        else if (line.find("SG_") == 0)
        {
            if (!ParseSignal(line, m_currentMessageId))
                return false;
        }
        else if (line.find("CM_") == 0)
        {
            if (!ParseComment(line))
                return false;
        }
        else if (line.find("VAL_") == 0)
        {
            if (!ParseValueDefinition(line))
                return false;
        }
    }

    return true;
}

const std::vector<Message>& DBCParser::GetMessages() const
{
    return m_messages;
}

const Message* DBCParser::GetMessageById(uint32_t messageId) const
{
    auto it = m_messageIdMap.find(messageId);
    if (it != m_messageIdMap.end())
    {
        return &m_messages[it->second];
    }
    return nullptr;
}

const Message* DBCParser::GetMessageByName(const std::string& messageName) const
{
    auto it = m_messageNameMap.find(messageName);
    if (it != m_messageNameMap.end())
    {
        return &m_messages[it->second];
    }
    return nullptr;
}

std::string DBCParser::GetLastError() const
{
    return m_lastError;
}

void DBCParser::Clear()
{
    m_messages.clear();
    m_messageIdMap.clear();
    m_messageNameMap.clear();
    m_lastError.clear();
    m_version.clear();
    m_currentMessageId = 0;
}

bool DBCParser::ParseVersion(const std::string& line)
{
    // Format: VERSION ""
    size_t startQuote = line.find('"');
    size_t endQuote = line.rfind('"');

    if (startQuote != std::string::npos && endQuote != std::string::npos && startQuote != endQuote)
    {
        m_version = line.substr(startQuote + 1, endQuote - startQuote - 1);
        return true;
    }

    m_lastError = "Invalid VERSION line format";
    return false;
}

bool DBCParser::ParseNS(const std::string& line)
{
    // NS_ : list of network signal types
    // Just skip for now
    return true;
}

bool DBCParser::ParseBS(const std::string& line)
{
    // BS_ : baudrate
    // Just skip for now
    return true;
}

bool DBCParser::ParseMessage(const std::string& line)
{
    // Format: BO_ 100 MessageName: 8 SenderId
    std::vector<std::string> parts = Split(line, ' ');

    if (parts.size() < 5 || parts[0] != "BO_")
    {
        m_lastError = "Invalid message line format";
        return false;
    }

    Message msg;

    // Parse message ID
    if (!StrToUint(parts[1], msg.id))
    {
        m_lastError = "Invalid message ID: " + parts[1];
        return false;
    }

    // Parse message name (remove trailing colon)
    msg.name = parts[2];
    if (!msg.name.empty() && msg.name.back() == ':')
    {
        msg.name.pop_back();
    }

    // Parse DLC
    if (!StrToUshort(parts[3], msg.dlc))
    {
        m_lastError = "Invalid DLC: " + parts[3];
        return false;
    }

    // Parse sender
    msg.sender = (parts.size() > 4) ? parts[4] : "Vector__XXX";

    // Store message and create mappings
    size_t index = m_messages.size();
    m_messages.push_back(msg);
    m_messageIdMap[msg.id] = index;
    m_messageNameMap[msg.name] = index;

    m_currentMessageId = msg.id;

    return true;
}

bool DBCParser::ParseSignal(const std::string& line, uint32_t currentMessageId)
{
    // Format: SG_ SignalName : StartBit|Length@ByteOrder+/-
    // (Scale,Offset) [Min|Max] "Unit" ReceiverList
    
    if (m_messages.empty())
    {
        m_lastError = "Signal found without preceding message definition";
        return false;
    }

    Signal sig;

    // Find and parse signal name
    size_t nameStart = line.find("SG_") + 3;
    size_t nameEnd = line.find(':', nameStart);

    if (nameEnd == std::string::npos)
    {
        m_lastError = "Invalid signal line format - missing colon";
        return false;
    }

    sig.name = Trim(line.substr(nameStart, nameEnd - nameStart));

    // Parse bit position and length: StartBit|Length@ByteOrder+/-
    size_t bitEnd = line.find('@', nameEnd);
    if (bitEnd == std::string::npos)
    {
        m_lastError = "Invalid signal format - missing @";
        return false;
    }

    std::string bitInfo = Trim(line.substr(nameEnd + 1, bitEnd - nameEnd - 1));
    size_t pipPos = bitInfo.find('|');

    if (pipPos == std::string::npos)
    {
        m_lastError = "Invalid bit format - missing |";
        return false;
    }

    if (!StrToUshort(bitInfo.substr(0, pipPos), sig.startBit))
    {
        m_lastError = "Invalid start bit";
        return false;
    }

    if (!StrToUshort(bitInfo.substr(pipPos + 1), sig.length))
    {
        m_lastError = "Invalid signal length";
        return false;
    }

    // Parse byte order and value type
    size_t commaPos = line.find(',', bitEnd);
    if (commaPos == std::string::npos)
    {
        m_lastError = "Invalid signal format - missing comma";
        return false;
    }

    std::string byteAndType = Trim(line.substr(bitEnd + 1, commaPos - bitEnd - 1));
    if (byteAndType.size() >= 2)
    {
        sig.byteOrder = byteAndType.substr(0, 1);
        sig.valueType = byteAndType.substr(1, 1);
    }

    // Set default values
    sig.scale = 1.0;
    sig.offset = 0.0;
    sig.minValue = 0.0;
    sig.maxValue = 0.0;
    sig.unit = "";

    // Add signal to the last message
    if (!m_messages.empty())
    {
        m_messages.back().signals.push_back(sig);
    }

    return true;
}

bool DBCParser::ParseComment(const std::string& line)
{
    // CM_ comments
    // Just skip for now
    return true;
}

bool DBCParser::ParseValueDefinition(const std::string& line)
{
    // VAL_ value definitions
    // Just skip for now
    return true;
}

std::string DBCParser::Trim(const std::string& str)
{
    size_t start = 0;
    while (start < str.size() && std::isspace(str[start]))
        ++start;

    size_t end = str.size();
    while (end > start && std::isspace(str[end - 1]))
        --end;

    return str.substr(start, end - start);
}

std::vector<std::string> DBCParser::Split(const std::string& str, char delimiter)
{
    std::vector<std::string> result;
    std::istringstream stream(str);
    std::string item;

    while (std::getline(stream, item, delimiter))
    {
        item = Trim(item);
        if (!item.empty())
        {
            result.push_back(item);
        }
    }

    return result;
}

bool DBCParser::StrToUint(const std::string& str, uint32_t& value)
{
    try
    {
        value = static_cast<uint32_t>(std::stoul(str));
        return true;
    }
    catch (...)
    {
        return false;
    }
}

bool DBCParser::StrToUshort(const std::string& str, uint16_t& value)
{
    try
    {
        value = static_cast<uint16_t>(std::stoul(str));
        return true;
    }
    catch (...)
    {
        return false;
    }
}

bool DBCParser::StrToDouble(const std::string& str, double& value)
{
    try
    {
        value = std::stod(str);
        return true;
    }
    catch (...)
    {
        return false;
    }
}
