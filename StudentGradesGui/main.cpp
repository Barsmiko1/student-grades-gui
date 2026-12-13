#include "MainForm.h"

using namespace System;
using namespace System::Windows::Forms;

// The program starts here.
// If a file name is given (for example: StudentGradesGui.exe Students.txt),
// the file is opened at the start.
[STAThread]
int main(array<String^>^ args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    StudentGradesGui::MainForm^ form = gcnew StudentGradesGui::MainForm();
    if (args->Length > 0) {
        form->openDataFile(args[0]);
    }

    Application::Run(form);
    return 0;
}
