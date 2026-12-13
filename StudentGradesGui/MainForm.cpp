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

}
