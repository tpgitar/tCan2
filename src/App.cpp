#include "../include/App.h"
#include "../include/View/MainFrame.h"

wxIMPLEMENT_APP(App);

bool App::OnInit()
{
    MainFrame* frame = new MainFrame("tCan2 - wxWidgets MVVM Application");
    frame->Show(true);
    return true;
}
