#ifndef DBC_MODEL_H
#define DBC_MODEL_H

#include <memory>
#include <vector>
#include "DBCParser.h"

/**
 * @class DBCModel
 * @brief Model to manage parsed DBC file data
 * 
 * This class holds the parsed CAN database information
 * and provides convenient access to messages and signals.
 */
class DBCModel
{
public:
    /// Constructor
    DBCModel();

    /// Destructor
    virtual ~DBCModel() = default;

    /**
     * @brief Load and parse a DBC file
     * @param filePath Path to the DBC file
     * @return true if loading succeeded, false otherwise
     */
    bool LoadDBCFile(const std::string& filePath);

    /**
     * @brief Get the file path of the loaded DBC file
     * @return File path string
     */
    std::string GetFilePath() const;

    /**
     * @brief Get the DBC file name (without path)
     * @return File name string
     */
    std::string GetFileName() const;

    /**
     * @brief Get the DBC version
     * @return Version string
     */
    std::string GetVersion() const;

    /**
     * @brief Get all messages
     * @return Vector of Message structures
     */
    const std::vector<Message>& GetMessages() const;

    /**
     * @brief Get message count
     * @return Number of messages
     */
    size_t GetMessageCount() const;

    /**
     * @brief Get signal count across all messages
     * @return Total number of signals
     */
    size_t GetSignalCount() const;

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
     * @brief Get the last error message from parsing
     * @return Error description string
     */
    std::string GetLastError() const;

    /**
     * @brief Check if a DBC file is loaded
     * @return true if file is loaded, false otherwise
     */
    bool IsLoaded() const;

    /**
     * @brief Clear all loaded data
     */
    void Clear();

private:
    std::unique_ptr<DBCParser> m_parser;
    std::string m_filePath;
    std::string m_fileName;
};

#endif // DBC_MODEL_H
