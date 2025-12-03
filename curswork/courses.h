#ifndef COURSE_OPERATIONS_H
#define COURSE_OPERATIONS_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Course {
private:
    int id;
    string courseName;
    int duration; // срок обучения в месяцах
    string language;
    double price;
    string level;

public:
    Course(int courseId, const string& name, int dur, const string& lang, double cost, const string& lvl);

    // Геттеры
    int getId() const { return id; }
    string getCourseName() const { return courseName; }
    int getDuration() const { return duration; }
    string getLanguage() const { return language; }
    double getPrice() const { return price; }
    string getLevel() const { return level; }

    // Сеттеры для редактирования
    void setCourseName(const string& name) { courseName = name; }
    void setDuration(int dur) { duration = dur; }
    void setLanguage(const string& lang) { language = lang; }
    void setPrice(double cost) { price = cost; }
    void setLevel(const string& lvl) { level = lvl; }

    string toFileString() const;
    void display() const;
};

class CourseManager {
private:
    vector<Course> courses;
    string coursesFile = "courses.txt";
    int nextId = 1;

    void loadCourses();
    void saveCourses();

public:
    CourseManager();

    // Основные операции с курсами
    bool addCourse(const string& name, int duration, const string& language, double price, const string& level);
    bool editCourse(int id, const string& name, int duration, const string& language, double price, const string& level);
    bool deleteCourse(int id);
    void viewAllCourses();
    vector<Course> searchCourses(const string& searchTerm);
    void sortCoursesByPrice(bool ascending = true);
    void sortCoursesByDuration(bool ascending = true);
    void sortCoursesByLanguage();
};

class CourseOperations {
private:
    CourseManager& courseManager;

public:
    CourseOperations();
    CourseOperations(CourseManager& manager);

    // Функции для интерфейса
    void addCourse();
    void editCourse();
    void deleteCourse();
    void viewAllCourses();
    void searchCourses();
    void sortCourses();
};

#endif