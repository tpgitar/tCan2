#ifndef APP_H
#define APP_H

#include <wx/wx.h>

/**
 * @class App
 * @brief Main application class
 * 
 * This is the entry point for the wxWidgets application.
 */
class App : public wxApp
{
public:
    /// Initialize the application
    virtual bool OnInit() override;
};

wxDECLARE_APP(App);

#endif // APP_H
