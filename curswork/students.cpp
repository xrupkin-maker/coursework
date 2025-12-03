#include "students.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <limits>
#include <iomanip>

using namespace std;

// === РЕАЛИЗАЦИЯ КЛАССА ProgressManager ===

ProgressManager::ProgressManager() {
    loadStudents();
    loadProgress();
}

void ProgressManager::loadStudents() {
    ifstream file(studentsFile);
    if (!file.is_open()) {
        cout << "Файл " << studentsFile << " не найден." << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string token;
        vector<string> tokens;

        while (getline(ss, token, '|')) {
            tokens.push_back(token);
        }

        if (tokens.size() == 8) {
            try {
                StudentProgress student;
                student.studentId = stoi(tokens[0]);
                student.studentName = tokens[1];
                student.language = tokens[5];
                student.level = tokens[6];
                student.grades.clear();
                student.attendance.clear();
                student.averageGrade = 0.0;
                student.attendanceRate = 0.0;

                studentsProgress.push_back(student);
            }
            catch (const exception& e) {
                cout << "Ошибка чтения студента: " << e.what() << endl;
            }
        }
    }
    file.close();
}

void ProgressManager::loadProgress() {
    ifstream file(progressFile);
    if (!file.is_open()) {
        return; // Файл может не существовать при первом запуске
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string token;
        vector<string> tokens;

        while (getline(ss, token, '|')) {
            tokens.push_back(token);
        }

        if (tokens.size() >= 3) {
            try {
                int studentId = stoi(tokens[0]);
                StudentProgress* student = findStudentById(studentId);
                if (student) {
                    if (tokens[1] == "GRADE") {
                        student->grades.push_back(stoi(tokens[2]));
                    }
                    else if (tokens[1] == "ATTENDANCE") {
                        student->attendance.push_back(tokens[2] + "|" + tokens[3]);
                    }
                }
            }
            catch (const exception& e) {
                cout << "Ошибка чтения прогресса: " << e.what() << endl;
            }
        }
    }
    file.close();

    // Пересчитываем средние значения
    for (auto& student : studentsProgress) {
        if (!student.grades.empty()) {
            double sum = 0;
            for (int grade : student.grades) {
                sum += grade;
            }
            student.averageGrade = sum / student.grades.size();
        }

        if (!student.attendance.empty()) {
            int presentCount = 0;
            for (const auto& att : student.attendance) {
                if (att.find("ПРИСУТСТВОВАЛ") != string::npos) {
                    presentCount++;
                }
            }
            student.attendanceRate = (static_cast<double>(presentCount) / student.attendance.size()) * 100;
        }
    }
}

void ProgressManager::saveProgress() {
    ofstream file(progressFile);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла прогресса для записи!" << endl;
        return;
    }

    for (const auto& student : studentsProgress) {
        for (int grade : student.grades) {
            file << student.studentId << "|GRADE|" << grade << endl;
        }
        for (const auto& att : student.attendance) {
            file << student.studentId << "|ATTENDANCE|" << att << endl;
        }
    }
    file.close();
}

StudentProgress* ProgressManager::findStudentById(int id) {
    for (auto& student : studentsProgress) {
        if (student.studentId == id) {
            return &student;
        }
    }
    return nullptr;
}

void ProgressManager::addGrade(int studentId, int grade) {
    StudentProgress* student = findStudentById(studentId);
    if (student) {
        if (grade >= 1 && grade <= 10) {
            student->grades.push_back(grade);

            // Пересчитываем средний балл
            double sum = 0;
            for (int g : student->grades) {
                sum += g;
            }
            student->averageGrade = sum / student->grades.size();

            saveProgress();
            cout << "Оценка " << grade << " выставлена студенту " << student->studentName << endl;
        }
        else {
            cout << "Ошибка: оценка должна быть от 1 до 10!" << endl;
        }
    }
    else {
        cout << "Студент с ID " << studentId << " не найден!" << endl;
    }
}

void ProgressManager::markAttendance(int studentId, const string& date, bool attended) {
    StudentProgress* student = findStudentById(studentId);
    if (student) {
        string attendanceRecord = date + "|" + (attended ? "ПРИСУТСТВОВАЛ" : "ОТСУТСТВОВАЛ");
        student->attendance.push_back(attendanceRecord);

        // Пересчитываем процент посещаемости
        int presentCount = 0;
        for (const auto& att : student->attendance) {
            if (att.find("ПРИСУТСТВОВАЛ") != string::npos) {
                presentCount++;
            }
        }
        student->attendanceRate = (static_cast<double>(presentCount) / student->attendance.size()) * 100;

        saveProgress();
        cout << "Посещаемость отмечена для студента " << student->studentName << endl;
    }
    else {
        cout << "Студент с ID " << studentId << " не найден!" << endl;
    }
}

void ProgressManager::viewStudentProgress(int studentId) {
    StudentProgress* student = findStudentById(studentId);
    if (student) {
        cout << "\n=== УСПЕВАЕМОСТЬ СТУДЕНТА ===" << endl;
        cout << "ID: " << student->studentId << endl;
        cout << "Имя: " << student->studentName << endl;
        cout << "Язык: " << student->language << endl;
        cout << "Уровень: " << student->level << endl;

        cout << "\nОЦЕНКИ: ";
        if (student->grades.empty()) {
            cout << "нет оценок";
        }
        else {
            for (int grade : student->grades) {
                cout << grade << " ";
            }
        }
        cout << "\nСредний балл: " << fixed << setprecision(1) << student->averageGrade << endl;

        cout << "\nПОСЕЩАЕМОСТЬ:" << endl;
        if (student->attendance.empty()) {
            cout << "нет данных о посещаемости";
        }
        else {
            for (const auto& att : student->attendance) {
                cout << "  " << att << endl;
            }
        }
        cout << "Процент посещаемости: " << fixed << setprecision(1) << student->attendanceRate << "%" << endl;
        cout << "=============================" << endl;
    }
    else {
        cout << "Студент с ID " << studentId << " не найден!" << endl;
    }
}

void ProgressManager::viewAllStudents() {
    if (studentsProgress.empty()) {
        cout << "Нет студентов для отображения." << endl;
        return;
    }

    cout << "\n=== ВСЕ СТУДЕНТЫ ===" << endl;
    for (const auto& student : studentsProgress) {
        cout << "ID: " << student.studentId << " | " << student.studentName;
        cout << " | " << student.language << " (" << student.level << ")";
        cout << " | Средний балл: " << fixed << setprecision(1) << student.averageGrade;
        cout << " | Посещаемость: " << student.attendanceRate << "%" << endl;
    }
}

// === РЕАЛИЗАЦИЯ КЛАССА TeacherOperations ===

TeacherOperations::TeacherOperations() : progressManager(*(new ProgressManager())) {}

TeacherOperations::TeacherOperations(ProgressManager& manager) : progressManager(manager) {}

void TeacherOperations::addGrade() {
    progressManager.viewAllStudents();

    int studentId, grade;
    cout << "\n=== ВЫСТАВЛЕНИЕ ОЦЕНКИ ===" << endl;
    cout << "Введите ID студента: ";
    cin >> studentId;

    if (cin.fail()) {
        cout << "Ошибка! Введите корректный ID." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "Введите оценку (1-10): ";
    cin >> grade;

    if (cin.fail()) {
        cout << "Ошибка! Введите корректную оценку." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    progressManager.addGrade(studentId, grade);
}

void TeacherOperations::markAttendance() {
    progressManager.viewAllStudents();

    int studentId;
    string date;
    char attendedChar;

    cout << "\n=== ОТМЕТКА ПОСЕЩАЕМОСТИ ===" << endl;
    cout << "Введите ID студента: ";
    cin >> studentId;

    if (cin.fail()) {
        cout << "Ошибка! Введите корректный ID." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "Введите дату (например, 15.12.2024): ";
    cin.ignore();
    getline(cin, date);

    cout << "Присутствовал на занятии? (y/n): ";
    cin >> attendedChar;

    bool attended = (attendedChar == 'y' || attendedChar == 'Y');
    progressManager.markAttendance(studentId, date, attended);
}

void TeacherOperations::viewStudentProgress() {
    progressManager.viewAllStudents();

    int studentId;
    cout << "\n=== ПРОСМОТР УСПЕВАЕМОСТИ ===" << endl;
    cout << "Введите ID студента: ";
    cin >> studentId;

    if (cin.fail()) {
        cout << "Ошибка! Введите корректный ID." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    progressManager.viewStudentProgress(studentId);
}