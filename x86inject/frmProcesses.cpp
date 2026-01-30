#include "pch.h"
#include "frmProcesses.h"


namespace x86inject {
	using namespace System::Diagnostics;

	inline System::Void frmProcesses::WndProc(System::Windows::Forms::Message% m)
	{
		return System::Windows::Forms::Form::WndProc(m);
	}

	System::Void frmProcesses::RefreshProcesses()
	{
		// Process Details
		this->listView1->BeginUpdate();
		this->listView1->Items->Clear();
		for each(Process ^ proc in Process::GetProcesses())
		{
			auto target = gcnew WndSPY::ProcessInfo(proc);

			auto is32Bit = utils::is32Bit(target->GetProgramMachineType(true));

			auto lvi = gcnew ListViewItem();

			lvi->Tag = target->GetProcessId();

			lvi->ImageIndex = target->GetProcessIconIndex();

			lvi->Text = target->GetProcessName() + (is32Bit ? " (32 Bit)" : "");

			lvi->SubItems->Add(target->GetProcessId().ToString("D"));

			lvi->SubItems->Add(target->GetProcessMainWindowText());

			lvi->SubItems->Add(target->GetProcessCommandLine());

			this->listView1->Items->Add(lvi);
		}
		this->listView1->EndUpdate();

		/* this->listView2->Items->Clear(); */

		return System::Void();
	}
	System::Void frmProcesses::RefreshModules(System::Int32 processId)
	{
		auto target = gcnew WndSPY::ProcessInfo(processId);

		auto is32Bit = utils::is32Bit(target->GetProgramMachineType(true));

		// Module Details
		this->listView2->BeginUpdate();
		this->listView2->Items->Clear();
		for each(ProcessModule ^ mod in target->GetProcessModules())
		{
			auto lvi = gcnew ListViewItem();

			lvi->ImageIndex = utils::ExtractFileIconIndex(mod->FileName);

			lvi->Text = mod->ModuleName;

			lvi->SubItems->Add(mod->BaseAddress.ToString(is32Bit ? "X8" : "X16"));

			lvi->SubItems->Add(mod->ModuleMemorySize.ToString(is32Bit ? "X8" : "X16"));

			lvi->SubItems->Add(mod->FileName);

			this->listView2->Items->Add(lvi);
		}
		this->listView2->EndUpdate();

		return System::Void();
	}
	inline System::Void frmProcesses::frmProcesses_Load(System::Object^ sender, System::EventArgs^ e) 
	{
		utils::SetGlobalImageList(this->listView1);

		utils::SetGlobalImageList(this->listView2);

		this->splitContainer1->SplitterDistance = 280;
		this->listView1->View = System::Windows::Forms::View::Details;
		this->listView2->View = System::Windows::Forms::View::Details;
		this->listView1->GridLines = true; this->listView2->GridLines = true;
		this->listView1->FullRowSelect = true; this->listView2->FullRowSelect = true;
		this->listView1->MultiSelect = false; this->listView2->MultiSelect = false;

		this->listView1->ContextMenuStrip = gcnew System::Windows::Forms::ContextMenuStrip();
		this->listView1->ContextMenuStrip->Items->Add("Refresh", nullptr, gcnew System::EventHandler(this, &frmProcesses::ContextMenuStrip_Click));
		this->listView1->ContextMenuStrip->Items->Add("-");
		this->listView1->ContextMenuStrip->Items->Add("Modules", nullptr, gcnew System::EventHandler(this, &frmProcesses::ContextMenuStrip_Click));

		this->listView1->Columns->Add("Process Name", 100);
		this->listView1->Columns->Add("Process Id", 80);
		this->listView1->Columns->Add("Process Window", 200);
		this->listView1->Columns->Add("Process Command", 220);

		this->listView2->Columns->Add("Module Name", 100);
		this->listView2->Columns->Add("Memory Address", 120);
		this->listView2->Columns->Add("Memory Size", 120);
		this->listView2->Columns->Add("Module Path", 250);

		this->RefreshProcesses();

		return System::Void();
	}
	inline System::Void frmProcesses::picTrap_MouseMove(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) 
	{
		if (e->Button == System::Windows::Forms::MouseButtons::Left)
		{
			this->rgn->UpdateRgn(WndSPY::frmRgn::GetWindowUnderCursor());
		}

		return System::Void();
	}
	inline System::Void frmProcesses::picTrap_MouseDown(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) 
	{
		if (e->Button == System::Windows::Forms::MouseButtons::Left)
		{
			this->rgn->FormRect()->Show();

			this->Cursor = System::Windows::Forms::Cursors::Cross;

			auto bufferImg = picTrap->Image;
			picTrap->Image = picTrap->InitialImage;
			picTrap->InitialImage = bufferImg;
		}

		return System::Void();
	}
	inline System::Void frmProcesses::picTrap_MouseUp(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) 
	{
		if (e->Button == System::Windows::Forms::MouseButtons::Left)
		{
			this->rgn->FormRect()->Hide();

			this->Cursor = System::Windows::Forms::Cursors::Default;

			auto bufferImg = picTrap->Image;
			picTrap->Image = picTrap->InitialImage;
			picTrap->InitialImage = bufferImg;


			// Select the target process
			for each (ListViewItem ^ lvi in this->listView1->Items)
			{
				if (this->rgn->Process()->Id == cli::safe_cast<System::Int32>(lvi->Tag))
				{
					lvi->Selected = true; lvi->Focused = true;
					lvi->EnsureVisible(); this->listView1->Select();

					this->RefreshModules(this->rgn->Process()->Id);
					break;
				}
			}
		}

		return System::Void();
	}
	System::Void frmProcesses::ContextMenuStrip_Click(System::Object^ sender, System::EventArgs^ e) 
	{
		auto item = cli::safe_cast<System::Windows::Forms::ToolStripItem ^>(sender);
		if ("Modules" == item->Text) {
			if (1 != this->listView1->SelectedItems->Count)
				return System::Void();

			auto lvi = this->listView1->SelectedItems[0];

			this->RefreshModules(Convert::ToInt32(lvi->Tag));
		}
		else if ("Refresh" == item->Text) {
			this->RefreshProcesses();
		}

		return System::Void();
	}
	inline System::Void frmProcesses::listView1_DoubleClick(System::Object^ sender, System::EventArgs^ e) 
	{
		if (1 != this->listView1->SelectedItems->Count)
			return System::Void();

		auto lvi = this->listView1->SelectedItems[0];

		return this->Close();
	}
}
