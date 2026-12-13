# Student Grades 1.0 (GUI for SD1)

GitHub: https://github.com/Barsmiko1/student-grades-gui

Author: **John Michael**, organization: **VVK**

This is task 4 "Enhance your created SD1". It is a window program (GUI) for my
SD1 v1.0 program ([student-grades-cpp](https://github.com/Barsmiko1/student-grades-cpp)),
plus an installer.

The program is written in **C++/CLI with Windows Forms** (.NET Framework 4.8), the same way
as the teacher's example. The `Student` class is copied from SD1 v1.0 without changes,
so the window uses the same C++ code to calculate the grades.

![Student Grades window](docs/screenshot.png)

## Download and install

1. Open the [Releases page](https://github.com/Barsmiko1/student-grades-gui/releases) and download
   **StudentGradesSetup.msi**.
2. Run it and click Next, Next, Install.
3. The program is installed into `C:\Program Files\VVK\John_Michael\StudentGradesGui.exe`.
   It gets a shortcut **Student Grades** in the Start menu and on the desktop.
4. To remove it: Settings > Apps > Student Grades > Uninstall.

Needs Windows 10 or 11 (64 bit). .NET Framework 4.8 is already part of these Windows versions.

Installer details:

| Field | Value |
|---|---|
| Author (creator) | John Michael |
| Manufacturer (organization) | VVK |
| Install folder | `C:\Program Files\VVK\John_Michael` |
| Version | 1.0.0 |

## How to use

The window has a menu at the top:

| Menu | What it does |
|---|---|
| File > Open data file... (Ctrl+O) | Reads students from a file into the left box (OpenFileDialog). The example `Students.txt` is in the program folder. |
| File > Save data as... (Ctrl+S) | Saves the left box into a file (SaveFileDialog). |
| File > Choose result file and save results... (Ctrl+R) | Chooses the result file and writes the results into it (SaveFileDialog). |
| File > Exit | Closes the program (it asks first). |
| Calculate > Final grade with average (F5) | Final grade with the average of the homework. |
| Calculate > Final grade with median (F6) | Final grade with the median of the homework. |
| Help > About the program (F1) | Shows the version, author and organization. |

You can also type the students into the left box by hand. One student per line:

```
Name          Surname        HW1   HW2   HW3   HW4   HW5   Exam
Michael       Johnson          8     9    10     6    10      9
```

The first line (it starts with `Name`) is the title line and it is skipped. The last mark
of a line is the exam mark. If a line is wrong, the program tells the line number.

Final grade = 0.4 * homework (average or median) + 0.6 * exam.
A student with a final grade below 5 has failed.

SD1 does not use encryption, so there is no key input in the menu.

## Files

| File | What is inside |
|---|---|
| `StudentGradesGui/Student.h`, `Student.cpp` | The Student class from SD1 v1.0 |
| `StudentGradesGui/Results.h`, `Results.cpp` | Reads students from text and makes the results table |
| `StudentGradesGui/MainForm.h`, `MainForm.cpp` | The window: menu, text boxes, dialogs |
| `StudentGradesGui/main.cpp` | Starts the window |
| `StudentGradesGui/app.rc`, `app.ico` | Icon and version information (company VVK) |
| `Installer/Package.wxs` | The installer (WiX Toolset 5) |
| `build-installer.ps1` | Builds the program and the installer |
| `.github/workflows/build.yml` | GitHub builds and tests the installer and puts it on the Releases page |

## How to build it yourself (Windows)

You need:

- Visual Studio 2022 with **Desktop development with C++** and the component
  **C++/CLI support for v143 build tools**
- **.NET Framework 4.8 targeting pack**
- **.NET SDK** (for the WiX installer project; WiX is downloaded from NuGet automatically)

Then:

- To run the program: open `StudentGradesGui.sln` in Visual Studio, choose `Release` / `x64`
  and press F5.
- To make the installer: in PowerShell in this folder run `.\build-installer.ps1`.
  The installer is written to `output\StudentGradesSetup.msi`.

## Documentation I used

- C++/CLI and `/clr`: https://learn.microsoft.com/en-us/cpp/dotnet/dotnet-programming-with-cpp-cli-visual-cpp
- `marshal_as` (String^ and std::string): https://learn.microsoft.com/en-us/cpp/dotnet/overview-of-marshaling-in-cpp
- C++ exceptions in C++/CLI: https://learn.microsoft.com/en-us/cpp/dotnet/basic-concepts-in-using-managed-exceptions
- OpenFileDialog: https://learn.microsoft.com/en-us/dotnet/api/system.windows.forms.openfiledialog
- SaveFileDialog: https://learn.microsoft.com/en-us/dotnet/api/system.windows.forms.savefiledialog
- TextBox: https://learn.microsoft.com/en-us/dotnet/api/system.windows.forms.textbox
- Visual C++ files next to the program: https://learn.microsoft.com/en-us/cpp/windows/determining-which-dlls-to-redistribute
- .NET Framework version in the registry: https://learn.microsoft.com/en-us/dotnet/framework/install/how-to-determine-which-versions-are-installed
- WiX Toolset: https://docs.firegiant.com/wix/
