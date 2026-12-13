#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>
#include <vector>

class Student {
public:
    Student();
    Student(std::string newName, std::string newSurname);
    Student(const Student& other);
    Student& operator=(const Student& other);
    ~Student();

    std::string getName() const;
    std::string getSurname() const;
    double getFinalGrade() const;

    void generateRandomMarks(int homeworkCount);
    void calculateFinalGrade(bool useMedian);

    friend std::istream& operator>>(std::istream& in, Student& student);
    friend std::ostream& operator<<(std::ostream& out, const Student& student);

private:
    std::string name;
    std::string surname;
    std::vector<int> homework;
    int exam;
    double finalGrade;

    double average() const;
    double median() const;
};

#endif
