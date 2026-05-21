#ifndef HELLO_MODEL_H
#define HELLO_MODEL_H

#include <string>

/**
 * @class HelloModel
 * @brief Model representing the hello world data
 * 
 * This is a simple model in the MVVM architecture that holds
 * the data for the hello world application.
 */
class HelloModel
{
public:
    HelloModel();
    virtual ~HelloModel() = default;

    /// Get the hello message
    std::string GetMessage() const { return m_message; }

    /// Set the hello message
    void SetMessage(const std::string& message) { m_message = message; }

private:
    std::string m_message;
};

#endif // HELLO_MODEL_H
