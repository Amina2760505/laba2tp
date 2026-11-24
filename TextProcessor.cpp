#include "TextProcessor.h"
#include <fstream>
#include <iostream>
#include <cstring>

using namespace std;

void TextProcessor::processFile(const char* inputFile, const char* outputFile) {
    ifstream in(inputFile);
    if (!in) {
        throw "Ошибка открытия исходного файла!";
    }
    
    ofstream out(outputFile);
    if (!out) {
        throw "Ошибка создания выходного файла!";
    }

    char line[1024];
    bool found = false;

    while (in.getline(line, 1024)) {
        // Проверяем, есть ли в строке двузначное число
        int len = strlen(line);
        bool hasTwoDigit = false;

        for (int i = 0; i < len; i++) {
            if (isdigit(line[i])) {
                // Считаем длину числа
                int start = i;
                while (i < len && isdigit(line[i])) i++;
                int numLen = i - start;
                
                // Если длина ровно 2 — это двузначное число
                if (numLen == 2) {
                    hasTwoDigit = true;
                    break;
                }
                i--; // возвращаемся на символ перед концом числа
            }
        }

        if (hasTwoDigit) {
            out << line << "\n";
            cout << "Найдено: " << line << "\n";
            found = true;
        }
    }

    if (!found) {
        cout << "Строк с двузначными числами не найдено.\n";
    }

    in.close();
    out.close();
    cout << "Результат сохранен в " << outputFile << "\n";
}