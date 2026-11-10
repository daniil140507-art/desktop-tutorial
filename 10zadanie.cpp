#include <iostream>
#include <fstream>
#include <string>
#include <regex>
#include <vector>
#include <iomanip>
#include <windows.h>

using namespace std;

struct Student {
    string fio;
    string birthDate;
    double height;
    double weight;
    double bmi;
    bool isFemale;
};

size_t utf8_length(const string& str) {
    size_t length = 0;
    for (size_t i = 0; i < str.length(); ) {
        unsigned char c = str[i];
        if (c < 0x80) i += 1;
        else if ((c & 0xE0) == 0xC0) i += 2;
        else if ((c & 0xF0) == 0xE0) i += 3;
        else if ((c & 0xF8) == 0xF0) i += 4;
        else i += 1;
        length++;
    }
    return length;
}

string utf8_pad(const string& str, size_t width) {
    size_t len = utf8_length(str);
    if (len >= width) return str;
    return str + string(width - len, ' ');
}

string toSortableDate(const string& dateStr) {
    if (dateStr.length() == 10 && dateStr[2] == '.' && dateStr[5] == '.') {
        return dateStr.substr(6, 4) + dateStr.substr(3, 2) + dateStr.substr(0, 2);
    }
    return dateStr;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    ifstream file("students.txt");
    if (!file.is_open()) {
        cout << "Не удалось открыть файл students.txt" << endl;
        return 1;
    }

    string line;
    bool isHeader = true;
    vector<Student> students;
    regex student_regex(R"(^\s*([^;]+?)\s*;\s*([^;]+?)\s*;\s*(\d+)\s*;\s*(\d+)\s*$)");
    regex female_regex(R"([а-яА-ЯёЁ]+вна\s*$)");

    while (getline(file, line)) {
        if (line.empty()) continue;
        if (isHeader) {
            isHeader = false;
            continue;
        }

        smatch match;
        if (regex_search(line, match, student_regex)) {
            Student s;
            s.fio = match[1].str();
            s.birthDate = match[2].str();
            s.height = stod(match[3].str()) / 100.0;
            s.weight = stod(match[4].str());
            s.bmi = s.weight / (s.height * s.height);
            s.isFemale = regex_search(s.fio, female_regex);
            students.push_back(s);
        }
    }
    file.close();

    cout << "=== 1. Самая молодая студентка-девушка ===" << endl;
    Student youngestFemale;
    bool femaleFound = false;

    for (const auto& s : students) {
        if (s.isFemale) {
            if (!femaleFound || toSortableDate(s.birthDate) > toSortableDate(youngestFemale.birthDate)) {
                youngestFemale = s;
                femaleFound = true;
            }
        }
    }

    if (femaleFound) {
        cout << utf8_pad(youngestFemale.fio, 35)
             << utf8_pad(youngestFemale.birthDate, 16)
             << left << setw(11) << youngestFemale.height * 100
             << setw(10) << youngestFemale.weight << endl;
    } else {
        cout << "Девушки не найдены." << endl;
    }
    cout << string(70, '-') << endl << endl;

    cout << "=== 2. Колонки ФИО и Вес для всех студентов ===" << endl;
    cout << utf8_pad("Фамилия Имя Отчество", 35) << "Вес(кг)" << endl;
    cout << string(45, '-') << endl;
    for (const auto& s : students) {
        cout << utf8_pad(s.fio, 35) << s.weight << endl;
    }
    cout << string(70, '-') << endl << endl;

    cout << "=== 3. Студент с максимальным ИМТ ===" << endl;
    if (!students.empty()) {
        Student maxBmiStudent = students[0];
        for (const auto& s : students) {
            if (s.bmi > maxBmiStudent.bmi) {
                maxBmiStudent = s;
            }
        }
        cout << utf8_pad(maxBmiStudent.fio, 35)
             << utf8_pad(maxBmiStudent.birthDate, 16)
             << left << setw(11) << maxBmiStudent.height * 100
             << setw(10) << maxBmiStudent.weight
             << " : " << fixed << setprecision(2) << maxBmiStudent.bmi << endl;
    } else {
        cout << "Список студентов пуст." << endl;
    }
    cout << string(70, '-') << endl;

    return 0;
}

