#include "../include/manager.hpp"

void Manager::addStudent(const std::string& name, char studentClass) {
    students.emplace_back(nextId, name, studentClass);
    ++this->nextId;
}

const Student* Manager::findStudentById(int id) const {
    for(const Student& s : students) {
        if(s.getId() == id) {
            return &s;
        }
    }
    return nullptr;
};

Student* Manager::findStudentById(int id) {
    for(Student& s : students) {
        if(s.getId() == id) {
            return &s;
        }
    }
    return nullptr;
};

void Manager::deleteStudent(int id) {
    std::erase_if(students, [id](const Student& s){
        return s.getId() == id;
    });
}

const std::vector<Student>& Manager::returnAllStudents() const {
        return students;
};

std::vector<Student> Manager::returnApproved() const {
    std::vector<Student> approvedStudents;
    for (const Student& s : students) {
        if(s.getSituation() == "Approved") {
            approvedStudents.push_back(s);
        }
    }

    return approvedStudents;
}

std::vector<Student> Manager::returnAfterSchool() const {
    std::vector<Student> afterSchoolStudents;
    for (const Student& s : students) {
        if(s.getSituation() == "After-School") {
            afterSchoolStudents.push_back(s);
        }
    }

    return afterSchoolStudents;
}

std::vector<Student> Manager::returnFailed() const {
    std::vector<Student> failedStudents;
    for (const Student& s : students) {
        if(s.getSituation() == "Failed") {
            failedStudents.push_back(s);
        }
    }
    return failedStudents;
}

double Manager::returnClassAverage(char ClassId) const {

    double sum = 0.0;

    const std::vector<Student> classmates = this->returnClassmates(ClassId);

    for (const Student& s : classmates) {
        sum += s.calculateAverage();
    }

    if(classmates.empty()) {
        return 0.0;
    }
    return sum / classmates.size();
}

std::vector<Student> Manager::returnClassmates(const char ClassId) const {
    std::vector<Student> classmates;
    for(const Student& s : students) {
        if(s.getClass() == ClassId) {
            classmates.push_back(s);
        }
    }

    return classmates;
}
