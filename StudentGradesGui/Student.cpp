#include "Student.h"

#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <stdexcept>

Student::Student() {
    exam = 0;
    finalGrade = 0;
}

Student::Student(std::string newName, std::string newSurname) {
    name = newName;
    surname = newSurname;
    exam = 0;
    finalGrade = 0;
}

Student::Student(const Student& other) {
    name = other.name;
    surname = other.surname;
    homework = other.homework;
    exam = other.exam;
    finalGrade = other.finalGrade;
}

Student& Student::operator=(const Student& other) {
    if (this != &other) {
        name = other.name;
        surname = other.surname;
        homework = other.homework;
        exam = other.exam;
        finalGrade = other.finalGrade;
    }
    return *this;
}

Student::~Student() {
    homework.clear();
}

std::string Student::getName() const {
    return name;
}

std::string Student::getSurname() const {
    return surname;
}

double Student::getFinalGrade() const {
    return finalGrade;
}

void Student::generateRandomMarks(int homeworkCount) {
    homework.clear();
    for (int i = 0; i < homeworkCount; i++) {
        homework.push_back(rand() % 10 + 1);
    }
    exam = rand() % 10 + 1;
}

double Student::average() const {
    double sum = 0;
    for (int mark : homework) {
        sum = sum + mark;
    }
    return sum / homework.size();
}

double Student::median() const {
    std::vector<int> sorted = homework;
    std::sort(sorted.begin(), sorted.end());

    int size = sorted.size();
    int middle = size / 2;

    if (size % 2 == 0) {
        return (sorted[middle - 1] + sorted[middle]) / 2.0;
    }
    return sorted[middle];
}

void Student::calculateFinalGrade(bool useMedian) {
    double homeworkResult;
    if (useMedian) {
        homeworkResult = median();
    } else {
        homeworkResult = average();
    }
    finalGrade = 0.4 * homeworkResult + 0.6 * exam;
}

std::istream& operator>>(std::istream& in, Student& student) {
    in >> student.name >> student.surname;

    student.homework.clear();
    int mark;
    while (in >> mark) {
        if (mark < 0 || mark > 10) {
            throw std::out_of_range("a mark must be from 0 to 10");
        }
        student.homework.push_back(mark);
    }

    if (student.homework.size() < 2) {
        throw std::invalid_argument("a student needs at least one homework mark and an exam mark");
    }

    student.exam = student.homework.back();
    student.homework.pop_back();
    return in;
}

std::ostream& operator<<(std::ostream& out, const Student& student) {
    out << std::left << std::setw(15) << student.name
        << std::setw(15) << student.surname
        << std::fixed << std::setprecision(2) << student.finalGrade;
    return out;
}
