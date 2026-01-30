#include "pch.h"
#include "frmInfo.h"

using namespace System;
using namespace System::Windows::Forms;


#ifdef NDEBUG
// https://docs.microsoft.com/en-us/cpp/build/reference/entry-entry-point-symbol
#pragma comment( linker, "/subsystem:windows /entry:main" )
#endif


[STAThreadAttribute]
int main(array<System::String ^> ^args)
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew WndSPY::frmInfo());

    return Environment::ExitCode;
}
