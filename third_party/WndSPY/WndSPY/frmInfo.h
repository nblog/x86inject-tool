#pragma once

#include "WndInfo.hpp"
#include "x86Inject.h"


namespace WndSPY {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// frmInfo ժҪ
	/// </summary>
	public ref class frmInfo : public System::Windows::Forms::Form
	{
	public:
		frmInfo(void)
		{
			InitializeComponent();
			//
			//TODO:  �ڴ˴���ӹ��캯������
			//
		}

	protected:
		/// <summary>
		/// ������������ʹ�õ���Դ��
		/// </summary>
		~frmInfo()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::GroupBox^ groupBox1;
	protected:
	private: System::Windows::Forms::GroupBox^ groupBox2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ label4;

	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::PictureBox^ picIcon;
	private: System::Windows::Forms::PictureBox^ picTrap;
	private: System::Windows::Forms::TextBox^ textBox1;
	private: System::Windows::Forms::TextBox^ textBox4;
	private: System::Windows::Forms::TextBox^ textBox3;
	private: System::Windows::Forms::TextBox^ textBox2;

	private: System::Windows::Forms::TextBox^ textBox8;
	private: System::Windows::Forms::TextBox^ textBox7;
	private: System::Windows::Forms::TextBox^ textBox6;
	private: System::Windows::Forms::TextBox^ textBox5;
	private: System::Windows::Forms::CheckBox^ chkWndEx;





	private:
		/// <summary>
		/// ����������������
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// �����֧������ķ��� - ��Ҫ�޸�
		/// ʹ�ô���༭���޸Ĵ˷��������ݡ�
		/// </summary>
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(frmInfo::typeid));
			this->groupBox1 = (gcnew System::Windows::Forms::GroupBox());
			this->textBox4 = (gcnew System::Windows::Forms::TextBox());
			this->textBox3 = (gcnew System::Windows::Forms::TextBox());
			this->textBox2 = (gcnew System::Windows::Forms::TextBox());
			this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->groupBox2 = (gcnew System::Windows::Forms::GroupBox());
			this->chkWndEx = (gcnew System::Windows::Forms::CheckBox());
			this->textBox8 = (gcnew System::Windows::Forms::TextBox());
			this->picIcon = (gcnew System::Windows::Forms::PictureBox());
			this->textBox7 = (gcnew System::Windows::Forms::TextBox());
			this->textBox6 = (gcnew System::Windows::Forms::TextBox());
			this->textBox5 = (gcnew System::Windows::Forms::TextBox());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->picTrap = (gcnew System::Windows::Forms::PictureBox());
			this->groupBox1->SuspendLayout();
			this->groupBox2->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picIcon))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picTrap))->BeginInit();
			this->SuspendLayout();
			// 
			// groupBox1
			// 
			this->groupBox1->Controls->Add(this->textBox4);
			this->groupBox1->Controls->Add(this->textBox3);
			this->groupBox1->Controls->Add(this->textBox2);
			this->groupBox1->Controls->Add(this->textBox1);
			this->groupBox1->Controls->Add(this->label4);
			this->groupBox1->Controls->Add(this->label3);
			this->groupBox1->Controls->Add(this->label2);
			this->groupBox1->Controls->Add(this->label1);
			this->groupBox1->Location = System::Drawing::Point(12, 108);
			this->groupBox1->Name = L"groupBox1";
			this->groupBox1->Size = System::Drawing::Size(458, 258);
			this->groupBox1->TabIndex = 0;
			this->groupBox1->TabStop = false;
			this->groupBox1->Text = L" Window information ";
			// 
			// textBox4
			// 
			this->textBox4->Location = System::Drawing::Point(150, 194);
			this->textBox4->Name = L"textBox4";
			this->textBox4->ReadOnly = true;
			this->textBox4->Size = System::Drawing::Size(250, 28);
			this->textBox4->TabIndex = 7;
			// 
			// textBox3
			// 
			this->textBox3->Location = System::Drawing::Point(150, 145);
			this->textBox3->Name = L"textBox3";
			this->textBox3->ReadOnly = true;
			this->textBox3->Size = System::Drawing::Size(250, 28);
			this->textBox3->TabIndex = 6;
			// 
			// textBox2
			// 
			this->textBox2->Location = System::Drawing::Point(150, 96);
			this->textBox2->Name = L"textBox2";
			this->textBox2->ReadOnly = true;
			this->textBox2->Size = System::Drawing::Size(250, 28);
			this->textBox2->TabIndex = 5;
			// 
			// textBox1
			// 
			this->textBox1->Location = System::Drawing::Point(150, 47);
			this->textBox1->Name = L"textBox1";
			this->textBox1->ReadOnly = true;
			this->textBox1->Size = System::Drawing::Size(250, 28);
			this->textBox1->TabIndex = 4;
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(20, 200);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(125, 18);
			this->label4->TabIndex = 3;
			this->label4->Text = L"Window Size��";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(20, 150);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(134, 18);
			this->label3->TabIndex = 2;
			this->label3->Text = L"Window Title��";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(20, 100);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(134, 18);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Window Class��";
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(20, 50);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(80, 18);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Window��";
			// 
			// groupBox2
			// 
			this->groupBox2->Controls->Add(this->chkWndEx);
			this->groupBox2->Controls->Add(this->textBox8);
			this->groupBox2->Controls->Add(this->picIcon);
			this->groupBox2->Controls->Add(this->textBox7);
			this->groupBox2->Controls->Add(this->textBox6);
			this->groupBox2->Controls->Add(this->textBox5);
			this->groupBox2->Controls->Add(this->label8);
			this->groupBox2->Controls->Add(this->label7);
			this->groupBox2->Controls->Add(this->label6);
			this->groupBox2->Controls->Add(this->label5);
			this->groupBox2->Location = System::Drawing::Point(12, 385);
			this->groupBox2->Name = L"groupBox2";
			this->groupBox2->Size = System::Drawing::Size(458, 302);
			this->groupBox2->TabIndex = 1;
			this->groupBox2->TabStop = false;
			this->groupBox2->Text = L" Process Information ";
			// 
			// chkWndEx
			// 
			this->chkWndEx->AutoSize = true;
			this->chkWndEx->Enabled = false;
			this->chkWndEx->Location = System::Drawing::Point(436, 0);
			this->chkWndEx->Name = L"chkWndEx";
			this->chkWndEx->Size = System::Drawing::Size(22, 21);
			this->chkWndEx->TabIndex = 10;
			this->chkWndEx->UseVisualStyleBackColor = true;
			this->chkWndEx->CheckedChanged += gcnew System::EventHandler(this, &frmInfo::chkWndEx_CheckedChanged);
			// 
			// textBox8
			// 
			this->textBox8->Location = System::Drawing::Point(150, 250);
			this->textBox8->Name = L"textBox8";
			this->textBox8->ReadOnly = true;
			this->textBox8->Size = System::Drawing::Size(250, 28);
			this->textBox8->TabIndex = 11;
			// 
			// picIcon
			// 
			this->picIcon->Location = System::Drawing::Point(380, 20);
			this->picIcon->Name = L"picIcon";
			this->picIcon->Size = System::Drawing::Size(48, 48);
			this->picIcon->TabIndex = 5;
			this->picIcon->TabStop = false;
			// 
			// textBox7
			// 
			this->textBox7->Location = System::Drawing::Point(150, 203);
			this->textBox7->Name = L"textBox7";
			this->textBox7->ReadOnly = true;
			this->textBox7->Size = System::Drawing::Size(250, 28);
			this->textBox7->TabIndex = 10;
			// 
			// textBox6
			// 
			this->textBox6->Location = System::Drawing::Point(150, 154);
			this->textBox6->Name = L"textBox6";
			this->textBox6->ReadOnly = true;
			this->textBox6->Size = System::Drawing::Size(250, 28);
			this->textBox6->TabIndex = 9;
			// 
			// textBox5
			// 
			this->textBox5->Location = System::Drawing::Point(150, 105);
			this->textBox5->Name = L"textBox5";
			this->textBox5->ReadOnly = true;
			this->textBox5->Size = System::Drawing::Size(250, 28);
			this->textBox5->TabIndex = 8;
			// 
			// label8
			// 
			this->label8->AutoSize = true;
			this->label8->Location = System::Drawing::Point(20, 256);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(125, 18);
			this->label8->TabIndex = 3;
			this->label8->Text = L"Process CMD��";
			// 
			// label7
			// 
			this->label7->AutoSize = true;
			this->label7->Location = System::Drawing::Point(20, 206);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(134, 18);
			this->label7->TabIndex = 2;
			this->label7->Text = L"Process Path��";
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(20, 156);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(116, 18);
			this->label6->TabIndex = 1;
			this->label6->Text = L"Parent PID��";
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(20, 106);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(107, 18);
			this->label5->TabIndex = 0;
			this->label5->Text = L"ProcessID��";
			// 
			// picTrap
			// 
			this->picTrap->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"picTrap.Image")));
			this->picTrap->ImageLocation = L"";
			this->picTrap->InitialImage = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"picTrap.InitialImage")));
			this->picTrap->Location = System::Drawing::Point(30, 20);
			this->picTrap->Name = L"picTrap";
			this->picTrap->Size = System::Drawing::Size(52, 52);
			this->picTrap->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->picTrap->TabIndex = 6;
			this->picTrap->TabStop = false;
			this->picTrap->MouseDown += gcnew System::Windows::Forms::MouseEventHandler(this, &frmInfo::picTrap_MouseDown);
			this->picTrap->MouseMove += gcnew System::Windows::Forms::MouseEventHandler(this, &frmInfo::picTrap_MouseMove);
			this->picTrap->MouseUp += gcnew System::Windows::Forms::MouseEventHandler(this, &frmInfo::picTrap_MouseUp);
			// 
			// frmInfo
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 18);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(482, 703);
			this->Controls->Add(this->picTrap);
			this->Controls->Add(this->groupBox2);
			this->Controls->Add(this->groupBox1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->MaximizeBox = false;
			this->Name = L"frmInfo";
			this->Load += gcnew System::EventHandler(this, &frmInfo::frmInfo_Load);
			this->Move += gcnew System::EventHandler(this, &frmInfo::frmInfo_Move);
			this->groupBox1->ResumeLayout(false);
			this->groupBox1->PerformLayout();
			this->groupBox2->ResumeLayout(false);
			this->groupBox2->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picIcon))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picTrap))->EndInit();
			this->ResumeLayout(false);

		}
#pragma endregion
	private:
		frmRgn^ rgn = gcnew frmRgn();
		WndInfo^ lastWndInfo = nullptr;
	protected:
		x86Inject^ inject = gcnew x86Inject();
		System::Void WndProc(System::Windows::Forms::Message% m) override;
	private: System::Void frmInfo_Load(System::Object^ sender, System::EventArgs^ e);
	private: System::Void frmInfo_Move(System::Object^ sender, System::EventArgs^ e);
	private: System::Void chkWndEx_CheckedChanged(System::Object^ sender, System::EventArgs^ e);
	private: System::Void picTrap_MouseMove(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e);
	private: System::Void picTrap_MouseDown(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e);
	private: System::Void picTrap_MouseUp(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e);
};
}
