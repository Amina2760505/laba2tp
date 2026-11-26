#include "Student.h"
#include <cstring>

void Student::copyString(char*& dest, const char* src) {
    delete[] dest;
    if (src) {
        dest = new char[strlen(src) + 1];
        strcpy(dest, src);
    } else {
        dest = new char[1]; dest[0] = '\0';
    }
}

void Student::calculateAverage() {
    if (subjectsCount == 0) { averageGrade = 0; return; }
    int sum = 0;
    for (int i = 0; i < subjectsCount; i++) sum += grades[i];
    averageGrade = (double)sum / subjectsCount;
}

Student::Student() : fio(nullptr), groupNumber(0), subjects(nullptr), grades(nullptr), subjectsCount(0), averageGrade(0) {
    copyString(fio, "");
}

Student::Student(const char* f, int g, int count) : fio(nullptr), groupNumber(g), subjectsCount(count), averageGrade(0) {
    copyString(fio, f);
    subjects = new char*[count];
    grades = new int[count];
    for (int i = 0; i < count; i++) {
        subjects[i] = nullptr;
        copyString(subjects[i], "");
        grades[i] = 0;
    }
}

Student::Student(const Student& other) : fio(nullptr), groupNumber(other.groupNumber), subjectsCount(other.subjectsCount), averageGrade(other.averageGrade) {
    copyString(fio, other.fio);
    subjects = new char*[subjectsCount];
    grades = new int[subjectsCount];
    for (int i = 0; i < subjectsCount; i++) {
        subjects[i] = nullptr;
        copyString(subjects[i], other.subjects[i]);
        grades[i] = other.grades[i];
    }
}

Student& Student::operator=(const Student& other) {
    if (this != &other) {
        for (int i = 0; i < subjectsCount; i++) delete[] subjects[i];
        delete[] subjects;
        delete[] grades;
        delete[] fio;

        groupNumber = other.groupNumber;
        subjectsCount = other.subjectsCount;
        averageGrade = other.averageGrade;
        copyString(fio, other.fio);
        subjects = new char*[subjectsCount];
        grades = new int[subjectsCount];
        for (int i = 0; i < subjectsCount; i++) {
            subjects[i] = nullptr;
            copyString(subjects[i], other.subjects[i]);
            grades[i] = other.grades[i];
        }
    }
    return *this;
}

Student::~Student() {
    delete[] fio;
    for (int i = 0; i < subjectsCount; i++) delete[] subjects[i];
    delete[] subjects;
    delete[] grades;
}

void Student::setSubject(int index, const char* subject, int grade) {
    if (index >= 0 && index < subjectsCount) {
        copyString(subjects[index], subject);
        grades[index] = grade;
        calculateAverage();
    }
}

bool Student::hasBadGrade() const {
    for (int i = 0; i < subjectsCount; i++) {
        if (grades[i] == 2) return true;
    }
    return false;
}

std::ostream& operator<<(std::ostream& out, const Student& st) {
    out << st.fio << " (Группа: " << st.groupNumber << ", Средний балл: " << st.averageGrade << ")";
    return out;
}

std::istream& operator>>(std::istream& in, Student& st) {
    char buf[200];
    std::cout << "Введите ФИО: ";
    in.getline(buf, 200);
    st.copyString(st.fio, buf);
    std::cout << "Введите номер группы: ";
    in >> st.groupNumber;
    in.ignore();
    
    std::cout << "Введите количество предметов: ";
    in >> st.subjectsCount;
    in.ignore();

    // Очистка старых массивов
    for (int i = 0; i < st.subjectsCount; i++) delete[] st.subjects[i]; // Осторожно: может быть мусор, если subjectsCount не был инициализирован
    delete[] st.subjects;
    delete[] st.grades;

    st.subjects = new char*[st.subjectsCount];
    st.grades = new int[st.subjectsCount];

    for (int i = 0; i < st.subjectsCount; i++) {
        std::cout << "Предмет " << i + 1 << ": ";
        in.getline(buf, 200);
        st.subjects[i] = nullptr;
        st.copyString(st.subjects[i], buf);
        std::cout << "Оценка: ";
        in >> st.grades[i];
        in.ignore();
    }
    st.calculateAverage();
    return in;
}