#include <iostream>
#include "../include/manager.hpp"
#include "../include/menuOptions.hpp"
#include <limits>

void printMenu() {
    std::cout << "\n========================================\n";
    std::cout << "        SCHOOL MANAGEMENT SYSTEM        \n";
    std::cout << "========================================\n";
    std::cout << " 1. Register Student\n";
    std::cout << " 2. Input Grades\n";
    std::cout << " 3. Show Student Details\n";
    std::cout << " 4. List All Students\n";
    std::cout << " 5. Calculate Class Average\n";
    std::cout << " 6. List Approved Students (>= 7.0)\n";
    std::cout << " 7. List Students in Recovery (5.0 - 6.9)\n";
    std::cout << " 8. List Failed Students (< 5.0)\n";
    std::cout << " 9. Exit\n";
    std::cout << "========================================\n";
    std::cout << "Please, choose an option: ";
}

int main () {

    Manager m;
    do {
        int option;

        printMenu();
        if (!(std::cin >> option)) {
            std::cout << "Invalid input. Please enter a number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        switch (option) {
            case 1:
                createStudent(m);
                enterToContinue();
                break;
            case 2:
                inputGrade(m);
                enterToContinue();
                break;
            case 3:
                displayOneStudent(m);
                enterToContinue();
                break;
            case 4:
                displayAllStudents(m);
                enterToContinue();
                break;
            case 5:
                calculateClassAverage(m);
                enterToContinue();
                break;
            case 6:
                displayApprovedStudents(m);
                enterToContinue();
                break;
            case 7:
                displayAfterSchoolStudents(m);
                enterToContinue();
                break;
            case 8:
                displayFailedStudents(m);
                enterToContinue();
                break;
            case 9:
                std::cout << "Shutdowning..." << std::endl;
                return 0;
            default:
                std::cout << "Please, choose a valid option." << std::endl;
                enterToContinue();
                break;
        }
    } while(true);

    return 0;
}