#pragma once
#include "ResultForm.h"

namespace PhishingChecker {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class MainForm : public System::Windows::Forms::Form
    {
    public:
        MainForm(void)
        {
            InitializeComponent();
        }

    protected:
        ~MainForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        System::Windows::Forms::GroupBox^ groupBoxUrl;
        System::Windows::Forms::Label^ lblUrl;
        System::Windows::Forms::TextBox^ txtUrl;
        System::Windows::Forms::GroupBox^ groupBoxActions;
        System::Windows::Forms::Button^ btnCheckUrl;
        System::Windows::Forms::Button^ btnCheckFile;
        System::Windows::Forms::Button^ btnCheckEmail;
        System::Windows::Forms::ToolTip^ toolTip;

    private:
        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->groupBoxUrl = (gcnew System::Windows::Forms::GroupBox());
            this->lblUrl = (gcnew System::Windows::Forms::Label());
            this->txtUrl = (gcnew System::Windows::Forms::TextBox());
            this->groupBoxActions = (gcnew System::Windows::Forms::GroupBox());
            this->btnCheckUrl = (gcnew System::Windows::Forms::Button());
            this->btnCheckFile = (gcnew System::Windows::Forms::Button());
            this->btnCheckEmail = (gcnew System::Windows::Forms::Button());
            this->toolTip = (gcnew System::Windows::Forms::ToolTip(this->components));
            this->groupBoxUrl->SuspendLayout();
            this->groupBoxActions->SuspendLayout();
            this->SuspendLayout();
            // 
            // groupBoxUrl
            // 
            this->groupBoxUrl->Controls->Add(this->lblUrl);
            this->groupBoxUrl->Controls->Add(this->txtUrl);
            this->groupBoxUrl->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.0F));
            this->groupBoxUrl->Location = System::Drawing::Point(10, 10);
            this->groupBoxUrl->Name = L"groupBoxUrl";
            this->groupBoxUrl->Size = System::Drawing::Size(400, 80);
            this->groupBoxUrl->TabIndex = 0;
            this->groupBoxUrl->TabStop = false;
            this->groupBoxUrl->Text = L"Введення URL";
            // 
            // lblUrl
            // 
            this->lblUrl->AutoSize = true;
            this->lblUrl->Location = System::Drawing::Point(10, 20);
            this->lblUrl->Name = L"lblUrl";
            this->lblUrl->Size = System::Drawing::Size(150, 15);
            this->lblUrl->TabIndex = 0;
            this->lblUrl->Text = L"Введіть підозріле посилання:";
            // 
            // txtUrl
            // 
            this->txtUrl->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.0F));
            this->txtUrl->Location = System::Drawing::Point(10, 40);
            this->txtUrl->Name = L"txtUrl";
            this->txtUrl->Size = System::Drawing::Size(380, 23);
            this->txtUrl->TabIndex = 1;
            this->toolTip->SetToolTip(this->txtUrl, L"Введіть URL, наприклад, https://example.com");
            // 
            // groupBoxActions
            // 
            this->groupBoxActions->Controls->Add(this->btnCheckUrl);
            this->groupBoxActions->Controls->Add(this->btnCheckFile);
            this->groupBoxActions->Controls->Add(this->btnCheckEmail);
            this->groupBoxActions->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.0F));
            this->groupBoxActions->Location = System::Drawing::Point(10, 100);
            this->groupBoxActions->Name = L"groupBoxActions";
            this->groupBoxActions->Size = System::Drawing::Size(400, 80);
            this->groupBoxActions->TabIndex = 1;
            this->groupBoxActions->TabStop = false;
            this->groupBoxActions->Text = L"Дії";
            // 
            // btnCheckUrl
            // 
            this->btnCheckUrl->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnCheckUrl->FlatAppearance->BorderSize = 1;
            this->btnCheckUrl->BackColor = System::Drawing::Color::LightGreen;
            this->btnCheckUrl->Location = System::Drawing::Point(10, 30);
            this->btnCheckUrl->Name = L"btnCheckUrl";
            this->btnCheckUrl->Size = System::Drawing::Size(120, 35);
            this->btnCheckUrl->TabIndex = 2;
            this->btnCheckUrl->Text = L"Перевірити URL";
            this->btnCheckUrl->UseVisualStyleBackColor = false;
            this->btnCheckUrl->Click += gcnew System::EventHandler(this, &MainForm::btnCheckUrl_Click);
            this->toolTip->SetToolTip(this->btnCheckUrl, L"Перевірити введене посилання на ознаки фішингу");
            // 
            // btnCheckFile
            // 
            this->btnCheckFile->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnCheckFile->FlatAppearance->BorderSize = 1;
            this->btnCheckFile->BackColor = System::Drawing::Color::LightGreen;
            this->btnCheckFile->Location = System::Drawing::Point(140, 30);
            this->btnCheckFile->Name = L"btnCheckFile";
            this->btnCheckFile->Size = System::Drawing::Size(120, 35);
            this->btnCheckFile->TabIndex = 3;
            this->btnCheckFile->Text = L"Перевірити файл";
            this->btnCheckFile->UseVisualStyleBackColor = false;
            this->btnCheckFile->Click += gcnew System::EventHandler(this, &MainForm::btnCheckFile_Click);
            this->toolTip->SetToolTip(this->btnCheckFile, L"Перевірити вкладення на підозрілі розширення та вміст");
            // 
            // btnCheckEmail
            // 
            this->btnCheckEmail->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnCheckEmail->FlatAppearance->BorderSize = 1;
            this->btnCheckEmail->BackColor = System::Drawing::Color::LightGreen;
            this->btnCheckEmail->Location = System::Drawing::Point(270, 30);
            this->btnCheckEmail->Name = L"btnCheckEmail";
            this->btnCheckEmail->Size = System::Drawing::Size(120, 35);
            this->btnCheckEmail->TabIndex = 4;
            this->btnCheckEmail->Text = L"Перевірити лист";
            this->btnCheckEmail->UseVisualStyleBackColor = false;
            this->btnCheckEmail->Click += gcnew System::EventHandler(this, &MainForm::btnCheckEmail_Click);
            this->toolTip->SetToolTip(this->btnCheckEmail, L"Перевірити електронний лист на фішингові ознаки");
            // 
            // MainForm
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(420, 200);
            this->Controls->Add(this->groupBoxActions);
            this->Controls->Add(this->groupBoxUrl);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->Name = L"MainForm";
            this->Text = L"Перевірка фішингу";
            this->groupBoxUrl->ResumeLayout(false);
            this->groupBoxUrl->PerformLayout();
            this->groupBoxActions->ResumeLayout(false);
            this->ResumeLayout(false);
        }
#pragma endregion

    private:
        System::Void btnCheckUrl_Click(System::Object^ sender, System::EventArgs^ e)
        {
            String^ url = txtUrl->Text->Trim();
            if (String::IsNullOrEmpty(url))
            {
                MessageBox::Show(L"Будь ласка, введіть посилання.", L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            ResultForm^ resultForm = gcnew ResultForm(url, nullptr, nullptr);
            resultForm->ShowDialog();
        }

        System::Void btnCheckFile_Click(System::Object^ sender, System::EventArgs^ e)
        {
            OpenFileDialog^ openFileDialog = gcnew OpenFileDialog();
            openFileDialog->Filter = L"Усі файли (*.*)|*.*";
            openFileDialog->Title = L"Виберіть файл для перевірки";
            if (openFileDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                ResultForm^ resultForm = gcnew ResultForm(nullptr, openFileDialog->FileName, nullptr);
                resultForm->ShowDialog();
            }
        }

        System::Void btnCheckEmail_Click(System::Object^ sender, System::EventArgs^ e)
        {
            OpenFileDialog^ openFileDialog = gcnew OpenFileDialog();
            openFileDialog->Filter = L"Текстові файли (*.txt;*.eml)|*.txt;*.eml";
            openFileDialog->Title = L"Виберіть файл електронного листа";
            if (openFileDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                ResultForm^ resultForm = gcnew ResultForm(nullptr, nullptr, openFileDialog->FileName);
                resultForm->ShowDialog();
            }
        }
    };
}