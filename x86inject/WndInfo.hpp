#pragma once

#include <msclr\marshal_cppstd.h>

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <winternl.h>
#include <Psapi.h>
#include <CommCtrl.h>
#include <commoncontrols.h>
#include <wil\resource.h>
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "ntdll.lib")
#pragma comment(lib, "Psapi.lib")
#pragma comment(lib, "Shell32.lib")
#pragma comment(lib, "Comctl32.lib")

namespace utils {
	static auto is32Bit(System::UInt16 machine) {
		switch (machine)
		{
		case IMAGE_FILE_MACHINE_I386:
			return true;
		case IMAGE_FILE_MACHINE_IA64:
		case IMAGE_FILE_MACHINE_AMD64:
		case IMAGE_FILE_MACHINE_ARM64:
			return false;
		case IMAGE_FILE_MACHINE_UNKNOWN:
		case IMAGE_FILE_MACHINE_TARGET_HOST:
#if _WIN64
			return false;
#else
			return true;
#endif
		default:
			throw (gcnew System::NotImplementedException("Unsupported Machine Type"));
		}
	}
	static auto SetGlobalImageList(System::Windows::Forms::ListView^ lvm, bool normal = false) {
		HIMAGELIST phiml = NULL;
		::SHGetImageList(normal ? SHIL_LARGE : SHIL_SMALL, IID_IImageList, (void**)&phiml);
		wil::unique_himagelist himl(phiml);

		ListView_SetImageList(HWND(lvm->Handle.ToPointer()), phiml, LVSIL_SMALL);
		return System::Void();
	}
	static auto ExtractFileIconIndex(System::String^ target) {
		SHFILEINFOW sfi{};
		::SHGetFileInfoW(
			msclr::interop::marshal_as<std::wstring>(target).c_str(),
			FILE_ATTRIBUTE_NORMAL, &sfi, sizeof(SHFILEINFO), SHGFI_DISPLAYNAME | SHGFI_TYPENAME | SHGFI_USEFILEATTRIBUTES | SHGFI_SYSICONINDEX);

		return sfi.iIcon;
//#pragma push_macro("ExtractAssociatedIcon")
//#undef ExtractAssociatedIcon
//		return System::IO::File::Exists(target) ? \
//			System::Drawing::Icon::ExtractAssociatedIcon(target) : nullptr;
//#pragma pop_macro("ExtractAssociatedIcon")
	}
}


namespace WndSPY {
	using namespace msclr::interop;

	typedef NTSTATUS(NTAPI* RtlCreateUserThreadFunc)(
		HANDLE                  ProcessHandle,
		PSECURITY_DESCRIPTOR    SecurityDescriptor,
		BOOLEAN                 CreateSuspended,
		ULONG                   StackZeroBits,
		PULONG                  StackReserved,
		PULONG                  StackCommit,
		PVOID                   StartAddress,
		PVOID                   StartParameter,
		PHANDLE                 ThreadHandle,
		CLIENT_ID*              ClientID);

	typedef struct _PROCESS_HANDLE_TABLE_ENTRY_INFO
	{
		HANDLE HandleValue;
		ULONG_PTR HandleCount;
		ULONG_PTR PointerCount;
		ULONG GrantedAccess;
		ULONG ObjectTypeIndex;
		ULONG HandleAttributes;
		ULONG Reserved;
	} PROCESS_HANDLE_TABLE_ENTRY_INFO, * PPROCESS_HANDLE_TABLE_ENTRY_INFO;
	typedef struct _PROCESS_HANDLE_SNAPSHOT_INFORMATION
	{
		ULONG_PTR NumberOfHandles;
		ULONG_PTR Reserved;
		_Field_size_(NumberOfHandles) PROCESS_HANDLE_TABLE_ENTRY_INFO Handles[1];
	} PROCESS_HANDLE_SNAPSHOT_INFORMATION, * PPROCESS_HANDLE_SNAPSHOT_INFORMATION;
	typedef struct {
		UNICODE_STRING          Name;
		WCHAR                   NameBuffer[1];
	} OBJECT_NAME_INFORMATION, * POBJECT_NAME_INFORMATION;

	typedef struct _PROCESS_BASIC_INFORMATION {
		NTSTATUS ExitStatus;
		PPEB PebBaseAddress;
		ULONG_PTR AffinityMask;
		KPRIORITY BasePriority;
		ULONG_PTR UniqueProcessId;
		ULONG_PTR InheritedFromUniqueProcessId;
	} PROCESS_BASIC_INFORMATION;

	ref struct frmRgn {
	public:
		auto% FormRect() { return this->frmRECT_; }
		auto% Process() { return this->procTarget_; }

		frmRgn() { this->SetRgnWindow(); }

		System::Void timer1_Tick(System::Object^ sender, System::EventArgs^ e) {
			auto rgn = ((System::Windows::Forms::Form^)(((System::Windows::Forms::Timer^)sender)->Tag));
			if (!rgn->Visible) return System::Void();

			auto r = gcnew System::Random();
			rgn->BackColor = System::Drawing::Color::FromArgb(0, r->Next(255), r->Next(255));
			return System::Void();
		}

		System::Void SetRgnWindow() {
			this->FormRect()->TopMost = true;
			this->FormRect()->ShowIcon = false;
			this->FormRect()->ShowInTaskbar = false;

			this->FormRect()->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;

			auto timer1 = gcnew System::Windows::Forms::Timer();
			timer1->Tag = this->FormRect();
			timer1->Tick += gcnew System::EventHandler(this, &frmRgn::timer1_Tick);
			timer1->Enabled = true; timer1->Interval = 300;

			auto panel1 = gcnew System::Windows::Forms::Panel();
			panel1->BackColor = System::Drawing::Color::Red;

			this->FormRect()->TransparencyKey = panel1->BackColor;
			this->FormRect()->Controls->Add(panel1);

			HWND hWnd = HWND(this->FormRect()->Handle.ToPointer());
			LONG_PTR dwStyle = ::GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
			::SetWindowLongPtrW(hWnd, GWL_EXSTYLE, dwStyle | WS_EX_TRANSPARENT | WS_EX_LAYERED);
		}

		System::Void UpdateRgn(System::IntPtr handle) {
			if (handle == System::IntPtr::Zero) return System::Void();

			DWORD dwProcessId = 0;
			::GetWindowThreadProcessId(HWND(handle.ToPointer()), &dwProcessId);

			WINDOWINFO wi{ sizeof(WINDOWINFO) };
			::GetWindowInfo(HWND(handle.ToPointer()), &wi);

			this->FormRect()->Location = System::Drawing::Point(wi.rcWindow.left, wi.rcWindow.top);
			this->FormRect()->Size = System::Drawing::Size(wi.rcWindow.right - wi.rcWindow.left, wi.rcWindow.bottom - wi.rcWindow.top);

			int r = 2;
			auto panel1 = ((System::Windows::Forms::Panel^)(this->FormRect()->Controls[0]));
			panel1->Location = System::Drawing::Point(r, r);
			panel1->Size = System::Drawing::Size(this->FormRect()->Size.Width - r * 2, this->FormRect()->Height - r * 2);

			this->Process() = System::Diagnostics::Process::GetProcessById(dwProcessId);
		}

		static System::IntPtr GetWindowUnderCursor()
		{
			POINT pt{ 0 };
			::GetCursorPos(&pt);
			return System::IntPtr(::WindowFromPoint(pt));
		}
	private:
		System::Windows::Forms::Form^ frmRECT_ = gcnew System::Windows::Forms::Form();
		System::Diagnostics::Process^ procTarget_;
	};


	ref struct WindowInfo
	{
		WindowInfo(System::IntPtr hWnd)
		{
			this->target_wnd_ = System::Windows::Forms::Form::FromHandle(hWnd);
		}

		auto GetWindowHandle() { 
			return 
				::IsWindow(HWND(this->target_wnd_->Handle.ToPointer())) 
				? this->target_wnd_->Handle : System::IntPtr::Zero; 
		}

		auto IsUnicode() {
			return ::IsWindowUnicode(HWND(this->GetWindowHandle().ToPointer()));
		}
	private:
		System::Windows::Forms::Control^ target_wnd_;
	};

	ref struct ProcessInfo
	{
		[System::Security::SecuritySafeCritical]
		ProcessInfo(System::Int32 processId)
		{
			this->target_proc_ = System::Diagnostics::Process::GetProcessById(processId);
		}

		ProcessInfo(System::Diagnostics::Process^ process) {
			this->target_proc_ = process;
		}

		auto GetProcessMainWindow() { return this->target_proc_->MainWindowHandle; }

		auto GetProcessMainWindowText() { return this->target_proc_->MainWindowTitle; }

		auto GetProcessId() { return this->target_proc_->Id; }

		auto GetProcessName() { return this->target_proc_->ProcessName; }

		auto GetProcessThreads() { return this->target_proc_->Threads; }

		auto GetProcessModules()
		{
			wil::unique_process_handle hProcess;

			hProcess.reset(::OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, this->GetProcessId()));
			if (NULL == hProcess.get())
				return gcnew System::Diagnostics::ProcessModuleCollection(
					gcnew cli::array<System::Diagnostics::ProcessModule^>{});

			return this->target_proc_->Modules;
		}

		auto GetProcessFullName()
		{
			wil::unique_process_handle hProcess;

			hProcess.reset(::OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, this->GetProcessId()));
			if (NULL == hProcess.get())
				return System::String::Empty;

			DWORD dwSize = MAX_PATH;
			WCHAR szExeName[MAX_PATH]{};
			if (::QueryFullProcessImageNameW(hProcess.get(), 0, szExeName, &dwSize) && dwSize) {
				return marshal_as<System::String^>(szExeName);
			}

			return System::String::Empty;
		}

		auto GetProcessIconIndex()
		{
			return utils::ExtractFileIconIndex(this->GetProcessFullName());
		}

		auto GetProgramMachineType(System::Boolean bFromProcess)
		{
			if (bFromProcess) {
				wil::unique_process_handle hProcess;

				hProcess.reset(::OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, this->GetProcessId()));
				if (NULL == hProcess.get())
					goto _abort;

				DWORD cbNeeded = 0;
				HMODULE hMods[1] = {};
				if (!::EnumProcessModules(hProcess.get(), hMods, sizeof(hMods), &cbNeeded) || NULL == hMods[0])
					goto _abort;

				PROCESS_MACHINE_INFORMATION pmi{};
				if (::GetProcessInformation(hProcess.get(),
					PROCESS_INFORMATION_CLASS::ProcessMachineTypeInfo,
					&pmi, sizeof(pmi))
					) {
					return pmi.ProcessMachine;
				}

				BYTE peheader[512]{};
				if (::ReadProcessMemory(hProcess.get(),
					hMods[0], &peheader, sizeof(peheader), NULL))
				{
					auto dos = (PIMAGE_DOS_HEADER)peheader;
					auto nt = (PIMAGE_NT_HEADERS)((DWORD_PTR)dos + dos->e_lfanew);
					return /*IMAGE_FILE_MACHINE_*/ nt->FileHeader.Machine;
				}
			}

			auto program = this->GetProcessFullName();
			if (!System::IO::File::Exists(program))
				goto _abort;

			auto stream = gcnew System::IO::FileStream(program, System::IO::FileMode::Open, System::IO::FileAccess::Read);
			auto reader = gcnew System::IO::BinaryReader(stream);

			stream->Seek(60, System::IO::SeekOrigin::Begin);
			System::UInt32 headerOffset = reader->ReadUInt32();
			stream->Seek(headerOffset + 4, System::IO::SeekOrigin::Begin);
			System::UInt16 machineType = reader->ReadUInt16();
			return /*IMAGE_FILE_MACHINE_*/ machineType;

		_abort:
			auto err = ::GetLastError();
			return System::UInt16(IMAGE_FILE_MACHINE_UNKNOWN);
			System::Threading::Thread::CurrentThread->Abort();
		}

		auto GetParentProcessID()
		{
			wil::unique_process_handle hProcess;

			hProcess.reset(::OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, this->GetProcessId()));
			if (NULL == hProcess.get())
				return 0u;

			PROCESS_BASIC_INFORMATION pbi{};
			auto status = ::NtQueryInformationProcess(hProcess.get(),
				ProcessBasicInformation,
				&pbi, sizeof(PROCESS_BASIC_INFORMATION), NULL);
			if (!NT_SUCCESS(status))
				return 0u;

			return System::UInt32(pbi.InheritedFromUniqueProcessId);
		}

		auto GetProcessCommandLine()
		{
			wil::unique_process_handle hProcess;

			hProcess.reset(::OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, this->GetProcessId()));
			if (NULL == hProcess.get())
				return System::String::Empty; /* OpenProcess failed */

			PROCESS_BASIC_INFORMATION pbi{};
			auto status = ::NtQueryInformationProcess(hProcess.get(),
				ProcessBasicInformation,
				&pbi, sizeof(PROCESS_BASIC_INFORMATION), NULL);
			if (!NT_SUCCESS(status))
				return System::String::Empty; /* NtQueryInformationProcess PEB failed */

			PEB peb{};
			if (!pbi.PebBaseAddress || !::ReadProcessMemory(hProcess.get(), pbi.PebBaseAddress, &peb, sizeof(peb), NULL))
				return System::String::Empty; /* ReadProcessMemory failed */

			RTL_USER_PROCESS_PARAMETERS pp{};
			if (!peb.ProcessParameters || !::ReadProcessMemory(hProcess.get(), peb.ProcessParameters, &pp, sizeof(pp), NULL))
				return System::String::Empty; /* ReadProcessMemory failed */

			auto buffer = std::make_unique<WCHAR[]>(pp.CommandLine.MaximumLength);
			if (!pp.CommandLine.Buffer || !::ReadProcessMemory(hProcess.get(), pp.CommandLine.Buffer, buffer.get(), pp.CommandLine.MaximumLength, NULL))
				return System::String::Empty; /* ReadProcessMemory failed */

			return marshal_as<System::String^>(buffer.get());
		}

		auto GetProcessHandles()
		{
			using namespace System::Collections::Generic;

			return System::Void();

			//// https://github.com/dthaler/dump-handle-processes/blob/main/dump-handle-processes.cpp#L365
			//auto handles = gcnew List<System::Tuple<System::IntPtr, System::String^, System::String^>^>();

			//wil::unique_process_handle hProcess;

			//auto procflags = \
			//	PROCESS_QUERY_INFORMATION | PROCESS_VM_READ \
			//	| PROCESS_DUP_HANDLE;
			//hProcess.reset(::OpenProcess(procflags, FALSE, this->GetProcessId()));
			//if (NULL == hProcess.get())
			//	return handles;

			//ULONG size = 1 << 10;
			//std::unique_ptr<BYTE[]> buffer;
			//do
			//{
			//	buffer = std::make_unique<BYTE[]>(size);
			//	auto status = ::NtQueryInformationProcess(hProcess.get(), PROCESSINFOCLASS(51)/*PROCESSINFOCLASS::ProcessHandleInformation*/,
			//		buffer.get(), size, &size);
			//	if (NT_SUCCESS(status))
			//		break;
			//	if (((NTSTATUS)0xC0000004L)/*STATUS_INFO_LENGTH_MISMATCH*/ == status) {
			//		size += 1 << 10;
			//		continue;
			//	}
			//} while (false);

			//auto info = reinterpret_cast<PROCESS_HANDLE_SNAPSHOT_INFORMATION*>(buffer.get());
			//for (ULONG i = 0; i < info->NumberOfHandles; i++)
			//{
			//	HANDLE hTarget = NULL;
			//	HANDLE h = info->Handles[i].HandleValue;
			//	if (!::DuplicateHandle(hProcess.get(), h, ::GetCurrentProcess(), &hTarget,
			//		0, FALSE, DUPLICATE_SAME_ACCESS)) {
			//		continue;
			//	}

			//	BYTE nameBuffer[1 << 10]{};
			//	if (!NT_SUCCESS(
			//		::NtQueryObject(hTarget, OBJECT_INFORMATION_CLASS(1)/*ObjectNameInformation*/,
			//			nameBuffer, sizeof(nameBuffer), nullptr)))
			//		continue;
			//	auto nameInfo = reinterpret_cast<OBJECT_NAME_INFORMATION*>(nameBuffer);

			//	BYTE typeBuffer[1 << 10]{};
			//	if (!NT_SUCCESS(
			//		::NtQueryObject(hTarget, OBJECT_INFORMATION_CLASS::ObjectTypeInformation,
			//			typeBuffer, sizeof(typeBuffer), nullptr)))
			//		continue;
			//	auto typeInfo = reinterpret_cast<PPUBLIC_OBJECT_TYPE_INFORMATION>(typeBuffer);

			//	handles->Add(gcnew System::Tuple<System::IntPtr, System::String^, System::String^>(
			//		System::IntPtr(hTarget), 
			//		gcnew System::String(nameInfo->Name.Buffer, 0, nameInfo->Name.Length / 2),
			//		gcnew System::String(typeInfo->TypeName.Buffer, 0, typeInfo->TypeName.Length / 2))
			//	);
			//}
			//return handles;
		}

		auto GetProcessInjectModuleForX86(System::String^ szModuleFile) 
		{
			auto errString = gcnew System::String(L"Unknown failed");

			constexpr BYTE runCodeX86[] = {
				0
			};

			DWORD dwThreadId = 0;
			PVOID targetAddr = NULL;

			wil::unique_process_handle hProcess, hThread;

			hProcess.reset(::OpenProcess(PROCESS_ALL_ACCESS, FALSE, this->GetProcessId()));
			if (NULL == hProcess.get()) {
				/* https://github.com/frida/frida-core/blob/main/src/windows/frida-helper-backend-glue.c#L109 */
				auto procflags =
					PROCESS_DUP_HANDLE |
					PROCESS_QUERY_INFORMATION |
					PROCESS_VM_OPERATION |
					PROCESS_VM_READ | PROCESS_VM_WRITE |
					PROCESS_CREATE_THREAD;
				hProcess.reset(::OpenProcess(procflags, FALSE, this->GetProcessId()));
				if (NULL == hProcess.get()) {
					errString = L"OpenProcess failed";
					goto _cleanup;
				}
			}

			targetAddr = ::VirtualAllocEx(hProcess.get(), NULL, sizeof(runCodeX86), MEM_COMMIT, PAGE_EXECUTE_READWRITE);
			if (!targetAddr) {
				errString = L"VirtualAllocEx failed";
				goto _cleanup;
			}

			if (!::WriteProcessMemory(hProcess.get(), targetAddr, runCodeX86, sizeof(runCodeX86), NULL)) {
				errString = L"WriteProcessMemory failed";
				goto _cleanup;
			}

			hThread.reset(::CreateRemoteThreadEx(hProcess.get(), NULL, 0, LPTHREAD_START_ROUTINE(targetAddr), NULL, 0, NULL, &dwThreadId));
			if (NULL == hThread.get()) {
				errString = L"CreateRemoteThreadEx failed";

				CLIENT_ID client{};
				auto rtl_create_user_thread = (RtlCreateUserThreadFunc)::GetProcAddress(::GetModuleHandleW(L"ntdll.dll"), "RtlCreateUserThread");
				if (!rtl_create_user_thread) {
					errString = L"RtlCreateUserThread failed";
					goto _cleanup;
				}
				auto nt_status = rtl_create_user_thread(hProcess.get(), NULL, FALSE, 0, NULL, NULL,
					LPTHREAD_START_ROUTINE(targetAddr), NULL, &hThread, &client);
				if (!NT_SUCCESS(nt_status)) {
					errString = L"RtlCreateUserThread failed";
					goto _cleanup;
				}
			}

			::WaitForSingleObject(hThread.get(), 3 * 1000u);

			{
				BOOL is32Bit = utils::is32Bit(this->GetProgramMachineType(true));

				UINT64 hasPtr = 0;
				if (!::ReadProcessMemory(hProcess.get(), LPVOID((DWORD_PTR)(targetAddr)+0), &hasPtr, is32Bit ? 4 : sizeof(uintptr_t), NULL)
					|| !hasPtr) {
					errString = L"ReadProcessMemory failed";
					goto _cleanup;
				}

				errString = System::String::Empty;
			}

		_cleanup:
			if (targetAddr) {
				::VirtualFreeEx(hProcess.get(), targetAddr, 0, MEM_RELEASE);
				targetAddr = NULL;
			}
			return errString;
		}
	private:
		System::Diagnostics::Process^ target_proc_;
	};
};