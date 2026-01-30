#include "pch.h"
#include "x86Inject.h"

#include <Windows.h>

namespace WndSPY {

	using namespace IO;
	using namespace System::Runtime::InteropServices;

	inline System::Void x86Inject::x86Inject_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e) {

		e->Cancel = true;

		return System::Void();
	}
	inline System::Void x86Inject::x86Inject_Load(System::Object^ sender, System::EventArgs^ e) {


		return System::Void();
	}

	inline System::Void x86Inject::btnTemplate_Click(System::Object^ sender, System::EventArgs^ e) {
		bool target32bit = true;

		if (target32bit) {
		
			//this->richTextBox1->Text = ";USE32\n;ORG 10000H\n\npush @STRING_FF3A64F2\ncall dword [@IMP_KERNEL32_LOADLIBRARYW]\nret";
		}
		else {
		
			//this->richTextBox1->Text = ";USE64\n;ORG 10000H\n\nsub rsp, 0x28\nmov rcx, @STRING_FF3A64F2\ncall qword ptr [@IMP_KERNEL32_LOADLIBRARYW]\nadd rsp, 0x28\nret";
		}

		return System::Void();
	}

}
