#include "pch.h"
#include "frmMain.h"
#include "frmProcesses.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main(array<System::String ^> ^args)
{
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);
	Application::Run(gcnew x86inject::frmMain());

	return Environment::ExitCode;
}