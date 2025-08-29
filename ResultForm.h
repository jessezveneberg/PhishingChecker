#pragma once
#include "PhishingDetector.h"

namespace PhishingChecker {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class ResultForm : public System::Windows::Forms::Form
    {
    public:
        ResultForm(String^ url, String^ filePath, String^ emailPath)
        {
            InitializeComponent();
            PerformCheck(url, filePath, emailPath);
        }

    protected:
        ~ResultForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        System::Windows::Forms::GroupBox^ groupBoxResults;
        System::Windows::Forms::Label^ lblResult;
        System::Windows::Forms::TextBox^ txtResult;
        System::Windows::Forms::Button^ btnClose;
        System::Windows::Forms::ToolTip^ toolTip;

    private:
        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->groupBoxResults = (gcnew System::Windows::Forms::GroupBox());
            this->lblResult = (gcnew System::Windows::Forms::Label());
            this->txtResult = (gcnew System::Windows::Forms::TextBox());
            this->btnClose = (gcnew System::Windows::Forms::Button());
            this->toolTip = (gcnew System::Windows::Forms::ToolTip(this->components));
            this->groupBoxResults->SuspendLayout();
            this->SuspendLayout();
            // 
            // groupBoxResults
            // 
            this->groupBoxResults->Controls->Add(this->lblResult);
            this->groupBoxResults->Controls->Add(this->txtResult);
            this->groupBoxResults->Controls->Add(this->btnClose);
            this->groupBoxResults->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.0F));
            this->groupBoxResults->Location = System::Drawing::Point(10, 10);
            this->groupBoxResults->Name = L"groupBoxResults";
            this->groupBoxResults->Size = System::Drawing::Size(500, 340);
            this->groupBoxResults->TabIndex = 0;
            this->groupBoxResults->TabStop = false;
            this->groupBoxResults->Text = L"Результати перевірки";
            // 
            // lblResult
            // 
            this->lblResult->AutoSize = true;
            this->lblResult->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.0F, System::Drawing::FontStyle::Bold));
            this->lblResult->Location = System::Drawing::Point(10, 20);
            this->lblResult->Name = L"lblResult";
            this->lblResult->Size = System::Drawing::Size(120, 19);
            this->lblResult->TabIndex = 0;
            this->lblResult->Text = L"Результати:";
            // 
            // txtResult
            // 
            this->txtResult->BackColor = System::Drawing::Color::LightGray;
            this->txtResult->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.0F));
            this->txtResult->Location = System::Drawing::Point(10, 45);
            this->txtResult->Multiline = true;
            this->txtResult->Name = L"txtResult";
            this->txtResult->ReadOnly = true;
            this->txtResult->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
            this->txtResult->Size = System::Drawing::Size(480, 260);
            this->txtResult->TabIndex = 1;
            this->toolTip->SetToolTip(this->txtResult, L"Результати аналізу на ознаки фішингу");
            // 
            // btnClose
            // 
            this->btnClose->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnClose->FlatAppearance->BorderSize = 1;
            this->btnClose->BackColor = System::Drawing::Color::LightGreen;
            this->btnClose->Location = System::Drawing::Point(390, 315);
            this->btnClose->Name = L"btnClose";
            this->btnClose->Size = System::Drawing::Size(100, 25);
            this->btnClose->TabIndex = 2;
            this->btnClose->Text = L"Закрити";
            this->btnClose->UseVisualStyleBackColor = false;
            this->btnClose->Click += gcnew System::EventHandler(this, &ResultForm::btnClose_Click);
            this->toolTip->SetToolTip(this->btnClose, L"Закрити вікно результатів");
            // 
            // ResultForm
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(520, 400);
            this->Controls->Add(this->groupBoxResults);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->Name = L"ResultForm";
            this->Text = L"Результати перевірки";
            this->groupBoxResults->ResumeLayout(false);
            this->groupBoxResults->PerformLayout();
            this->ResumeLayout(false);
        }
#pragma endregion

    private:
        void PerformCheck(String^ url, String^ filePath, String^ emailPath)
        {
            PhishingDetector detector;
            std::string result;

            // Перевірка URL, якщо надано
            if (!String::IsNullOrEmpty(url)) {
                std::string stdUrl;
                array<Char>^ chars = url->ToCharArray();
                for (int i = 0; i < chars->Length; i++) {
                    stdUrl += static_cast<char>(chars[i]);
                }
                result += detector.CheckPhishing(stdUrl);
            }

            // Перевірка файлу, якщо надано
            if (!String::IsNullOrEmpty(filePath)) {
                std::string stdFilePath;
                array<Char>^ chars = filePath->ToCharArray();
                for (int i = 0; i < chars->Length; i++) {
                    stdFilePath += static_cast<char>(chars[i]);
                }
                result += detector.CheckFile(stdFilePath);
            }

            // Перевірка листа, якщо надано
            if (!String::IsNullOrEmpty(emailPath)) {
                std::string stdEmailPath;
                array<Char>^ chars = emailPath->ToCharArray();
                for (int i = 0; i < chars->Length; i++) {
                    stdEmailPath += static_cast<char>(chars[i]);
                }
                result += detector.CheckEmail(stdEmailPath);
            }

            String^ resultStr = gcnew String(result.c_str());
            txtResult->Text = resultStr;
        }

        System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e)
        {
            this->Close();
        }
    };
}