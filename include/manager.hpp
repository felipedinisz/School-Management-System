#ifndef MANAGER_HPP
#define MANAGER_HPP

#include "student.hpp"
#include <string>
#include <vector>


class Manager{
    private:
        std::vector<Student> students;
        int nextId = 1001;
    public: 
        void addStudent(const std::string& name, const char studentClass);
        const Student* findStudentById(int id) const;
        Student* findStudentById(int id);
        void deleteStudent(int id);
        const std::vector<Student>& returnAllStudents() const;
        std::vector<Student> returnApproved() const;
        std::vector<Student> returnAfterSchool() const;
        std::vector<Student> returnFailed() const ;
        double returnClassAverage(const char ClassId) const;
        std::vector<Student> returnClassmates(const char ClassId) const;

};

#endif