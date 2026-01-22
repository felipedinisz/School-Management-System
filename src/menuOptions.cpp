#include <iostream>
#include "../include/manager.hpp"
#include <limits>
#include <cctype>

char readClassChar(const std::string& validOptions) {
    std::string input;
    
    while (true) {
        std::getline(std::cin, input);

        if (input.length() == 1 && std::isalpha(input[0])) {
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

    if (!(std::cin >> id)) {
        std::cout << "Invalid ID format.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return nullptr; 
    }
    Student* s = m.findStudentById(id);

    if(s == nullptr) {
        std::cout << "Couldn't find a student associated with that id." << std::endl;
        return nullptr;
    }

    return s;
}

bool verifyStudentVectorIsEmpty(const std::vector<Student>& s) {
        if(s.empty()) {
            std::cout << "There's not any student yet." << std::endl;
            return true;
        }

    return false;
}

void displayStudentMessage(const Student& s) {
std::cout << "                         \n";
    std::cout << "=========================\n";
    std::cout << "Name: " << s.getName() << "\n"; 
    std::cout << "Id: " << s.getId() << "\n";
    std::cout << "Group: " << s.getClass() << "\n";
    std::cout << "Situation: " << s.getSituation() << "\n";
    std::cout << "=========================\n";
    std::cout << "                         " << std::endl;
}

void displayAllStudents(const Manager& m) {
        const std::vector<Student>& students = m.returnAllStudents();

        if(verifyStudentVectorIsEmpty(students)) return;
            for (const Student& s : students) {
                displayStudentMessage(s);
            }
        



}

void displayApprovedStudents(const Manager& m) {
        const std::vector<Student>& students = m.returnApproved();

        if(verifyStudentVectorIsEmpty(students)) return;
            for (const Student& s : students) {
                displayStudentMessage(s);
            }
        


}

void displayAfterSchoolStudents(const Manager& m) {

        const std::vector<Student>& students = m.returnAfterSchool();
        if(verifyStudentVectorIsEmpty(students)) return;
            for (const Student& s : students) {
                displayStudentMessage(s);
            }
        

}

void displayFailedStudents(const Manager& m) {
        const std::vector<Student>& students = m.returnFailed();
        if(verifyStudentVectorIsEmpty(students)) return;
            for (const Student& s : students) {
                displayStudentMessage(s);
            }
        

}

void displayClassmates(const Manager& m, char classId) {
        const std::vector<Student>& classmates = m.returnClassmates(classId);
        if(verifyStudentVectorIsEmpty(classmates)) return;
            for (const Student& s : classmates) {
                displayStudentMessage(s);
           }
        

}

void createStudent(Manager& m) {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Type the student name: ";
    std::string name;
    std::getline(std::cin, name);

    std::cout << "Type the student class (A, B or C): ";
    char classId = readClassChar("ABC");
    

    m.addStudent(name, classId);
    if(!m.returnAllStudents().empty()) {
        const Student& s = m.returnAllStudents().back();
        std::cout << "Student with id " << s.getId() << " created successfully!\n";
    }
}

void displayOneStudent(Manager& m) {
    Student* s = verifyStudentExists(m);
    if(s == nullptr) return;
    displayStudentMessage(*s);
}

void enterToContinue() {
    std::cout << "Press enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void changeGrade(Student* s, const int whichGrade) {
        double grade;
        do {
        std::cout << "Please, enter the grade (0.0 - 10.0): ";
        std::cin >> grade;

        if(grade < 0.0 || grade > 10.0) {
            std::cout << "Invalid value! Try again.\n";
        }
    } while (grade < 0.0 || grade > 10.0);

         switch(whichGrade) {
            case 1:
                s->setGrade1(grade);
                break;
            case 2:
                s->setGrade2(grade);
                break;
            case 3:
                s->setGrade3(grade);
                break;
            default:    
                std::cout << "Invalid grade index. \n";
                return;
        }
        std::cout << "Grade updated successfully!\n";
}

void inputGrade(Manager& m) {
    Student* s = verifyStudentExists(m);
    if(s == nullptr) return;

    int whichGrade;
    std::cout << "which Grade to modify? (1, 2 or 3): " << std::endl;
    std::cin >> whichGrade;

    if(whichGrade > 3 || whichGrade < 1) {
        std::cout << "Invalid option.\n";
        return;
    }

    changeGrade(s, whichGrade);
}

void calculateClassAverage(const Manager& m) {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Type the student class (A, B or C): ";
    char classId = readClassChar("ABC");

    double average = m.returnClassAverage(classId);
    std::cout << "The average of class " << classId << " is " << average << std::endl;
}