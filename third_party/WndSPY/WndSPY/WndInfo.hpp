#pragma once

#include "msclr\marshal_cppstd.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <TlHelp32.h>
#include <shellapi.h>
#include <Psapi.h>
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "psapi.lib")


namespace WndSPY {

	using namespace msclr::interop;
	using namespace System;
	using namespace System::Collections::Generic;
	using namespace System::Runtime::InteropServices;

	
#define NT_SUCCESS(Status) (((NTSTATUS)(Status)) >= 0)

	typedef struct _CLIENT_ID {
		HANDLE UniqueProcess;
		HANDLE UniqueThread;
	} CLIENT_ID, * PCLIENT_ID;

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
		PCLIENT_ID              ClientID);

	ref struct WindowInfo {
		WindowInfo(IntPtr hWnd)
			: wnd_hwnd_(HWND(hWnd.ToPointer())) {

		}
		IntPtr GetWindowHandle() 
		{
			return IsWindow(wnd_hwnd_) ? IntPtr(wnd_hwnd_) : IntPtr::Zero;
		}
		Boolean IsVisible() 
		{
			return ::IsWindowVisible(wnd_hwnd_);
		}
		Boolean IsEnabled() 
		{
			return ::IsWindowEnabled(wnd_hwnd_);
		}
		Boolean IsTopmost() 
		{
			return ::GetWindowLongPtrW(wnd_hwnd_, GWL_EXSTYLE) & WS_EX_TOPMOST;
		}
		Boolean IsUnicode() 
		{
			return ::IsWindowUnicode(wnd_hwnd_);
		}
		Void EnabledAllChild() 
		{
			auto f = Marshal::GetFunctionPointerForDelegate(
				gcnew DelegateEnabledChildProc(this, &WindowInfo::EnabledChildProc));
			::EnumChildWindows(wnd_hwnd_, WNDENUMPROC(f.ToPointer()), NULL);
		}
		Drawing::Size GetWindowSize() 
		{	
			WINDOWINFO wi{ sizeof(WINDOWINFO) };
			::GetWindowInfo(wnd_hwnd_, &wi);
			return Drawing::Size(wi.rcWindow.right - wi.rcWindow.left, wi.rcWindow.bottom - wi.rcWindow.top);
		}
		String^ GetWindowClassName()
		{
			WCHAR buf[1024] = { 0 };
			::GetClassNameW(wnd_hwnd_, buf, 1024);
			return gcnew String(buf);
		}
		String^ GetWindowTitleName() 
		{
			int len = ::GetWindowTextLengthW(wnd_hwnd_);
			if (len == 0) return String::Empty;
			WCHAR buf[1024] = { 0 };
			::GetWindowTextW(wnd_hwnd_, buf, len + 1);
			return gcnew String(buf);
		}
#pragma push_macro("PostMessage")
#undef PostMessage
		Boolean PostMessage(Windows::Forms::Message% m) 
		{
			if (!IsUnicode())
				return PostMessageA(wnd_hwnd_, 
					m.Msg, 
					WPARAM(m.WParam.ToPointer()),
					LPARAM(m.LParam.ToPointer()));
			else
				return PostMessageW(wnd_hwnd_,
					m.Msg, 
					WPARAM(m.WParam.ToPointer()),
					LPARAM(m.LParam.ToPointer()));
		}
#pragma pop_macro("PostMessage")
	private:
		HWND	wnd_hwnd_;

		delegate BOOL DelegateEnabledChildProc(HWND, LPARAM);
		BOOL EnabledChildProc(
			_In_ HWND   hwnd,
			_In_ LPARAM lParam
		) 
		{
			if (::IsWindow(hwnd)
				&& IsWindowVisible(hwnd)
				&& !::IsWindowEnabled(hwnd))
			{
				::EnableWindow(hwnd, TRUE);
			}
			auto f = Marshal::GetFunctionPointerForDelegate(
				gcnew DelegateEnabledChildProc(this, &WindowInfo::EnabledChildProc));
			return ::EnumChildWindows(hwnd, WNDENUMPROC(f.ToPointer()), lParam);
		}

	public:
		static IntPtr GetWindowUnderCursor()
		{
			POINT pt{ 0 };
			::GetCursorPos(&pt);
			return IntPtr(::WindowFromPoint(pt));
		}
	};

	ref struct ProcessInfo {
		ProcessInfo(UInt32 u32ProcessId)
			: proc_id_(u32ProcessId) {

		}
		UInt32 GetProcessID() { return UInt32(proc_id_); }

		UInt32 GetParentProcessID() 
		{
			DWORD ppid = 0;
			HANDLE hSnapshot = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
			if (INVALID_HANDLE_VALUE == hSnapshot) return 0;

			PROCESSENTRY32W pe32{ sizeof(PROCESSENTRY32W) };
			if (::Process32FirstW(hSnapshot, &pe32))
			{
				do
				{
					if (pe32.th32ProcessID == GetProcessID())
					{
						ppid = pe32.th32ParentProcessID;
						break;
					}
				} while (::Process32NextW(hSnapshot, &pe32));
			}

			if (hSnapshot) {
				::CloseHandle(hSnapshot); hSnapshot = INVALID_HANDLE_VALUE;
			}

			return UInt32(ppid);
		}

		Boolean Is32Program(Boolean bFromMem)
		{
			if (!bFromMem) {
				auto program = GetProcessImageFullPath();
				if (!IO::File::Exists(program)) goto __abort;

				auto stream = gcnew IO::FileStream(program, IO::FileMode::Open, IO::FileAccess::Read);
				auto reader = gcnew IO::BinaryReader(stream);

				stream->Seek(60, IO::SeekOrigin::Begin);
				int headerOffset = reader->ReadInt32();
				stream->Seek(headerOffset + 4, IO::SeekOrigin::Begin);
				short machineType = reader->ReadInt16();
				return machineType == IMAGE_FILE_MACHINE_I386;
			}
			else {
				HANDLE hProcess = ::OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, GetProcessID());
				if (NULL == hProcess) goto __abort;

				BYTE peheader[512]{};
				DWORD cbNeeded = 0; HMODULE hMods[1] = {};
				if (!::EnumProcessModules(hProcess, hMods, sizeof(hMods), &cbNeeded) ||
					!hMods[0] ||
					!::ReadProcessMemory(hProcess, hMods[0], &peheader, 512, NULL)) {
					goto __abort;
				}
				::CloseHandle(hProcess);

				auto dos = (PIMAGE_DOS_HEADER)peheader;
				auto nt = (PIMAGE_NT_HEADERS)((DWORD_PTR)dos + dos->e_lfanew);
				return nt->FileHeader.Machine == IMAGE_FILE_MACHINE_I386;
			}
		__abort:
			Threading::Thread::CurrentThread->Abort();
			return true;
		}

		String^ GetProcessImageFullPath() 
		{
			HANDLE hProcess = ::OpenProcess(
				PROCESS_QUERY_LIMITED_INFORMATION, FALSE, GetProcessID());
			if (hProcess == NULL) {
				return L"OpenProcess failed";
			}

			DWORD dwSize = 1024;
			WCHAR buf[1024] = L"QueryFullProcessImageName failed";
			if (!::QueryFullProcessImageNameW(hProcess, 0, buf, &dwSize)) {
				goto __cleanup;
			}
		__cleanup:
			if (hProcess) {
				::CloseHandle(hProcess); hProcess = NULL;
			}
			return gcnew String(buf);
		}

		String^ GetProcessCommandLine() 
		{
			String^ errString = L"Unknown failed";

			BYTE runCode[] = {
				0xE8, 0x00, 0x00, 0x00, 0x00, 0x59, 0x48, 0x81, 0xC1, 0xF3, 0x01, 0x00, 0x00, 0xE8, 0x11, 0x00,
				0x00, 0x00, 0xC3, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
				0x00, 0x00, 0x00, 0xE8, 0x25, 0x00, 0x00, 0x00, 0x48, 0x85, 0xC0, 0x74, 0x0F, 0xE8, 0x25, 0x00,
				0x00, 0x00, 0x8B, 0x0C, 0x24, 0x8D, 0x49, 0x01, 0x89, 0x01, 0xEB, 0x10, 0xE8, 0x20, 0x00, 0x00,
				0x00, 0x48, 0x8B, 0x0C, 0x24, 0x48, 0x8D, 0x49, 0x01, 0x48, 0x89, 0x01, 0xC3, 0x31, 0xC0, 0x48,
				0x0F, 0x88, 0x00, 0x00, 0x00, 0x00, 0xC3, 0x51, 0xE8, 0xFC, 0x00, 0x00, 0x00, 0x59, 0xFF, 0xD0,
				0xC3, 0x51, 0x48, 0x83, 0xEC, 0x30, 0xE8, 0x10, 0x00, 0x00, 0x00, 0x48, 0x83, 0xC4, 0x30, 0x59,
				0x48, 0x83, 0xEC, 0x28, 0xFF, 0xD0, 0x48, 0x83, 0xC4, 0x28, 0xC3, 0x48, 0x83, 0xEC, 0x28, 0x48,
				0x83, 0xE4, 0xF0, 0x48, 0x31, 0xC9, 0x65, 0x48, 0x8B, 0x41, 0x60, 0x48, 0x8B, 0x40, 0x18, 0x48,
				0x8B, 0x70, 0x20, 0x48, 0xAD, 0x48, 0x96, 0x48, 0xAD, 0x48, 0x8B, 0x48, 0x50, 0x81, 0x39, 0x4B,
				0x00, 0x45, 0x00, 0x75, 0xF0, 0x81, 0x79, 0x04, 0x52, 0x00, 0x4E, 0x00, 0x75, 0xE7, 0x81, 0x79,
				0x08, 0x45, 0x00, 0x4C, 0x00, 0x75, 0xDE, 0x81, 0x79, 0x0C, 0x33, 0x00, 0x32, 0x00, 0x75, 0xD5,
				0x48, 0x8B, 0x58, 0x20, 0x4D, 0x31, 0xC0, 0x44, 0x8B, 0x43, 0x3C, 0x4C, 0x89, 0xC2, 0x48, 0x01,
				0xDA, 0x48, 0x31, 0xC9, 0xB1, 0x88, 0x48, 0x01, 0xD1, 0x44, 0x8B, 0x01, 0x49, 0x01, 0xD8, 0x48,
				0x31, 0xF6, 0x41, 0x8B, 0x70, 0x20, 0x48, 0x01, 0xDE, 0x48, 0x31, 0xC9, 0x49, 0xB9, 0x47, 0x65,
				0x74, 0x50, 0x72, 0x6F, 0x63, 0x41, 0x48, 0xFF, 0xC1, 0x48, 0x31, 0xC0, 0x8B, 0x04, 0x8E, 0x48,
				0x01, 0xD8, 0x4C, 0x39, 0x08, 0x75, 0xEF, 0x48, 0x31, 0xF6, 0x41, 0x8B, 0x70, 0x24, 0x48, 0x01,
				0xDE, 0x66, 0x8B, 0x0C, 0x4E, 0x48, 0x31, 0xF6, 0x41, 0x8B, 0x70, 0x1C, 0x48, 0x01, 0xDE, 0x48,
				0x31, 0xD2, 0x8B, 0x14, 0x8E, 0x48, 0x01, 0xDA, 0x48, 0x89, 0xD7, 0x48, 0x31, 0xC0, 0x48, 0xB8,
				0x6E, 0x64, 0x4C, 0x69, 0x6E, 0x65, 0x57, 0x00, 0x50, 0x48, 0xB8, 0x47, 0x65, 0x74, 0x43, 0x6F,
				0x6D, 0x6D, 0x61, 0x50, 0x48, 0x89, 0xE2, 0x48, 0x89, 0xD9, 0x48, 0x83, 0xEC, 0x28, 0xFF, 0xD7,
				0x48, 0x83, 0xC4, 0x38, 0x48, 0x83, 0xC4, 0x28, 0xC3, 0x31, 0xC9, 0x64, 0x8B, 0x41, 0x30, 0x8B,
				0x40, 0x0C, 0x8B, 0x70, 0x14, 0xAD, 0x96, 0xAD, 0x8B, 0x48, 0x28, 0x81, 0x39, 0x4B, 0x00, 0x45,
				0x00, 0x75, 0xF3, 0x81, 0x79, 0x04, 0x52, 0x00, 0x4E, 0x00, 0x75, 0xEA, 0x81, 0x79, 0x08, 0x45,
				0x00, 0x4C, 0x00, 0x75, 0xE1, 0x81, 0x79, 0x0C, 0x33, 0x00, 0x32, 0x00, 0x75, 0xD8, 0x8B, 0x58,
				0x10, 0x8B, 0x53, 0x3C, 0x01, 0xDA, 0x8B, 0x52, 0x78, 0x01, 0xDA, 0x8B, 0x72, 0x20, 0x01, 0xDE,
				0x31, 0xC9, 0x41, 0xAD, 0x01, 0xD8, 0x81, 0x38, 0x47, 0x65, 0x74, 0x50, 0x75, 0xF4, 0x81, 0x78,
				0x04, 0x72, 0x6F, 0x63, 0x41, 0x75, 0xEB, 0x81, 0x78, 0x08, 0x64, 0x64, 0x72, 0x65, 0x75, 0xE2,
				0x8B, 0x72, 0x24, 0x01, 0xDE, 0x66, 0x8B, 0x0C, 0x4E, 0x49, 0x8B, 0x72, 0x1C, 0x01, 0xDE, 0x8B,
				0x14, 0x8E, 0x01, 0xDA, 0x31, 0xC0, 0xB8, 0x6E, 0x65, 0x57, 0x23, 0x50, 0x83, 0x6C, 0x24, 0x03,
				0x23, 0x68, 0x6E, 0x64, 0x4C, 0x69, 0x68, 0x6F, 0x6D, 0x6D, 0x61, 0x68, 0x47, 0x65, 0x74, 0x43,
				0x54, 0x53, 0xFF, 0xD2, 0x83, 0xC4, 0x10, 0xC3, 0x44, 0x00, 0x55, 0x00, 0x4D, 0x00, 0x4D, 0x00,
				0x59, 0x00, 0x3F, 0x00, 0x3F, 0x00, 0x3F, 0x00, 0x00, 0x00
			};


			DWORD dwThreadId = 0;
			HANDLE hThread = NULL;
			PVOID targetAddr = NULL;

			HANDLE hProcess = ::OpenProcess(PROCESS_ALL_ACCESS, FALSE, GetProcessID());
			if (NULL == hProcess) {
				/* https://github.com/frida/frida-core/blob/main/src/windows/frida-helper-backend-glue.c#L109 */
				auto procflags =
					PROCESS_DUP_HANDLE |
					PROCESS_QUERY_INFORMATION |
					PROCESS_VM_OPERATION |
					PROCESS_VM_READ | PROCESS_VM_WRITE | 
					PROCESS_CREATE_THREAD;
				hProcess = ::OpenProcess(procflags, FALSE, GetProcessID());
				if (NULL == hProcess) {
					errString = L"OpenProcess failed";
					goto __cleanup;
				}
			}

			targetAddr = ::VirtualAllocEx(hProcess, NULL, sizeof(runCode), MEM_COMMIT, PAGE_EXECUTE_READWRITE);
			if (!targetAddr) {
				errString = L"VirtualAllocEx failed";
				goto __cleanup;
			}

			if (!::WriteProcessMemory(hProcess, targetAddr, runCode, sizeof(runCode), NULL)) {
				errString = L"WriteProcessMemory failed";
				goto __cleanup;
			}

			hThread = ::CreateRemoteThreadEx(hProcess, NULL, 0, LPTHREAD_START_ROUTINE(targetAddr), NULL, 0, NULL, &dwThreadId);
			if (!hThread) {
				errString = L"CreateRemoteThreadEx failed";

				CLIENT_ID client{ 0 };
				auto rtl_create_user_thread = (RtlCreateUserThreadFunc)::GetProcAddress(::GetModuleHandleW(L"ntdll.dll"), "RtlCreateUserThread");
				if (!rtl_create_user_thread) {
					errString = L"RtlCreateUserThread failed";
					goto __cleanup;
				}
				auto nt_status = rtl_create_user_thread(hProcess, NULL, FALSE, 0, NULL, NULL,
					LPTHREAD_START_ROUTINE(targetAddr),NULL, &hThread, &client);
				if (!NT_SUCCESS(nt_status)) {
					errString = L"RtlCreateUserThread failed";
					goto __cleanup;
				}
			}

			::WaitForSingleObject(hThread, 30 * 1000u);

			{
				WCHAR proc_cmd[1024] = { 0 };
				uintptr_t hasPtr = 0;
				if (!::ReadProcessMemory(hProcess, LPVOID((DWORD_PTR)(targetAddr) + 19), &hasPtr, sizeof(uintptr_t), NULL)
					|| !hasPtr) {
					errString = L"ReadProcessMemory failed";
					goto __cleanup;
				}

				if (!::ReadProcessMemory(hProcess, LPVOID(hasPtr), proc_cmd, sizeof(proc_cmd), NULL)) {
					errString = L"ReadProcessMemory failed";
					goto __cleanup;
				}

				errString = gcnew String(proc_cmd);
			}

		__cleanup:
			if (targetAddr) {
				::VirtualFreeEx(hProcess, targetAddr, 0, MEM_RELEASE);
				targetAddr = NULL;
			}
			if (hThread) {
				::CloseHandle(hThread);
				hThread = NULL;
			}
			if (hProcess) {
				::CloseHandle(hProcess);
				hProcess = NULL;
			}
			return errString;
		}

		List<Tuple<IntPtr, String^>^>^ GetProcessModules()
		{
			auto modules = gcnew List<Tuple<IntPtr, String^>^>();

			DWORD cbNeeded = 0;
			HMODULE hMods[1024] = {};

			HANDLE hProcess = ::OpenProcess(
				PROCESS_QUERY_INFORMATION |
				PROCESS_VM_READ,
				FALSE, GetProcessID());
			if (hProcess == NULL) {
				modules->Add(gcnew Tuple<IntPtr, String^>{ IntPtr::Zero , "ACCESS DENIED" });
				return modules;
			}

			if (::EnumProcessModulesEx(hProcess, hMods, sizeof(hMods), &cbNeeded, LIST_MODULES_ALL))
			{
				for (size_t i = 0; i < (cbNeeded / sizeof(HMODULE)); i++)
				{
					WCHAR szModName[MAX_PATH]{};
					if (GetModuleFileNameExW(hProcess, hMods[i], szModName,
						sizeof(szModName) / sizeof(WCHAR)))
					{
						modules->Add(gcnew Tuple<IntPtr, String^>{ IntPtr(hMods[i]), gcnew String(szModName) });
					}
				}
			}

			::CloseHandle(hProcess);

			return modules;
		}

		List<Tuple<UInt32, IntPtr, String^>^>^ GetProcessHandles()
		{
			/* https://github.com/dthaler/dump-handle-processes/blob/main/dump-handle-processes.cpp#L365 */
			auto handles = gcnew List<Tuple<UInt32, IntPtr, String^>^>();

			return handles;
		}

		Drawing::Bitmap^ GetProcessIcon() 
		{
			System::IO::FileInfo

			auto program = GetProcessImageFullPath();
			if (!IO::File::Exists(program)) return nullptr;

			SHFILEINFOW sfi{};
			if (!::SHGetFileInfoW(
				marshal_as<std::wstring>(program).c_str(), 
				0, &sfi, sizeof(SHFILEINFO), SHGFI_ICON | SHGFI_LARGEICON) || NULL == sfi.hIcon)
			{
				return nullptr;
			}

			auto imgIcon = Drawing::Icon::FromHandle(IntPtr(sfi.hIcon))->ToBitmap();

			::DestroyIcon(sfi.hIcon);

			return imgIcon;
		}

	private:
		DWORD	proc_id_;
	};

	ref struct WndInfo {
		WindowInfo^ win;
		ProcessInfo^ proc;
		WndInfo(IntPtr hWnd) {
			win = gcnew WindowInfo(hWnd);

			DWORD dwProcessId = 0;
			::GetWindowThreadProcessId(HWND(win->GetWindowHandle().ToPointer()), &dwProcessId);
			proc = gcnew ProcessInfo(dwProcessId);
		}
	};


	ref struct frmRgn {
		const auto FormRect() { return frmRECT_; }

		frmRgn() {
			frmRECT_ = gcnew System::Windows::Forms::Form();
		}

		System::Void timer1_Tick(System::Object^ sender, System::EventArgs^ e) {
			auto r = gcnew Random();
			((System::Windows::Forms::Form^)(((System::Windows::Forms::Timer^)sender)->Tag))->BackColor = \
				Drawing::Color::FromArgb(0, r->Next(255), r->Next(255));
			return System::Void();
		}

		System::Void SetRgnWindow() {
			FormRect()->TopMost = true;
			FormRect()->ShowIcon = false;
			FormRect()->ShowInTaskbar = false;

			FormRect()->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;

			auto timer1 = gcnew System::Windows::Forms::Timer();
			timer1->Tag = FormRect(); 
			timer1->Tick += gcnew System::EventHandler(this, &frmRgn::timer1_Tick);
			timer1->Enabled = true; timer1->Interval = 300;

			auto panel1 = gcnew System::Windows::Forms::Panel();
			panel1->BackColor = System::Drawing::Color::Red;

			FormRect()->TransparencyKey = panel1->BackColor;
			FormRect()->Controls->Add(panel1);


			HWND hWnd = HWND(frmRECT_->Handle.ToPointer());
			LONG_PTR dwStyle = ::GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
			SetWindowLongPtrW(hWnd, GWL_EXSTYLE, dwStyle | WS_EX_TRANSPARENT | WS_EX_LAYERED);
		}

		System::Void UpdateRgn(IntPtr handle) {
			if (handle == IntPtr::Zero) return System::Void();

			WINDOWINFO wi{ sizeof(WINDOWINFO) };
			::GetWindowInfo(HWND(handle.ToPointer()), &wi);

			FormRect()->Location = Drawing::Point(wi.rcWindow.left, wi.rcWindow.top);
			FormRect()->Size = Drawing::Size(wi.rcWindow.right - wi.rcWindow.left, wi.rcWindow.bottom - wi.rcWindow.top);

			int r = 2;
			auto panel1 = ((System::Windows::Forms::Panel^)(FormRect()->Controls[0]));
			panel1->Location = Drawing::Point(r, r);
			panel1->Size = Drawing::Size(FormRect()->Size.Width - r * 2, FormRect()->Height - r * 2);
		}

	private:
		System::Windows::Forms::Form^ frmRECT_;
	};

}