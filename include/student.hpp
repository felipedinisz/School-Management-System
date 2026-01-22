#ifndef STUDENT_HPP
#define STUDENT_HPP
/*Classe Aluno (privado):

nome, matrícula, classe. nota1, nota2, nota3

Métodos públicos:

Construtor, getters, setters (validar notas 0-10)
calcularMedia(), getSituacao(), exibir()
*/
#include <string>

class Student { 
    private:
        int id;
        std::string name;
        char studentClass;
        double grade1;
        double grade2;
        double grade3;
        

    public:
        Student(int id, std::string name, char studentClass, double grade1=0.0, double grade2=0.0, double grade3=0.0);

        // SETTERS
        void setName(const std::string& name);
        void setClass(const char studentClass);
        void setGrade1(const double grade1);
        void setGrade2(const double grade2);
        void setGrade3(const double grade3);

        // GETTERS
        std::string getName() const;
        int getId() const;
        char getClass() const;
        std::string getSituation() const;
        double calculateAverage() const;


        
};

#endif // STUDENT_HPP