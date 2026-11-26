#include <iostream>
#include <fstream>
#include "Student.h"
#include "TextProcessor.h"

using namespace std;

void sortStudents(Student* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].getAverageGrade() > arr[j + 1].getAverageGrade()) {
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    int choice;

    do {
        cout << "\n=== МЕНЮ ===" << endl;
        cout << "1. Ввести студентов (Задание 1)" << endl;
        cout << "2. Обработать файл с числами (Задание 2)" << endl;
        cout << "0. Выход" << endl;
        cout << "Выбор: ";
        
        if (!(cin >> choice)) {
            cin.clear(); cin.ignore(10000, '\n'); continue;
        }
        cin.ignore(10000, '\n');

        try {
            if (choice == 1) {
                int n;
                cout << "Сколько студентов ввести? ";
                cin >> n;
                cin.ignore(10000, '\n');

                Student* students = new Student[n];
                for (int i = 0; i < n; i++) {
                    cout << "\n--- Студент " << i + 1 << " ---\n";
                    cin >> students[i];
                }

                sortStudents(students, n);

                cout << "\n=== Студенты (отсортированы по среднему баллу) ===\n";
                for (int i = 0; i < n; i++) {
                    cout << students[i] << endl;
                }

                cout << "\n=== Студенты с оценкой 2 ===\n";
                bool found = false;
                for (int i = 0; i < n; i++) {
                    if (students[i].hasBadGrade()) {
                        cout << "ФИО: " << students[i].getFio() 
                             << " | Группа: " << students[i].getGroupNumber() << endl;
                        found = true;
                    }
                }
                if (!found) cout << "Таких студентов нет.\n";

                delete[] students;
            }
            else if (choice == 2) {
                // Создадим тестовый файл, если его нет
                ofstream testFile("input.txt");
                testFile << "Это строка без чисел.\n";
                testFile << "Тут есть 12 и 345.\n";
                testFile << "Однозначное 5 и трехзначное 100.\n";
                testFile << "Снова двузначное 99 в тексте.\n";
                testFile.close();
                cout << "Создан тестовый файл input.txt\n";

                TextProcessor::processFile("input.txt", "output.txt");
            }
        }
        catch (const char* msg) {
            cout << "ОШИБКА: " << msg << endl;
        }

    } while (choice != 0);

    return 0;
}