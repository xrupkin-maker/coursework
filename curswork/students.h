#ifndef STUDENTS_H
#define STUDENTS_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct StudentProgress {
    int studentId;
    string studentName;
    string language;
    string level;
    vector<int> grades;
    vector<string> attendance;
    double averageGrade;
    double attendanceRate;
};

class ProgressManager {
private:
    vector<StudentProgress> studentsProgress;
    string studentsFile = "students.txt";
    string progressFile = "progress.txt";

    void loadStudents();
    void loadProgress();
    void saveProgress();
    StudentProgress* findStudentById(int id);

public:
    ProgressManager();
    void addGrade(int studentId, int grade);
    void markAttendance(int studentId, const string& date, bool attended);
    void viewStudentProgress(int studentId);
    void viewAllStudents();
};

class TeacherOperations {
private:
    ProgressManager& progressManager;

public:
    TeacherOperations();
    TeacherOperations(ProgressManager& manager);
    void addGrade();
    void markAttendance();
    void viewStudentProgress();
};

#endif