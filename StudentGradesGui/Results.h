#ifndef RESULTS_H
#define RESULTS_H

#include <string>
#include <vector>

#include "Student.h"

// These functions do not know anything about the window.
// The window gives them plain text and gets plain text back,
// so the grade logic stays the same normal C++ code as in SD1.

// Reads students from text. Every line is: name surname homework marks... exam
std::vector<Student> readStudentsFromText(const std::string& text);

// Puts students in order by name and then by surname (the same as in SD1).
bool compareByName(const Student& a, const Student& b);

// Calculates the final grades and makes the text for the results box.
std::string makeResultsText(std::vector<Student>& students, bool useMedian);

#endif
