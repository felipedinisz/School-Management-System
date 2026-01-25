#include <iostream>
#include "../include/manager.hpp"
#include <cctype>
#include <string>
#include <vector>

bool readInt(int& value) {
    std::string line;
    std::getline(std::cin, line);

    try {
        size_t pos;
        value = std::stoi(line, &pos);
        return pos == line.size();
    } catch (...) {
        return false;
    }
}

bool readDouble(double& value) {
    std::string line;
    std::getline(std::cin, line);

    try {
        size_t pos;
        value = std::stod(line, &pos);
        return pos == line.size();
    } catch (...) {
        return false;
    }
}

char readClassChar(const std::string& validOptions) {
    std::string input;

    while (true) {
        std::getline(std::cin, input);

        if (input.size() == 1 && std::isalpha(input[0])) {
            char choice = std::toupper(input[0]);

            if (validOptions.find(choice) != std::string::npos) {
                return choice;
            }

            std::cout << "Class '" << choice << "' does not exist.\n";
            std::cout << "Available classes are [" << validOptions << "]. Try again: ";
            continue;
        }

        if (input.empty()) {
            std::cout << "Input cannot be empty. Try again: ";
        } else {
            std::cout << "Invalid input. Please enter a single letter: ";
        }
    }
}

Student* verifyStudentExists(Manager& m) {
    std::cout << "Type the student id: ";

    int id;
    if (!readInt(id)) {
        std::cout << "Invalid ID format.\n";
        return nullptr;
    }

    Student* s = m.findStudentById(id);
    if (!s) {
        std::cout << "Couldn't find a student associated with that id.\n";
    }

    return s;
}

bool verifyStudentVectorIsEmpty(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "There's not any student yet.\n";
        return true;
    }
    return false;
}

void displayStudentMessage(const Student& s) {
    std::cout << "\n";
    std::cout << "=========================\n";
    std::cout << "Name: " << s.getName() << "\n";
    std::cout << "Id: " << s.getId() << "\n";
    std::cout << "Group: " << s.getClass() << "\n";
    std::cout << "Situation: " << s.getSituation() << "\n";
    std::cout << "=========================\n\n";
}

void displayAllStudents(const Manager& m) {
    const auto& students = m.returnAllStudents();
    if (verifyStudentVectorIsEmpty(students)) return;

    for (const Student& s : students) {
        displayStudentMessage(s);
    }
}

void displayApprovedStudents(const Manager& m) {
    const auto& students = m.returnApproved();
    if (verifyStudentVectorIsEmpty(students)) return;

    for (const Student& s : students) {
        displayStudentMessage(s);
    }
}

void displayAfterSchoolStudents(const Manager& m) {
    const auto& students = m.returnAfterSchool();
    if (verifyStudentVectorIsEmpty(students)) return;

    for (const Student& s : students) {
        displayStudentMessage(s);
    }
}

void displayFailedStudents(const Manager& m) {
    const auto& students = m.returnFailed();
    if (verifyStudentVectorIsEmpty(students)) return;

    for (const Student& s : students) {
        displayStudentMessage(s);
    }
}

void displayClassmates(const Manager& m, char classId) {
    const auto& classmates = m.returnClassmates(classId);
    if (verifyStudentVectorIsEmpty(classmates)) return;

    for (const Student& s : classmates) {
        displayStudentMessage(s);
    }
}

void createStudent(Manager& m) {
    std::cout << "Type the student name: ";
    std::string name;
    std::getline(std::cin, name);

    std::cout << "Type the student class (A, B or C): ";
    char classId = readClassChar("ABC");

    m.addStudent(name, classId);

    const auto& students = m.returnAllStudents();
    if (!students.empty()) {
        const Student& s = students.back();
        std::cout << "Student with id " << s.getId()
                  << " created successfully!\n";
    }
}

void displayOneStudent(Manager& m) {
    Student* s = verifyStudentExists(m);
    if (!s) return;

    displayStudentMessage(*s);
}

void enterToContinue() {
    std::cout << "Press enter to continue...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

void changeGrade(Student* s, int whichGrade) {
    double grade;

    while (true) {
        std::cout << "Please, enter the grade (0.0 - 10.0): ";

        if (!readDouble(grade) || grade < 0.0 || grade > 10.0) {
            std::cout << "Invalid value! Try again.\n";
            continue;
        }
        break;
    }

    switch (whichGrade) {
        case 1: s->setGrade1(grade); break;
        case 2: s->setGrade2(grade); break;
        case 3: s->setGrade3(grade); break;
        default:
            std::cout << "Invalid grade index.\n";
            return;
    }

    std::cout << "Grade updated successfully!\n";
}

void inputGrade(Manager& m) {
    Student* s = verifyStudentExists(m);
    if (!s) return;

    std::cout << "Which grade to modify? (1, 2 or 3): ";

    int whichGrade;
    if (!readInt(whichGrade) || whichGrade < 1 || whichGrade > 3) {
        std::cout << "Invalid option.\n";
        return;
    }

    changeGrade(s, whichGrade);
}


void calculateClassAverage(const Manager& m) {
    std::cout << "Type the student class (A, B or C): ";
    char classId = readClassChar("ABC");

    double average = m.returnClassAverage(classId);
    std::cout << "The average of class " << classId
              << " is " << average << '\n';
}