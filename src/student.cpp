#include "../include/student.hpp"


Student::Student(int id, std::string name, char studentClass, double grade1, double grade2, double grade3) : 
      id(id),
      name(name),
      studentClass(studentClass),
      grade1(grade1),
      grade2(grade2),
      grade3(grade3){}

void Student::setName(const std::string& name) {
    this->name = name;
}

void Student::setClass(const char studentClass) {
    this->studentClass = studentClass;
}

void Student::setGrade1(const double grade1) {
    this->grade1 = grade1;
}

void Student::setGrade2(const double grade2){
    this->grade2 = grade2;
}

void Student::setGrade3(const double grade3) {
    this->grade3 = grade3;
}

std::string Student::getName() const {
    return this->name;
}

char Student::getClass() const {
    return this->studentClass;
}

int Student::getId() const {
    return this->id;
}


double Student::calculateAverage() const {
    double average = (this->grade1 + this->grade2 + this->grade3) / 3.0;
    return average;
}

std::string Student::getSituation() const {
    double average = calculateAverage();

    if(average >= 7.0) {
        return "Approved";
    } else if (average >= 5.0){
        return "After-School";
    } else {
        return "Failed";
    }
    
}