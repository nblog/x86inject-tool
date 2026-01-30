#include "pch.h"
#include "frmInfo.h"


namespace WndSPY {
	static bool hasAdminMember()
	{
		auto windowsPrincipal = gcnew Security::Principal::WindowsPrincipal(
			Security::Principal::WindowsIdentity::GetCurrent());
		return windowsPrincipal->IsInRole(Security::Principal::WindowsBuiltInRole::Administrator);
	}
}

namespace WndSPY {
	inline System::Void frmInfo::WndProc(System::Windows::Forms::Message% m)
	{
		return Windows::Forms::Form::WndProc(m);
	}

	inline System::Void frmInfo::frmInfo_Load(System::Object^ sender, System::EventArgs^ e) 
	{
		rgn->SetRgnWindow();


		///* ??? */
		//groupBox1->Text = String::Format(" ������Ϣ ");
		//label1->Text = String::Format("���ھ����");
		//label2->Text = String::Format("����������");
		//label3->Text = String::Format("���ڱ��⣺");
		//label4->Text = String::Format("���ڴ�С��");
		//groupBox2->Text = String::Format(" ������Ϣ ");
		//label5->Text = String::Format("����ID��");
		//label6->Text = String::Format("������ID��");
		//label7->Text = String::Format("����·����");
		//label8->Text = String::Format("���������У�");

		if (hasAdminMember())
			this->Text += String::Format(" [{0}]", "Administrator");

		return System::Void();
	}

	inline System::Void frmInfo::frmInfo_Move(System::Object^ sender, System::EventArgs^ e) {

		if (chkWndEx->Checked)
			inject->Location = System::Drawing::Point(this->Location.X + this->Size.Width, this->Location.Y);

		return System::Void();
	}

	inline System::Void frmInfo::chkWndEx_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {

		if (nullptr == lastWndInfo) {
			chkWndEx->Checked = false;
			return System::Void();
		}

		inject->Visible = chkWndEx->Checked;
		inject->Location = System::Drawing::Point(this->Location.X + this->Size.Width, this->Location.Y);

		return System::Void();
	}

	inline System::Void frmInfo::picTrap_MouseMove(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {

		if (e->Button == System::Windows::Forms::MouseButtons::Left)
		{
			IntPtr currhWnd = WindowInfo::GetWindowUnderCursor();

			if (nullptr != lastWndInfo
				&& currhWnd == lastWndInfo->win->GetWindowHandle()) return System::Void();

			lastWndInfo = gcnew WndInfo(currhWnd);

			this->textBox1->Text = lastWndInfo->win->GetWindowHandle().ToString();
			this->textBox2->Text = lastWndInfo->win->GetWindowClassName();
			this->textBox3->Text = lastWndInfo->win->GetWindowTitleName();
			this->textBox4->Text = lastWndInfo->win->GetWindowSize().ToString();
			this->textBox5->Text = lastWndInfo->proc->GetProcessID().ToString();
			this->textBox6->Text = String::Empty;
			this->textBox7->Text = String::Empty;
			this->textBox8->Text = String::Empty;

			rgn->UpdateRgn(lastWndInfo->win->GetWindowHandle());
		}

		return System::Void();
	}

	inline System::Void frmInfo::picTrap_MouseDown(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
		if (e->Button == System::Windows::Forms::MouseButtons::Left)
		{
			rgn->FormRect()->Show();

			this->Cursor = System::Windows::Forms::Cursors::Cross;

			auto bufferImg = picTrap->Image;
			picTrap->Image = picTrap->InitialImage;
			picTrap->InitialImage = bufferImg;
		}

		return System::Void();
	}

	inline System::Void frmInfo::picTrap_MouseUp(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
		
		if (e->Button == System::Windows::Forms::MouseButtons::Left)
		{
			rgn->FormRect()->Hide();

			this->Cursor = System::Windows::Forms::Cursors::Default;

			auto bufferImg = picTrap->Image;
			picTrap->Image = picTrap->InitialImage;
			picTrap->InitialImage = bufferImg;

			if (nullptr == lastWndInfo) return System::Void();
			this->textBox6->Text = lastWndInfo->proc->GetParentProcessID().ToString();
			this->textBox7->Text = lastWndInfo->proc->GetProcessImageFullPath();
			this->textBox8->Text = lastWndInfo->proc->GetProcessCommandLine();

			picIcon->Image = lastWndInfo->proc->GetProcessIcon();
		}

		return System::Void();
	}

}