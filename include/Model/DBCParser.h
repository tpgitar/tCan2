#ifndef DBC_PARSER_H
#define DBC_PARSER_H

#include <string>
#include <vector>
#include <map>
#include <memory>

/**
 * @struct Signal
 * @brief Represents a CAN signal within a message
 */
struct Signal
{
    std::string name;
    uint16_t startBit;
    uint16_t length;
    std::string byteOrder;  // "M" (Motorola) or "I" (Intel)
    std::string valueType;  // "+" (unsigned) or "-" (signed)
    double scale;
    double offset;
    double minValue;
    double maxValue;
    std::string unit;
    std::vector<std::string> receivers;
};

/**
 * @struct Message
 * @brief Represents a CAN message
 */
struct Message
{
    std::string name;
    uint32_t id;
    uint16_t dlc;  // Data Length Code
    std::string sender;
    std::vector<Signal> signals;
};

/**
 * @class DBCParser
 * @brief Parser for DBC (CAN database) files
 * 
 * Parses DBC file format and extracts CAN message and signal definitions.
 * DBC format is commonly used in automotive industry for CAN bus specifications.
 */
class DBCParser
{
public:
    /// Constructor
    DBCParser();

    /// Destructor
    virtual ~DBCParser() = default;

    /**
     * @brief Parse a DBC file
     * @param filePath Path to the DBC file
     * @return true if parsing succeeded, false otherwise
     */
    bool ParseFile(const std::string& filePath);

    /**
     * @brief Parse DBC content from string
     * @param content DBC file content as string
     * @return true if parsing succeeded, false otherwise
     */
    bool ParseContent(const std::string& content);

    /**
     * @brief Get all parsed messages
     * @return Vector of Message structures
     */
    const std::vector<Message>& GetMessages() const;

    /**
     * @brief Get a specific message by ID
     * @param messageId CAN message ID
     * @return Pointer to Message if found, nullptr otherwise
     */
    const Message* GetMessageById(uint32_t messageId) const;

    /**
     * @brief Get a specific message by name
     * @param messageName Message name
     * @return Pointer to Message if found, nullptr otherwise
     */
    const Message* GetMessageByName(const std::string& messageName) const;

    /**
     * @brief Get the last error message
     * @return Error description string
     */
    std::string GetLastError() const;

    /**
     * @brief Clear all parsed data
     */
    void Clear();

private:
    /// Parse VERSION section
    bool ParseVersion(const std::string& line);

    /// Parse NS_ section
    bool ParseNS(const std::string& line);

    /// Parse BS_ section
    bool ParseBS(const std::string& line);

    /// Parse BO_ (message) section
    bool ParseMessage(const std::string& line);

    /// Parse SG_ (signal) section
    bool ParseSignal(const std::string& line, uint32_t currentMessageId);

    /// Parse CM_ (comment) section
    bool ParseComment(const std::string& line);

    /// Parse VAL_ (value definition) section
    bool ParseValueDefinition(const std::string& line);

    /// Trim whitespace from string
    std::string Trim(const std::string& str);

    /// Split string by delimiter
    std::vector<std::string> Split(const std::string& str, char delimiter);

    /// Convert string to unsigned integer
    bool StrToUint(const std::string& str, uint32_t& value);

    /// Convert string to unsigned short
    bool StrToUshort(const std::string& str, uint16_t& value);

    /// Convert string to double
    bool StrToDouble(const std::string& str, double& value);

    std::vector<Message> m_messages;
    std::map<uint32_t, size_t> m_messageIdMap;      // Map message ID to index
    std::map<std::string, size_t> m_messageNameMap; // Map message name to index
    std::string m_lastError;
    std::string m_version;
    uint32_t m_currentMessageId;
};

#endif // DBC_PARSER_H
