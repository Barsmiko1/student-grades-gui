#include "MainForm.h"

#include <msclr/marshal_cppstd.h>

#include <exception>
#include <string>
#include <vector>

#include "Results.h"
#include "Student.h"

// marshal_cppstd.h includes windows.h, and windows.h changes the name
// ExtractAssociatedIcon into ExtractAssociatedIconW. We need the .NET one, so we remove that name.
#undef ExtractAssociatedIcon

using namespace System;
using namespace System::IO;
using namespace System::Windows::Forms;

namespace StudentGradesGui {

MainForm::MainForm() {
    this->Text = "Student Grades 1.0";
    this->ClientSize = System::Drawing::Size(900, 560);
    this->MinimumSize = System::Drawing::Size(600, 400);
    this->StartPosition = FormStartPosition::CenterScreen;

    // the icon is inside the .exe file (see app.rc)
    this->Icon = System::Drawing::Icon::ExtractAssociatedIcon(Application::ExecutablePath);

    // the text boxes are added first, so they fill the space
    // that is left after the menu (top) and the status bar (bottom)
    createTextBoxes();
    createStatusBar();
    createMenu();

    this->FormClosing += gcnew FormClosingEventHandler(this, &MainForm::MainForm_FormClosing);

    showStatus("Open a data file (File > Open data file) or type the students into the left box.");
}

// Makes two text boxes next to each other: data on the left, results on the right.
void MainForm::createTextBoxes() {
    dataTextBox = gcnew TextBox();
    dataTextBox->Multiline = true;
    dataTextBox->ScrollBars = ScrollBars::Both;
    dataTextBox->WordWrap = false;
    dataTextBox->Dock = DockStyle::Fill;
    dataTextBox->Font = gcnew System::Drawing::Font("Consolas", 10);

    resultsTextBox = gcnew TextBox();
    resultsTextBox->Multiline = true;
    resultsTextBox->ScrollBars = ScrollBars::Both;
    resultsTextBox->WordWrap = false;
    resultsTextBox->Dock = DockStyle::Fill;
    resultsTextBox->Font = gcnew System::Drawing::Font("Consolas", 10);
    resultsTextBox->ReadOnly = true; // the user can not change the results
    resultsTextBox->BackColor = System::Drawing::SystemColors::Window;

    GroupBox^ dataGroup = gcnew GroupBox();
    dataGroup->Text = "Student data: name surname homework marks... exam";
    dataGroup->Dock = DockStyle::Fill;
    dataGroup->Controls->Add(dataTextBox);

    GroupBox^ resultsGroup = gcnew GroupBox();
    resultsGroup->Text = "Results";
    resultsGroup->Dock = DockStyle::Fill;
    resultsGroup->Controls->Add(resultsTextBox);

    // a table with two columns, each column takes half of the width
    TableLayoutPanel^ table = gcnew TableLayoutPanel();
    table->Dock = DockStyle::Fill;
    table->ColumnCount = 2;
    table->RowCount = 1;
    table->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 50));
    table->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 50));
    table->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100));
    table->Controls->Add(dataGroup, 0, 0);
    table->Controls->Add(resultsGroup, 1, 0);

    this->Controls->Add(table);
}

void MainForm::createStatusBar() {
    StatusStrip^ statusBar = gcnew StatusStrip();
    statusLabel = gcnew ToolStripStatusLabel();
    statusBar->Items->Add(statusLabel);
    this->Controls->Add(statusBar);
}

}
