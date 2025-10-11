#include <iostream>

#pragma once

namespace OpenGL {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for ToolWindow
	/// </summary>
	public ref class ToolWindow : public System::Windows::Forms::Form
	{
	public:
		static float LightColorR;
		static float LightColorG;
		static float LightColorB;
		static float EarthPositionX;
		static float EarthPositionY;
		static float EarthPositionZ;
		static float SunRotation;
	private: System::Windows::Forms::Label^ colorLabel;
	private: System::Windows::Forms::Label^ rotationLabel;
	private: System::Windows::Forms::Label^ positionLabel;
	private: System::Windows::Forms::TrackBar^ rotationSlider;
	
	private: System::Windows::Forms::Label^ labelR;
	private: System::Windows::Forms::Label^ labelG;
	private: System::Windows::Forms::Label^ labelB;
	
	private: System::Windows::Forms::Label^ labelX;
	private: System::Windows::Forms::Label^ labelY;
	private: System::Windows::Forms::Label^ labelZ;

	private: System::Windows::Forms::TrackBar^ lightSliderR;
	private: System::Windows::Forms::TrackBar^ lightSliderG;
	private: System::Windows::Forms::TrackBar^ lightSliderB;

	private: System::Windows::Forms::TrackBar^ earthSliderX;
	private: System::Windows::Forms::TrackBar^ earthSliderY;
	private: System::Windows::Forms::TrackBar^ earthSliderZ;

	public:
		ToolWindow(void)
		{
			InitializeComponent();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~ToolWindow()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

	#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->colorLabel = (gcnew System::Windows::Forms::Label());
			this->rotationLabel = (gcnew System::Windows::Forms::Label());
			this->positionLabel = (gcnew System::Windows::Forms::Label());
			this->rotationSlider = (gcnew System::Windows::Forms::TrackBar());
			this->labelR = (gcnew System::Windows::Forms::Label());
			this->labelG = (gcnew System::Windows::Forms::Label());
			this->labelB = (gcnew System::Windows::Forms::Label());
			this->lightSliderR = (gcnew System::Windows::Forms::TrackBar());
			this->lightSliderG = (gcnew System::Windows::Forms::TrackBar());
			this->lightSliderB = (gcnew System::Windows::Forms::TrackBar());
			this->labelX = (gcnew System::Windows::Forms::Label());
			this->labelY = (gcnew System::Windows::Forms::Label());
			this->labelZ = (gcnew System::Windows::Forms::Label());
			this->earthSliderX = (gcnew System::Windows::Forms::TrackBar());
			this->earthSliderY = (gcnew System::Windows::Forms::TrackBar());
			this->earthSliderZ = (gcnew System::Windows::Forms::TrackBar());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->rotationSlider))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->lightSliderR))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->lightSliderG))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->lightSliderB))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->earthSliderX))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->earthSliderY))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->earthSliderZ))->BeginInit();
			this->SuspendLayout();
			// 
			// colorLabel
			// 
			this->colorLabel->AutoSize = true;
			this->colorLabel->Font = (gcnew System::Drawing::Font(L"SimSun", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(134)));
			this->colorLabel->Location = System::Drawing::Point(12, 9);
			this->colorLabel->Name = L"colorLabel";
			this->colorLabel->Size = System::Drawing::Size(84, 14);
			this->colorLabel->TabIndex = 5;
			this->colorLabel->Text = L"Light Color";
			// 
			// rotationLabel
			// 
			this->rotationLabel->AutoSize = true;
			this->rotationLabel->Font = (gcnew System::Drawing::Font(L"SimSun", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(134)));
			this->rotationLabel->Location = System::Drawing::Point(12, 98);
			this->rotationLabel->Name = L"rotationLabel";
			this->rotationLabel->Size = System::Drawing::Size(126, 14);
			this->rotationLabel->TabIndex = 11;
			this->rotationLabel->Text = L"Sun Rotation Rate";
			// 
			// positionLabel
			// 
			this->positionLabel->AutoSize = true;
			this->positionLabel->Font = (gcnew System::Drawing::Font(L"SimSun", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(134)));
			this->positionLabel->Location = System::Drawing::Point(12, 146);
			this->positionLabel->Name = L"positionLabel";
			this->positionLabel->Size = System::Drawing::Size(105, 14);
			this->positionLabel->TabIndex = 13;
			this->positionLabel->Text = L"Earth Position";
			// 
			// rotationSlider
			// 
			this->rotationSlider->Location = System::Drawing::Point(176, 98);
			this->rotationSlider->Maximum = 100;
			this->rotationSlider->Name = L"rotationSlider";
			this->rotationSlider->Size = System::Drawing::Size(246, 45);
			this->rotationSlider->TabIndex = 12;
			this->rotationSlider->TickFrequency = 5;
			this->rotationSlider->Value = (SunRotation / 0.1f) * this->rotationSlider->Maximum;
			this->rotationSlider->Scroll += gcnew System::EventHandler(this, &ToolWindow::rotation_Scroll);
			// 
			// labelR
			// 
			this->labelR->AutoSize = true;
			this->labelR->Font = (gcnew System::Drawing::Font(L"SimSun", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(134)));
			this->labelR->Location = System::Drawing::Point(156, 9);
			this->labelR->Name = L"labelR";
			this->labelR->Size = System::Drawing::Size(14, 14);
			this->labelR->TabIndex = 6;
			this->labelR->Text = L"R";
			// 
			// labelG
			// 
			this->labelG->AutoSize = true;
			this->labelG->Font = (gcnew System::Drawing::Font(L"SimSun", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(134)));
			this->labelG->Location = System::Drawing::Point(156, 36);
			this->labelG->Name = L"labelG";
			this->labelG->Size = System::Drawing::Size(14, 14);
			this->labelG->TabIndex = 8;
			this->labelG->Text = L"G";
			// 
			// labelB
			// 
			this->labelB->AutoSize = true;
			this->labelB->Font = (gcnew System::Drawing::Font(L"SimSun", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(134)));
			this->labelB->Location = System::Drawing::Point(156, 67);
			this->labelB->Name = L"labelB";
			this->labelB->Size = System::Drawing::Size(14, 14);
			this->labelB->TabIndex = 10;
			this->labelB->Text = L"B";
			// 
			// lightSliderR
			// 
			this->lightSliderR->Location = System::Drawing::Point(176, 9);
			this->lightSliderR->Maximum = 255;
			this->lightSliderR->Name = L"lightSliderR";
			this->lightSliderR->Size = System::Drawing::Size(246, 45);
			this->lightSliderR->TabIndex = 3;
			this->lightSliderR->TickFrequency = 10;
			this->lightSliderR->Value = this->lightSliderR->Maximum * LightColorR;
			this->lightSliderR->Scroll += gcnew System::EventHandler(this, &ToolWindow::rSlider_Scroll);
			// 
			// lightSliderG
			// 
			this->lightSliderG->Location = System::Drawing::Point(176, 36);
			this->lightSliderG->Maximum = 255;
			this->lightSliderG->Name = L"lightSliderG";
			this->lightSliderG->Size = System::Drawing::Size(246, 45);
			this->lightSliderG->TabIndex = 7;
			this->lightSliderG->TickFrequency = 10;
			this->lightSliderG->Value = this->lightSliderG->Maximum * LightColorG;
			this->lightSliderG->Scroll += gcnew System::EventHandler(this, &ToolWindow::gSlider_Scroll);
			// 
			// lightSliderB
			// 
			this->lightSliderB->Location = System::Drawing::Point(176, 67);
			this->lightSliderB->Maximum = 255;
			this->lightSliderB->Name = L"lightSliderB";
			this->lightSliderB->Size = System::Drawing::Size(246, 45);
			this->lightSliderB->TabIndex = 9;
			this->lightSliderB->TickFrequency = 10;
			this->lightSliderB->Value = this->lightSliderB->Maximum * LightColorB;
			this->lightSliderB->Scroll += gcnew System::EventHandler(this, &ToolWindow::bSlider_Scroll);
			// 
			// labelX
			// 
			this->labelX->AutoSize = true;
			this->labelX->Font = (gcnew System::Drawing::Font(L"SimSun", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(134)));
			this->labelX->Location = System::Drawing::Point(156, 146);
			this->labelX->Name = L"labelX";
			this->labelX->Size = System::Drawing::Size(14, 14);
			this->labelX->TabIndex = 15;
			this->labelX->Text = L"X";
			// 
			// labelY
			// 
			this->labelY->AutoSize = true;
			this->labelY->Font = (gcnew System::Drawing::Font(L"SimSun", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(134)));
			this->labelY->Location = System::Drawing::Point(156, 173);
			this->labelY->Name = L"labelY";
			this->labelY->Size = System::Drawing::Size(14, 14);
			this->labelY->TabIndex = 17;
			this->labelY->Text = L"Y";
			// 
			// labelZ
			// 
			this->labelZ->AutoSize = true;
			this->labelZ->Font = (gcnew System::Drawing::Font(L"SimSun", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(134)));
			this->labelZ->Location = System::Drawing::Point(156, 204);
			this->labelZ->Name = L"labelZ";
			this->labelZ->Size = System::Drawing::Size(14, 14);
			this->labelZ->TabIndex = 19;
			this->labelZ->Text = L"Z";
			// 
			// earthSliderX
			// 
			this->earthSliderX->Location = System::Drawing::Point(176, 146);
			this->earthSliderX->Maximum = 100;
			this->earthSliderX->Name = L"earthSliderX";
			this->earthSliderX->Size = System::Drawing::Size(246, 45);
			this->earthSliderX->TabIndex = 14;
			this->earthSliderX->TickFrequency = 5;
			this->earthSliderX->Value = (EarthPositionX + 1000) / 2000 * this->earthSliderX->Maximum;
			this->earthSliderX->Scroll += gcnew System::EventHandler(this, &ToolWindow::xSlider_Scroll);
			// 
			// earthSliderY
			// 
			this->earthSliderY->Location = System::Drawing::Point(176, 173);
			this->earthSliderY->Maximum = 100;
			this->earthSliderY->Name = L"earthSliderY";
			this->earthSliderY->Size = System::Drawing::Size(246, 45);
			this->earthSliderY->TabIndex = 16;
			this->earthSliderY->TickFrequency = 5;
			this->earthSliderY->Value = (EarthPositionY + 1000) / 2000 * this->earthSliderY->Maximum;
			this->earthSliderY->Scroll += gcnew System::EventHandler(this, &ToolWindow::ySlider_Scroll);
			// 
			// earthSliderZ
			// 
			this->earthSliderZ->Location = System::Drawing::Point(176, 204);
			this->earthSliderZ->Maximum = 100;
			this->earthSliderZ->Name = L"earthSliderZ";
			this->earthSliderZ->Size = System::Drawing::Size(246, 45);
			this->earthSliderZ->TabIndex = 18;
			this->earthSliderZ->TickFrequency = 5;
			this->earthSliderZ->Value = (EarthPositionZ + 1000) / 2000 * this->earthSliderZ->Maximum;
			this->earthSliderZ->Scroll += gcnew System::EventHandler(this, &ToolWindow::zSlider_Scroll);
			// 
			// ToolWindow
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 12);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(434, 248);
			this->Controls->Add(this->labelZ);
			this->Controls->Add(this->earthSliderZ);
			this->Controls->Add(this->labelY);
			this->Controls->Add(this->earthSliderY);
			this->Controls->Add(this->labelX);
			this->Controls->Add(this->earthSliderX);
			this->Controls->Add(this->positionLabel);
			this->Controls->Add(this->rotationSlider);
			this->Controls->Add(this->rotationLabel);
			this->Controls->Add(this->labelB);
			this->Controls->Add(this->lightSliderB);
			this->Controls->Add(this->labelG);
			this->Controls->Add(this->lightSliderG);
			this->Controls->Add(this->labelR);
			this->Controls->Add(this->colorLabel);
			this->Controls->Add(this->lightSliderR);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedToolWindow;
			this->Margin = System::Windows::Forms::Padding(2);
			this->Name = L"ToolWindow";
			this->Text = L"ToolWindow";
			this->TopMost = true;
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->rotationSlider))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->lightSliderR))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->lightSliderG))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->lightSliderB))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->earthSliderX))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->earthSliderY))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->earthSliderZ))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
	#pragma endregion
	private: System::Void rSlider_Scroll(System::Object^ sender, System::EventArgs^ e) {
		LightColorR = (float)((TrackBar^)sender)->Value / (float)((TrackBar^)sender)->Maximum;
	}
	private: System::Void gSlider_Scroll(System::Object^ sender, System::EventArgs^ e) {
		LightColorG = (float)((TrackBar^)sender)->Value / (float)((TrackBar^)sender)->Maximum;
	}
	private: System::Void bSlider_Scroll(System::Object^ sender, System::EventArgs^ e) {
		LightColorB = (float)((TrackBar^)sender)->Value / (float)((TrackBar^)sender)->Maximum;
	}
	private: System::Void rotation_Scroll(System::Object^ sender, System::EventArgs^ e) {
		SunRotation = (float)((TrackBar^)sender)->Value / (float)((TrackBar^)sender)->Maximum * 0.05f;
	}
	private: System::Void xSlider_Scroll(System::Object^ sender, System::EventArgs^ e) {
		EarthPositionX = (float)((TrackBar^)sender)->Value / (float)((TrackBar^)sender)->Maximum * 2000 - 1000;
	}
	private: System::Void ySlider_Scroll(System::Object^ sender, System::EventArgs^ e) {
		EarthPositionY = (float)((TrackBar^)sender)->Value / (float)((TrackBar^)sender)->Maximum * 2000 - 1000;
	}
	private: System::Void zSlider_Scroll(System::Object^ sender, System::EventArgs^ e) {
		EarthPositionZ = (float)((TrackBar^)sender)->Value / (float)((TrackBar^)sender)->Maximum * 2000 - 1000;
	}
};
}
