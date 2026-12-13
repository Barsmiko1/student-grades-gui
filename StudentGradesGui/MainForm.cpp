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

void MainForm::createMenu() {
    MenuStrip^ mainMenu = gcnew MenuStrip();

    // File menu: read data from a file, save data, choose the result file, exit
    ToolStripMenuItem^ fileMenu = gcnew ToolStripMenuItem("&File");

    ToolStripMenuItem^ openItem = gcnew ToolStripMenuItem("&Open data file...");
    openItem->ShortcutKeys = static_cast<Keys>(Keys::Control | Keys::O);
    openItem->Click += gcnew EventHandler(this, &MainForm::openMenuItem_Click);
    fileMenu->DropDownItems->Add(openItem);

    ToolStripMenuItem^ saveDataItem = gcnew ToolStripMenuItem("&Save data as...");
    saveDataItem->ShortcutKeys = static_cast<Keys>(Keys::Control | Keys::S);
    saveDataItem->Click += gcnew EventHandler(this, &MainForm::saveDataMenuItem_Click);
    fileMenu->DropDownItems->Add(saveDataItem);

    ToolStripMenuItem^ saveResultsItem = gcnew ToolStripMenuItem("Choose &result file and save results...");
    saveResultsItem->ShortcutKeys = static_cast<Keys>(Keys::Control | Keys::R);
    saveResultsItem->Click += gcnew EventHandler(this, &MainForm::saveResultsMenuItem_Click);
    fileMenu->DropDownItems->Add(saveResultsItem);

    fileMenu->DropDownItems->Add(gcnew ToolStripSeparator());

    ToolStripMenuItem^ exitItem = gcnew ToolStripMenuItem("E&xit");
    exitItem->Click += gcnew EventHandler(this, &MainForm::exitMenuItem_Click);
    fileMenu->DropDownItems->Add(exitItem);

    // Calculate menu: final grade with the average or with the median of the homework
    ToolStripMenuItem^ calculateMenu = gcnew ToolStripMenuItem("&Calculate");

    ToolStripMenuItem^ averageItem = gcnew ToolStripMenuItem("Final grade with &average");
    averageItem->ShortcutKeys = Keys::F5;
    averageItem->Click += gcnew EventHandler(this, &MainForm::averageMenuItem_Click);
    calculateMenu->DropDownItems->Add(averageItem);

    ToolStripMenuItem^ medianItem = gcnew ToolStripMenuItem("Final grade with &median");
    medianItem->ShortcutKeys = Keys::F6;
    medianItem->Click += gcnew EventHandler(this, &MainForm::medianMenuItem_Click);
    calculateMenu->DropDownItems->Add(medianItem);

    // Help menu: about the program
    ToolStripMenuItem^ helpMenu = gcnew ToolStripMenuItem("&Help");

    ToolStripMenuItem^ aboutItem = gcnew ToolStripMenuItem("&About the program");
    aboutItem->ShortcutKeys = Keys::F1;
    aboutItem->Click += gcnew EventHandler(this, &MainForm::aboutMenuItem_Click);
    helpMenu->DropDownItems->Add(aboutItem);

    mainMenu->Items->Add(fileMenu);
    mainMenu->Items->Add(calculateMenu);
    mainMenu->Items->Add(helpMenu);

    this->Controls->Add(mainMenu);
    this->MainMenuStrip = mainMenu;
}

void MainForm::showStatus(String^ message) {
    statusLabel->Text = message;
}

// A Windows text box needs "\r\n" at the end of every line.
// Files made on Linux or Mac have only "\n", so we change them.
String^ MainForm::fixLineEnds(String^ text) {
    return text->Replace("\r\n", "\n")->Replace("\n", "\r\n");
}

void MainForm::openDataFile(String^ fileName) {
    try {
        dataTextBox->Text = fixLineEnds(File::ReadAllText(fileName));
        dataTextBox->Select(0, 0); // nothing selected, cursor at the start
        resultsTextBox->Clear();
        showStatus("Opened " + fileName + ". Now choose Calculate > Final grade with average or median.");
    } catch (Exception^ error) {
        MessageBox::Show("Can not open the file:\n" + error->Message, "Error",
                         MessageBoxButtons::OK, MessageBoxIcon::Error);
    }
}

void MainForm::openMenuItem_Click(Object^ sender, EventArgs^ e) {
    OpenFileDialog^ dialog = gcnew OpenFileDialog();
    dialog->Title = "Open student data file";
    dialog->Filter = "Text files (*.txt)|*.txt|All files (*.*)|*.*";
    // the example file Students.txt is installed next to the program
    dialog->InitialDirectory = Application::StartupPath;

    if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
        openDataFile(dialog->FileName);
    }
}

void MainForm::saveDataMenuItem_Click(Object^ sender, EventArgs^ e) {
    SaveFileDialog^ dialog = gcnew SaveFileDialog();
    dialog->Title = "Save student data";
    dialog->Filter = "Text files (*.txt)|*.txt|All files (*.*)|*.*";
    dialog->DefaultExt = "txt";
    dialog->FileName = "Students.txt";
    // Program Files is read only, so we save into Documents
    dialog->InitialDirectory = Environment::GetFolderPath(Environment::SpecialFolder::MyDocuments);

    if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
        try {
            File::WriteAllText(dialog->FileName, dataTextBox->Text);
            showStatus("Data saved to " + dialog->FileName);
        } catch (Exception^ error) {
            MessageBox::Show("Can not save the file:\n" + error->Message, "Error",
                             MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }
}

void MainForm::saveResultsMenuItem_Click(Object^ sender, EventArgs^ e) {
    if (resultsTextBox->Text->Length == 0) {
        MessageBox::Show("There are no results yet. Use the Calculate menu first.", "No results",
                         MessageBoxButtons::OK, MessageBoxIcon::Information);
        return;
    }

    SaveFileDialog^ dialog = gcnew SaveFileDialog();
    dialog->Title = "Choose the result file";
    dialog->Filter = "Text files (*.txt)|*.txt|All files (*.*)|*.*";
    dialog->DefaultExt = "txt";
    dialog->FileName = "Results.txt";
    dialog->InitialDirectory = Environment::GetFolderPath(Environment::SpecialFolder::MyDocuments);

    if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
        try {
            File::WriteAllText(dialog->FileName, resultsTextBox->Text);
            showStatus("Results saved to " + dialog->FileName);
        } catch (Exception^ error) {
            MessageBox::Show("Can not save the file:\n" + error->Message, "Error",
                             MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }
}

// Gives the text of the data box to the normal C++ code (Results.cpp)
// and shows the result text in the results box.
void MainForm::calculate(bool useMedian) {
    // String^ (.NET text) -> std::string (C++ text)
    std::string data = msclr::interop::marshal_as<std::string>(dataTextBox->Text);

    try {
        std::vector<Student> students = readStudentsFromText(data);
        std::string results = makeResultsText(students, useMedian);

        // std::string -> String^
        resultsTextBox->Text = fixLineEnds(msclr::interop::marshal_as<String^>(results));

        if (useMedian) {
            showStatus("Final grades calculated with the median of the homework.");
        } else {
            showStatus("Final grades calculated with the average of the homework.");
        }
    } catch (const std::exception& error) {
        // the SD1 code throws normal C++ exceptions when the data is wrong
        resultsTextBox->Clear();
        MessageBox::Show(msclr::interop::marshal_as<String^>(std::string(error.what())), "Wrong data",
                         MessageBoxButtons::OK, MessageBoxIcon::Warning);
    }
}

void MainForm::averageMenuItem_Click(Object^ sender, EventArgs^ e) {
    calculate(false);
}

void MainForm::medianMenuItem_Click(Object^ sender, EventArgs^ e) {
    calculate(true);
}

void MainForm::aboutMenuItem_Click(Object^ sender, EventArgs^ e) {
    MessageBox::Show(
        "Student Grades\n"
        "Version 1.0\n\n"
        "Author: John Michael\n"
        "Organization: VVK\n\n"
        "The program reads students and their marks (homework marks and the exam mark),\n"
        "then calculates the final grade:\n"
        "Final = 0.4 * homework (average or median) + 0.6 * exam\n"
        "A student with a final grade below 5 has failed.\n\n"
        "This is the window (GUI) version of SD1 v1.0.",
        "About Student Grades", MessageBoxButtons::OK, MessageBoxIcon::Information);
}

void MainForm::exitMenuItem_Click(Object^ sender, EventArgs^ e) {
    this->Close();
}

// Runs when the window is closing (Exit menu or the X button).
void MainForm::MainForm_FormClosing(Object^ sender, FormClosingEventArgs^ e) {
    System::Windows::Forms::DialogResult answer = MessageBox::Show(
        "Do you really want to close the program?", "Exit",
        MessageBoxButtons::YesNo, MessageBoxIcon::Question);

    if (answer == System::Windows::Forms::DialogResult::No) {
        e->Cancel = true;
    }
}

}
