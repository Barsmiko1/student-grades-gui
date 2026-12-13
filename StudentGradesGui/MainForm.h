#pragma once

namespace StudentGradesGui {

    using namespace System;
    using namespace System::Windows::Forms;

    // MainForm is the main window of the program.
    // Left side: the student data (read from a file or typed by hand).
    // Right side: the results (final grades, passed or failed).
    // The menu at the top does everything: open, save, calculate, about and exit.
    public ref class MainForm : public Form {
    public:
        MainForm();

        // opens a data file and shows it in the data box
        void openDataFile(String^ fileName);

    private:
        TextBox^ dataTextBox;
        TextBox^ resultsTextBox;
        ToolStripStatusLabel^ statusLabel;

        // methods that build the window
        void createTextBoxes();
        void createStatusBar();
        void createMenu();

        // small helper methods
        void showStatus(String^ message);
        String^ fixLineEnds(String^ text);
        void calculate(bool useMedian);

        // what happens when a menu item is clicked
        void openMenuItem_Click(Object^ sender, EventArgs^ e);
        void saveDataMenuItem_Click(Object^ sender, EventArgs^ e);
        void saveResultsMenuItem_Click(Object^ sender, EventArgs^ e);
        void exitMenuItem_Click(Object^ sender, EventArgs^ e);
        void averageMenuItem_Click(Object^ sender, EventArgs^ e);
        void medianMenuItem_Click(Object^ sender, EventArgs^ e);
        void aboutMenuItem_Click(Object^ sender, EventArgs^ e);
        void MainForm_FormClosing(Object^ sender, FormClosingEventArgs^ e);
    };
}
