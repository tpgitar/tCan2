#ifndef MAIN_VIEW_MODEL_H
#define MAIN_VIEW_MODEL_H

#include <memory>
#include <string>
#include "../Model/HelloModel.h"
#include "../Model/DBCModel.h"

class Message;

/**
 * @class MainViewModel
 * @brief ViewModel for the main window
 * 
 * This ViewModel is responsible for handling the business logic
 * and state management between the Model and View layers.
 * It provides data and commands to the View layer.
 */
class MainViewModel
{
public:
    MainViewModel();
    virtual ~MainViewModel() = default;

    /// Get the message from the model
    std::string GetHelloMessage() const;

    /// Set the message in the model
    void SetHelloMessage(const std::string& message);

    /// Get a greeting message
    std::string GetGreeting() const;

    /**
     * @brief Load a DBC file
     * @param filePath Path to the DBC file
     * @return true if loading succeeded, false otherwise
     */
    bool LoadDBCFile(const std::string& filePath);

    /**
     * @brief Get the loaded DBC model
     * @return Pointer to DBCModel
     */
    DBCModel* GetDBCModel();

    /**
     * @brief Get the loaded DBC model (const version)
     * @return Const pointer to DBCModel
     */
    const DBCModel* GetDBCModel() const;

    /**
     * @brief Get DBC loading status message
     * @return Status description
     */
    std::string GetDBCStatus() const;

private:
    std::unique_ptr<HelloModel> m_model;
    std::unique_ptr<DBCModel> m_dbcModel;
};

#endif // MAIN_VIEW_MODEL_H
