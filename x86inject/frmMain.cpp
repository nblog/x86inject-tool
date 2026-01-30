#include "pch.h"
#include "frmMain.h"

#include "../third_party/tiny-process-library/process_win.cpp"
#include "../third_party/tiny-process-library/process.cpp"

#include <filesystem>
namespace fs = std::filesystem;



namespace x86inject {
EXTERN_C IMAGE_DOS_HEADER __ImageBase;

	static const fs::path current_path() 
	{
#if defined(WIN32)
#define HINST_THISCOMPONENT ((HINSTANCE)&__ImageBase)
		WCHAR szFileName[MAX_PATH];
		GetModuleFileNameW(HINST_THISCOMPONENT, szFileName, MAX_PATH);
		return fs::path(szFileName).parent_path();
#undef HINST_THISCOMPONENT
#endif
		return fs::current_path();
	};

	static const bool hasAdminMember() 
	{
		auto windowsPrincipal = gcnew Security::Principal::WindowsPrincipal(
			Security::Principal::WindowsIdentity::GetCurrent());
		return windowsPrincipal->IsInRole(Security::Principal::WindowsBuiltInRole::Administrator);
	}

	static const fs::path fasm2() 
	{
		fs::path fasm2_dir = x86inject::current_path() / ".." / ".." / ".." / "third_party" / "fasm2";
		if (!fs::exists(fasm2_dir / "fasmg.exe")) throw std::runtime_error("`fasmg` not found");
		return fasm2_dir;
	};

	static bool builder(
		System::Text::StringBuilder^ out,
		System::Text::StringBuilder^ err,
		fs::path source,
		fs::path output = fs::path()
	) {
		using namespace TinyProcessLib;

		if (!fs::exists(source)) return false;

		auto args = std::vector<TinyProcessLib::Process::string_type>({ fasm2() / "fasmg", TEXT(R"(-iInclude('fasm2.inc'))"), source });

		msclr::gcroot<decltype(out)> outBuilder = out;
		msclr::gcroot<decltype(err)> errBuilder = err;

		TinyProcessLib::Process fasm_proc(args, TEXT(""), { {L"include", fasm2() / L"include"}},
			[&](const char* bytes, size_t n)
			{
				auto message_ = marshal_as<String^>(std::string{ bytes, n });

				if (message_->StartsWith("flat assembler")) return; // ignore logo

				outBuilder->Append(message_->Trim());
			},
			[&](const char* bytes, size_t n)
			{
				auto message_ = marshal_as<String^>(std::string{ bytes, n });

				errBuilder->Append(message_);
			});

		auto exit_status = fasm_proc.get_exit_status();

		return /*EXIT_SUCCESS*/0 == exit_status;
	};

	ref struct errfasm2 {
		String^ fsline;
		String^ instruction;
		String^ message;
	};
	static String^ format_message(
		System::Text::StringBuilder^ message
	) {
		auto e = gcnew errfasm2();

		auto r = gcnew System::IO::StringReader(message->ToString());
		e->fsline = r->ReadLine();
		e->fsline = e->fsline->Substring(e->fsline->LastIndexOf(System::IO::Path::DirectorySeparatorChar) + 1);
		e->instruction = r->ReadLine()->Trim();
		e->message = r->ReadToEnd();
		e->message = e->message->Substring(e->message->IndexOf("Error:") + 6)->Trim();

		return String::Format("{0} \'{2}\'  ({1})", e->fsline, e->message, e->instruction);
	}
}


namespace x86inject {
	using namespace System::Diagnostics;

	inline System::Void frmMain::WndProc(System::Windows::Forms::Message% m)
	{
		return Form::WndProc(m);
	}

	inline System::Void frmMain::frmMain_Load(System::Object^ sender, System::EventArgs^ e)
	{
		this->codeEditor1->HighlighterMode = "assembly_x86";
		this->codeEditor1->Load();
		this->codeEditor1->Text = "; TODO:\n";
		this->toolStripStatusLabel1->Text = String::Empty;
		this->splitContainer1->SplitterDistance = 480;

		return System::Void();
	}

	inline System::Void frmMain::button1_Click(System::Object^ sender, System::EventArgs^ e) 
	{
		fs::path source = fs::path(R"(C:\Users\r0th3r\Desktop\Code\x86inject-tool\third_party\fasm2-template\)") / "template.asm";
		fs::path output = source.parent_path() / source.stem();

		IO::File::WriteAllLines(
			marshal_as<String^>(source.wstring()),
			this->codeEditor1->Text->Split(gcnew array<wchar_t>{'\n'}));

		auto message = gcnew System::Text::StringBuilder();

		bool isOk = x86inject::builder(message, message, source, output);

		this->toolStripStatusLabel1->ForeColor = isOk ? \
			System::Drawing::Color::Green : System::Drawing::Color::Red;
		this->toolStripStatusLabel1->Text = isOk ? message->ToString() : x86inject::format_message(message);

		return System::Void();
	}
	inline System::Void frmMain::btnSelect_Click(System::Object^ sender, System::EventArgs^ e) 
	{
		auto proc = gcnew x86inject::frmProcesses();

		System::Windows::Forms::DialogResult::OK == proc->ShowDialog();

		return System::Void();
	}
}