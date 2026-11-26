#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>

class Student {
private:
    char* fio;
    int groupNumber;
    char** subjects; // массив названий предметов
    int* grades;     // массив оценок
    int subjectsCount;
    double averageGrade;

    void copyString(char*& dest, const char* src);
    void calculateAverage();

public:
    Student();
    Student(const char* f, int g, int count);
    Student(const Student& other);
    Student& operator=(const Student& other);
    ~Student();

    void setSubject(int index, const char* subject, int grade);
    int getGroupNumber() const { return groupNumber; }
    double getAverageGrade() const { return averageGrade; }
    bool hasBadGrade() const;
    const char* getFio() const { return fio; }

    // Перегрузка операторов ввода/вывода (дружественные функции)
    friend std::ostream& operator<<(std::ostream& out, const Student& st);
    friend std::istream& operator>>(std::istream& in, Student& st);
};

#endif