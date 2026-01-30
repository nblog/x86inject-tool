#pragma once

namespace WndSPY {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Collections::Generic;
	using namespace System::Drawing;

	/// <summary>
	/// x86Inject ժҪ
	/// </summary>
	public ref class x86Inject : public System::Windows::Forms::Form
	{
	public:
		x86Inject(void)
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
		~x86Inject()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::Button^ btnTemplate;
	private: System::Windows::Forms::TextBox^ textBox1;
	protected:


	protected:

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
			this->btnTemplate = (gcnew System::Windows::Forms::Button());
			this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			this->SuspendLayout();
			// 
			// btnTemplate
			// 
			this->btnTemplate->Location = System::Drawing::Point(31, 31);
			this->btnTemplate->Margin = System::Windows::Forms::Padding(4);
			this->btnTemplate->Name = L"btnTemplate";
			this->btnTemplate->Size = System::Drawing::Size(157, 67);
			this->btnTemplate->TabIndex = 1;
			this->btnTemplate->Text = L"Template";
			this->btnTemplate->UseVisualStyleBackColor = true;
			this->btnTemplate->Click += gcnew System::EventHandler(this, &x86Inject::btnTemplate_Click);
			// 
			// textBox1
			// 
			this->textBox1->Location = System::Drawing::Point(31, 126);
			this->textBox1->Multiline = true;
			this->textBox1->Name = L"textBox1";
			this->textBox1->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
			this->textBox1->Size = System::Drawing::Size(846, 587);
			this->textBox1->TabIndex = 2;
			// 
			// x86Inject
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 24);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(904, 725);
			this->Controls->Add(this->textBox1);
			this->Controls->Add(this->btnTemplate);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->Margin = System::Windows::Forms::Padding(4);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"x86Inject";
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &x86Inject::x86Inject_FormClosing);
			this->Load += gcnew System::EventHandler(this, &x86Inject::x86Inject_Load);
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	protected:
	private: System::Void x86Inject_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e);
	private: System::Void x86Inject_Load(System::Object^ sender, System::EventArgs^ e);
	private: System::Void btnTemplate_Click(System::Object^ sender, System::EventArgs^ e);
	};
}
