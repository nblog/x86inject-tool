#pragma once

#include "WndInfo.hpp"

namespace x86inject {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace msclr::interop;

	/// <summary>
	/// frmProcesses 摘要
	/// </summary>
	public ref class frmProcesses : public System::Windows::Forms::Form
	{
	public:
		frmProcesses(void)
		{
			InitializeComponent();
			//
			//TODO:  在此处添加构造函数代码
			//
		}

	protected:
		/// <summary>
		/// 清理所有正在使用的资源。
		/// </summary>
		~frmProcesses()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::TableLayoutPanel^ tableLayoutPanel1;
	private: System::Windows::Forms::SplitContainer^ splitContainer1;
	private: System::Windows::Forms::ListView^ listView1;
	private: System::Windows::Forms::ListView^ listView2;
	private: System::Windows::Forms::GroupBox^ groupBox1;

	private: System::Windows::Forms::PictureBox^ picTrap;
	private:
		/// <summary>
		/// 必需的设计器变量。
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// 设计器支持所需的方法 - 不要修改
		/// 使用代码编辑器修改此方法的内容。
		/// </summary>
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(frmProcesses::typeid));
			this->tableLayoutPanel1 = (gcnew System::Windows::Forms::TableLayoutPanel());
			this->splitContainer1 = (gcnew System::Windows::Forms::SplitContainer());
			this->listView1 = (gcnew System::Windows::Forms::ListView());
			this->listView2 = (gcnew System::Windows::Forms::ListView());
			this->groupBox1 = (gcnew System::Windows::Forms::GroupBox());
			this->picTrap = (gcnew System::Windows::Forms::PictureBox());
			this->tableLayoutPanel1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->splitContainer1))->BeginInit();
			this->splitContainer1->Panel1->SuspendLayout();
			this->splitContainer1->Panel2->SuspendLayout();
			this->splitContainer1->SuspendLayout();
			this->groupBox1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picTrap))->BeginInit();
			this->SuspendLayout();
			// 
			// tableLayoutPanel1
			// 
			this->tableLayoutPanel1->ColumnCount = 1;
			this->tableLayoutPanel1->ColumnStyles->Add((gcnew System::Windows::Forms::ColumnStyle(System::Windows::Forms::SizeType::Percent,
				100)));
			this->tableLayoutPanel1->Controls->Add(this->splitContainer1, 0, 0);
			this->tableLayoutPanel1->Controls->Add(this->groupBox1, 0, 1);
			this->tableLayoutPanel1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->tableLayoutPanel1->Location = System::Drawing::Point(0, 0);
			this->tableLayoutPanel1->Name = L"tableLayoutPanel1";
			this->tableLayoutPanel1->RowCount = 2;
			this->tableLayoutPanel1->RowStyles->Add((gcnew System::Windows::Forms::RowStyle(System::Windows::Forms::SizeType::Percent, 100)));
			this->tableLayoutPanel1->RowStyles->Add((gcnew System::Windows::Forms::RowStyle(System::Windows::Forms::SizeType::Absolute, 100)));
			this->tableLayoutPanel1->RowStyles->Add((gcnew System::Windows::Forms::RowStyle(System::Windows::Forms::SizeType::Absolute, 20)));
			this->tableLayoutPanel1->Size = System::Drawing::Size(1262, 953);
			this->tableLayoutPanel1->TabIndex = 0;
			// 
			// splitContainer1
			// 
			this->splitContainer1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->splitContainer1->Location = System::Drawing::Point(3, 3);
			this->splitContainer1->Name = L"splitContainer1";
			this->splitContainer1->Orientation = System::Windows::Forms::Orientation::Horizontal;
			// 
			// splitContainer1.Panel1
			// 
			this->splitContainer1->Panel1->Controls->Add(this->listView1);
			// 
			// splitContainer1.Panel2
			// 
			this->splitContainer1->Panel2->Controls->Add(this->listView2);
			this->splitContainer1->Size = System::Drawing::Size(1256, 847);
			this->splitContainer1->SplitterDistance = 273;
			this->splitContainer1->TabIndex = 0;
			// 
			// listView1
			// 
			this->listView1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->listView1->HideSelection = false;
			this->listView1->Location = System::Drawing::Point(0, 0);
			this->listView1->Name = L"listView1";
			this->listView1->Size = System::Drawing::Size(1256, 273);
			this->listView1->TabIndex = 0;
			this->listView1->UseCompatibleStateImageBehavior = false;
			this->listView1->DoubleClick += gcnew System::EventHandler(this, &frmProcesses::listView1_DoubleClick);
			// 
			// listView2
			// 
			this->listView2->Dock = System::Windows::Forms::DockStyle::Fill;
			this->listView2->HideSelection = false;
			this->listView2->Location = System::Drawing::Point(0, 0);
			this->listView2->Name = L"listView2";
			this->listView2->Size = System::Drawing::Size(1256, 570);
			this->listView2->TabIndex = 0;
			this->listView2->UseCompatibleStateImageBehavior = false;
			// 
			// groupBox1
			// 
			this->groupBox1->Controls->Add(this->picTrap);
			this->groupBox1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->groupBox1->Location = System::Drawing::Point(3, 856);
			this->groupBox1->Name = L"groupBox1";
			this->groupBox1->Size = System::Drawing::Size(1256, 94);
			this->groupBox1->TabIndex = 1;
			this->groupBox1->TabStop = false;
			// 
			// picTrap
			// 
			this->picTrap->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"picTrap.Image")));
			this->picTrap->ImageLocation = L"";
			this->picTrap->InitialImage = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"picTrap.InitialImage")));
			this->picTrap->Location = System::Drawing::Point(10, 20);
			this->picTrap->Margin = System::Windows::Forms::Padding(4);
			this->picTrap->Name = L"picTrap";
			this->picTrap->Size = System::Drawing::Size(64, 64);
			this->picTrap->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->picTrap->TabIndex = 9;
			this->picTrap->TabStop = false;
			this->picTrap->MouseDown += gcnew System::Windows::Forms::MouseEventHandler(this, &frmProcesses::picTrap_MouseDown);
			this->picTrap->MouseMove += gcnew System::Windows::Forms::MouseEventHandler(this, &frmProcesses::picTrap_MouseMove);
			this->picTrap->MouseUp += gcnew System::Windows::Forms::MouseEventHandler(this, &frmProcesses::picTrap_MouseUp);
			// 
			// frmProcesses
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 24);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1262, 953);
			this->Controls->Add(this->tableLayoutPanel1);
			this->Name = L"frmProcesses";
			this->Load += gcnew System::EventHandler(this, &frmProcesses::frmProcesses_Load);
			this->tableLayoutPanel1->ResumeLayout(false);
			this->splitContainer1->Panel1->ResumeLayout(false);
			this->splitContainer1->Panel2->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->splitContainer1))->EndInit();
			this->splitContainer1->ResumeLayout(false);
			this->groupBox1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picTrap))->EndInit();
			this->ResumeLayout(false);

		}
#pragma endregion
	private:
		WndSPY::frmRgn^ rgn = gcnew WndSPY::frmRgn();
	protected:
		System::Void RefreshProcesses();
		System::Void RefreshModules(System::Int32 processId);
	protected: System::Void WndProc(System::Windows::Forms::Message% m) override;
	private: System::Void frmProcesses_Load(System::Object^ sender, System::EventArgs^ e);
	private: System::Void picTrap_MouseMove(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e);
	private: System::Void picTrap_MouseDown(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e);
	private: System::Void picTrap_MouseUp(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e);
	private: System::Void ContextMenuStrip_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void listView1_DoubleClick(System::Object^ sender, System::EventArgs^ e);
};
}
