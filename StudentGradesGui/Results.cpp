#include "Results.h"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <stdexcept>

// Reads the students from the text of the data box.
// Empty lines are skipped. The title line (it starts with the word "Name") is skipped too.
// If a line is wrong, the error tells the line number so the user can fix it.
std::vector<Student> readStudentsFromText(const std::string& text) {
    std::vector<Student> students;
    std::istringstream textStream(text);
    std::string line;
    int lineNumber = 0;

    while (std::getline(textStream, line)) {
        lineNumber++;

        // take the first word of the line
        std::istringstream wordStream(line);
        std::string firstWord;
        wordStream >> firstWord;

        if (firstWord.empty()) {
            continue; // empty line
        }
        if (firstWord == "Name") {
            continue; // title line like in Students.txt
        }

        std::istringstream lineStream(line);
        Student student;
        try {
            lineStream >> student;
        } catch (const std::exception& e) {
            throw std::runtime_error("Line " + std::to_string(lineNumber) + ": " + e.what());
        }
        students.push_back(student);
    }

    if (students.empty()) {
        throw std::runtime_error("There are no students in the data. Open a file or type the students first.");
    }
    return students;
}

// The same compare function as in SD1 (Input.cpp).
bool compareByName(const Student& a, const Student& b) {
    if (a.getName() == b.getName()) {
        return a.getSurname() < b.getSurname();
    }
    return a.getName() < b.getName();
}
