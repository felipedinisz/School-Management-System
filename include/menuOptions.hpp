#ifndef MENUOPTIONS_HPP
#define MENUOPTIONS_HPP

#include "manager.hpp"
void createStudent(Manager& m);
bool verifyStudentVectorIsEmpty(const std::vector<Student>& s);
Student* verifyStudentExists(Manager& m);
void displayStudentMessage(const Student& s);
void displayAllStudents(const Manager& m);
void displayOneStudent(Manager& m);
void displayApprovedStudents(const Manager& m);
void displayAfterSchoolStudents(const Manager& m);
void displayFailedStudents(const Manager& m);
void displayClassmates(const Manager& m, char classId);
void enterToContinue();
void inputGrade(Manager& m);
void changeGrade(Student* s, const int whichGrade);
char readClassChar(const std::string& validOptions);
void calculateClassAverage(const Manager& m);
bool readInt(int& value);


#endif