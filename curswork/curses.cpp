#include "courses.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <limits>
#include <iomanip>

using namespace std;

// РЕАЛИЗАЦИЯ Course

Course::Course(int courseId, const string& name, int dur, const string& lang, double cost, const string& lvl)
    : id(courseId), courseName(name), duration(dur), language(lang), price(cost), level(lvl) {
}

string Course::toFileString() const {
    stringstream ss;
    ss << id << "|" << courseName << "|" << duration << "|" << language << "|"
        << fixed << setprecision(2) << price << "|" << level;
    return ss.str();
}

void Course::display() const {
    cout << "=== Курс #" << id << " ===" << endl;
    cout << "Название: " << courseName << endl;
    cout << "Срок обучения: " << duration << " месяцев" << endl;
    cout << "Язык: " << language << endl;
    cout << "Стоимость: " << fixed << setprecision(2) << price << " руб." << endl;
    cout << "Уровень: " << level << endl;
    cout << "========================" << endl;
}

// РЕАЛИЗАЦИЯ CourseManager

CourseManager::CourseManager() {
    loadCourses();
}

void CourseManager::loadCourses() {
    ifstream file(coursesFile);
    if (!file.is_open()) {
        return;
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;

        while (getline(ss, token, '|')) {
            tokens.push_back(token);
        }

        if (tokens.size() == 6) {
            int id = stoi(tokens[0]);
            Course course(id, tokens[1], stoi(tokens[2]), tokens[3], stod(tokens[4]), tokens[5]);
            courses.push_back(course);

            if (id >= nextId) {
                nextId = id + 1;
            }
        }
    }
    file.close();
}

void CourseManager::saveCourses() {
    ofstream file(coursesFile);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла для записи!" << endl;
        return;
    }

    for (const auto& course : courses) {
        file << course.toFileString() << endl;
    }
    file.close();
}

bool CourseManager::addCourse(const string& name, int duration, const string& language, double price, const string& level) {
    Course newCourse(nextId++, name, duration, language, price, level);
    courses.push_back(newCourse);
    saveCourses();

    cout << "Курс успешно добавлен! ID курса: " << newCourse.getId() << endl;
    return true;
}

bool CourseManager::editCourse(int id, const string& name, int duration, const string& language, double price, const string& level) {
    auto it = find_if(courses.begin(), courses.end(),
        [id](const Course& course) { return course.getId() == id; });

    if (it != courses.end()) {
        it->setCourseName(name);
        it->setDuration(duration);
        it->setLanguage(language);
        it->setPrice(price);
        it->setLevel(level);
        saveCourses();
        cout << "Курс #" << id << " успешно отредактирован!" << endl;
        return true;
    }

    cout << "Курс с ID " << id << " не найден!" << endl;
    return false;
}

bool CourseManager::deleteCourse(int id) {
    auto it = find_if(courses.begin(), courses.end(),
        [id](const Course& course) { return course.getId() == id; });

    if (it != courses.end()) {
        cout << "Курс #" << id << " удален." << endl;
        courses.erase(it);
        saveCourses();
        return true;
    }

    cout << "Курс с ID " << id << " не найден!" << endl;
    return false;
}

void CourseManager::viewAllCourses() {
    if (courses.empty()) {
        cout << "Нет курсов для отображения." << endl;
        return;
    }

    cout << "=== ВСЕ КУРСЫ ===" << endl;
    for (const auto& course : courses) {
        course.display();
    }
}

vector<Course> CourseManager::searchCourses(const string& searchTerm) {
    vector<Course> results;
    string searchLower = searchTerm;
    transform(searchLower.begin(), searchLower.end(), searchLower.begin(), ::tolower);

    for (const auto& course : courses) {
        string nameLower = course.getCourseName();
        string langLower = course.getLanguage();
        string levelLower = course.getLevel();

        transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);
        transform(langLower.begin(), langLower.end(), langLower.begin(), ::tolower);
        transform(levelLower.begin(), levelLower.end(), levelLower.begin(), ::tolower);

        if (nameLower.find(searchLower) != string::npos ||
            langLower.find(searchLower) != string::npos ||
            levelLower.find(searchLower) != string::npos) {
            results.push_back(course);
        }
    }
    return results;
}

void CourseManager::sortCoursesByPrice(bool ascending) {
    if (ascending) {
        sort(courses.begin(), courses.end(),
            [](const Course& a, const Course& b) { return a.getPrice() < b.getPrice(); });
        cout << "Курсы отсортированы по цене (по возрастанию)" << endl;
    }
    else {
        sort(courses.begin(), courses.end(),
            [](const Course& a, const Course& b) { return a.getPrice() > b.getPrice(); });
        cout << "Курсы отсортированы по цене (по убыванию)" << endl;
    }
    saveCourses();
}

void CourseManager::sortCoursesByDuration(bool ascending) {
    if (ascending) {
        sort(courses.begin(), courses.end(),
            [](const Course& a, const Course& b) { return a.getDuration() < b.getDuration(); });
        cout << "Курсы отсортированы по длительности (по возрастанию)" << endl;
    }
    else {
        sort(courses.begin(), courses.end(),
            [](const Course& a, const Course& b) { return a.getDuration() > b.getDuration(); });
        cout << "Курсы отсортированы по длительности (по убыванию)" << endl;
    }
    saveCourses();
}

void CourseManager::sortCoursesByLanguage() {
    sort(courses.begin(), courses.end(),
        [](const Course& a, const Course& b) { return a.getLanguage() < b.getLanguage(); });
    cout << "Курсы отсортированы по языку" << endl;
    saveCourses();
}

// === РЕАЛИЗАЦИЯ КЛАССА CourseOperations ===

CourseOperations::CourseOperations() : courseManager(*(new CourseManager())) {}

CourseOperations::CourseOperations(CourseManager& manager) : courseManager(manager) {}

void CourseOperations::addCourse() {
    string name, language, level;
    int duration;
    double price;

    cout << "\n=== ДОБАВЛЕНИЕ НОВОГО КУРСА ===" << endl;
    cout << "Введите название курса: ";
    cin.ignore();
    getline(cin, name);

    cout << "Введите срок обучения (в месяцах): ";
    cin >> duration;

    if (cin.fail() || duration <= 0) {
        cout << "Ошибка! Введите корректную длительность." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore();
    cout << "Введите изучаемый язык: ";
    getline(cin, language);

    cout << "Введите стоимость курса: ";
    cin >> price;

    if (cin.fail() || price < 0) {
        cout << "Ошибка! Введите корректную стоимость." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore();
    cout << "Введите уровень языка (начальный/средний/продвинутый): ";
    getline(cin, level);

    courseManager.addCourse(name, duration, language, price, level);
}

void CourseOperations::editCourse() {
    int id;
    cout << "\n=== РЕДАКТИРОВАНИЕ КУРСА ===" << endl;
    cout << "Введите ID курса для редактирования: ";
    cin >> id;

    if (cin.fail()) {
        cout << "Ошибка! Введите корректный ID курса." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    string name, language, level;
    int duration;
    double price;

    cin.ignore();
    cout << "Введите новое название курса: ";
    getline(cin, name);

    cout << "Введите новый срок обучения (в месяцах): ";
    cin >> duration;

    if (cin.fail() || duration <= 0) {
        cout << "Ошибка! Введите корректную длительность." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore();
    cout << "Введите новый изучаемый язык: ";
    getline(cin, language);

    cout << "Введите новую стоимость курса: ";
    cin >> price;

    if (cin.fail() || price < 0) {
        cout << "Ошибка! Введите корректную стоимость." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore();
    cout << "Введите новый уровень языка: ";
    getline(cin, level);

    courseManager.editCourse(id, name, duration, language, price, level);
}

void CourseOperations::deleteCourse() {
    int id;
    cout << "\n=== УДАЛЕНИЕ КУРСА ===" << endl;
    cout << "Введите ID курса для удаления: ";
    cin >> id;

    if (cin.fail()) {
        cout << "Ошибка! Введите корректный ID курса." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    courseManager.deleteCourse(id);
}

void CourseOperations::viewAllCourses() {
    cout << "\n=== ПРОСМОТР ВСЕХ КУРСОВ ===" << endl;
    courseManager.viewAllCourses();
}

void CourseOperations::searchCourses() {
    string searchTerm;
    cout << "\n=== ПОИСК КУРСОВ ===" << endl;
    cout << "Введите поисковый запрос (название, язык или уровень): ";
    cin.ignore();
    getline(cin, searchTerm);

    vector<Course> results = courseManager.searchCourses(searchTerm);

    if (results.empty()) {
        cout << "Курсы по запросу '" << searchTerm << "' не найдены." << endl;
    }
    else {
        cout << "=== РЕЗУЛЬТАТЫ ПОИСКА ===" << endl;
        for (const auto& course : results) {
            course.display();
        }
    }
}

void CourseOperations::sortCourses() {
    int choice;
    do {
        cout << "\n=== СОРТИРОВКА КУРСОВ ===" << endl;
        cout << "1. По цене (по возрастанию)" << endl;
        cout << "2. По цене (по убыванию)" << endl;
        cout << "3. По длительности (по возрастанию)" << endl;
        cout << "4. По длительности (по убыванию)" << endl;
        cout << "5. По языку" << endl;
        cout << "6. Выход" << endl;
        cout << "Выберите вариант сортировки: ";
        cin >> choice;
        if (cin.fail()) {
            cout << "Ошибка! Введите число.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        switch (choice) {
        case 1:
            courseManager.sortCoursesByPrice(true);
            break;
        case 2:
            courseManager.sortCoursesByPrice(false);
            break;
        case 3:
            courseManager.sortCoursesByDuration(true);
            break;
        case 4:
            courseManager.sortCoursesByDuration(false);
            break;
        case 5:
            courseManager.sortCoursesByLanguage();
            break;
        case 6:  break;
        default:
            cout << "Неверный выбор!" << endl;
        }
    } while (choice != 6);
}