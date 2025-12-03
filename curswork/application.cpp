#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <limits>
#include "application.h"

using namespace std;

// РЕАЛИЗАЦИЯ Application 

Application::Application(int appId, const string& name, const string& phone,
    const string& email, int age, const string& language,
    const string& level, const string& date)
    : id(appId), studentName(name), phone(phone), email(email), age(age),
    desiredLanguage(language), desiredLevel(level), status("ожидание"),
    applicationDate(date) {
}

Application::Application(int appId, const string& name, const string& phone,
    const string& email, int age, const string& language,
    const string& level, const string& appStatus, const string& date)
    : id(appId), studentName(name), phone(phone), email(email), age(age),
    desiredLanguage(language), desiredLevel(level), status(appStatus),
    applicationDate(date) {
}

int Application::getId() const { return id; }
string Application::getStudentName() const { return studentName; }
string Application::getPhone() const { return phone; }
string Application::getEmail() const { return email; }
int Application::getAge() const { return age; }
string Application::getDesiredLanguage() const { return desiredLanguage; }
string Application::getDesiredLevel() const { return desiredLevel; }
string Application::getStatus() const { return status; }
string Application::getApplicationDate() const { return applicationDate; }

void Application::setStatus(const string& newStatus) { status = newStatus; }

string Application::toFileString() const {
    stringstream ss;
    ss << id << "|" << studentName << "|" << phone << "|" << email << "|"
        << age << "|" << desiredLanguage << "|" << desiredLevel << "|"
        << status << "|" << applicationDate;
    return ss.str();
}

void Application::display() const {
    cout << "=== Заявка #" << id << " ===" << endl;
    cout << "Имя: " << studentName << endl;
    cout << "Телефон: " << phone << endl;
    cout << "Email: " << email << endl;
    cout << "Возраст: " << age << endl;
    cout << "Язык: " << desiredLanguage << endl;
    cout << "Уровень: " << desiredLevel << endl;
    cout << "Статус: " << status << endl;
    cout << "Дата подачи: " << applicationDate << endl;
    cout << "========================" << endl;
}

// РЕАЛИЗАЦИЯ ApplicationManager

ApplicationManager::ApplicationManager()
    : applicationsFile("applications.txt"), studentsFile("students.txt"), nextId(1) {
    loadApplications();
}

void ApplicationManager::loadApplications() {
    applications.clear();
    ifstream file(applicationsFile);
    if (!file.is_open()) {
        cout << "Файл " << applicationsFile << " не найден. Будет создан при первой заявке." << endl;
        return;
    }

    string line;
    int loadedCount = 0;
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string token;
        vector<string> tokens;

        while (getline(ss, token, '|')) {
            tokens.push_back(token);
        }

        if (tokens.size() == 9) {
            try {
                int id = stoi(tokens[0]);
                Application app(id, tokens[1], tokens[2], tokens[3],
                    stoi(tokens[4]), tokens[5], tokens[6],
                    tokens[7], tokens[8]);
                applications.push_back(app);
                loadedCount++;

                if (id >= nextId) {
                    nextId = id + 1;
                }
            }
            catch (const exception& e) {
                cout << "Ошибка чтения заявки: " << e.what() << endl;
            }
        }
    }
    file.close();
    if (loadedCount > 0) {
        cout << "Загружено заявок: " << loadedCount << endl;
    }
}

void ApplicationManager::saveApplications() {
    ofstream file(applicationsFile);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла для записи!" << endl;
        return;
    }

    for (const auto& app : applications) {
        file << app.toFileString() << endl;
    }
    file.close();
}

void ApplicationManager::addStudentToFile(const Application& app) {
    ofstream file(studentsFile, ios::app);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла " << studentsFile << " для записи!" << endl;
        return;
    }

    file << app.getId() << "|" << app.getStudentName() << "|" << app.getPhone() << "|"
        << app.getEmail() << "|" << app.getAge() << "|" << app.getDesiredLanguage() << "|"
        << app.getDesiredLevel() << "|" << app.getApplicationDate() << endl;

    file.close();
    cout << "Студент " << app.getStudentName() << " добавлен в файл " << studentsFile << endl;
}

bool ApplicationManager::addApplication(const string& name, const string& phone,
    const string& email, int age,
    const string& language, const string& level, const string& date) {

    Application newApp(nextId++, name, phone, email, age, language, level, date);
    applications.push_back(newApp);
    saveApplications();

    cout << "Заявка успешно подана! Номер вашей заявки: " << newApp.getId() << endl;
    return true;
}

bool ApplicationManager::deleteApplication(int id) {
    auto it = find_if(applications.begin(), applications.end(),
        [id](const Application& app) { return app.getId() == id; });

    if (it != applications.end()) {
        cout << "Заявка #" << id << " удалена." << endl;
        applications.erase(it);
        saveApplications();
        return true;
    }

    cout << "Заявка с ID " << id << " не найдена!" << endl;
    return false;
}

bool ApplicationManager::viewApplicationStatus(int id) {
    auto it = find_if(applications.begin(), applications.end(),
        [id](const Application& app) { return app.getId() == id; });

    if (it != applications.end()) {
        cout << "=== Статус заявки #" << id << " ===" << endl;
        cout << "Имя: " << it->getStudentName() << endl;
        cout << "Статус: " << it->getStatus() << endl;
        cout << "Дата подачи: " << it->getApplicationDate() << endl;
        cout << "=============================" << endl;
        return true;
    }

    cout << "Заявка с ID " << id << " не найдена!" << endl;
    return false;
}

void ApplicationManager::viewAllApplications() {
    loadApplications();

    if (applications.empty()) {
        cout << "Нет заявок для отображения." << endl;
        return;
    }

    cout << "=== ВСЕ ЗАЯВКИ (" << applications.size() << ") ===" << endl;
    for (const auto& app : applications) {
        app.display();
    }
}

bool ApplicationManager::changeApplicationStatus(int id, const string& newStatus) {
    loadApplications();

    auto it = find_if(applications.begin(), applications.end(),
        [id](const Application& app) { return app.getId() == id; });

    if (it != applications.end()) {
        string oldStatus = it->getStatus();
        it->setStatus(newStatus);
        saveApplications();

        if (newStatus == "подтверждена" && oldStatus != "подтверждена") {
            addStudentToFile(*it);
        }

        cout << "Статус заявки #" << id << " изменен на '" << newStatus << "'" << endl;
        return true;
    }

    cout << "Заявка с ID " << id << " не найдена!" << endl;
    return false;
}

// Конструкторы UserOperations
UserOperations::UserOperations(ApplicationManager& manager) : appManager(manager) {}

UserOperations::UserOperations() : appManager(*(new ApplicationManager())) {}

// Конструкторы StudentOperations
StudentOperations::StudentOperations(ApplicationManager& manager) : UserOperations(manager) {}

StudentOperations::StudentOperations() : UserOperations() {}

// Конструкторы AdminOperations
AdminOperations::AdminOperations(ApplicationManager& manager) : UserOperations(manager) {}

AdminOperations::AdminOperations() : UserOperations() {}

// РЕАЛИЗАЦИЯ StudentOperations

void StudentOperations::addApplication() {
    string name, phone, email, language, level, date;
    int age;

    cout << "\n=== ПОДАЧА НОВОЙ ЗАЯВКИ ===" << endl;

    cout << "Введите дату заявки (например, 15.12.2024): ";
    cin.ignore();
    getline(cin, date);

    cout << "Введите ваше имя: ";
    getline(cin, name);

    cout << "Введите ваш телефон: ";
    getline(cin, phone);

    cout << "Введите ваш email: ";
    getline(cin, email);

    cout << "Введите ваш возраст: ";
    cin >> age;

    if (cin.fail()) {
        cout << "Ошибка! Введите корректный возраст." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore();

    cout << "Выберите язык (английский/немецкий/французский/испанский): ";
    getline(cin, language);

    cout << "Выберите уровень (начальный/средний/продвинутый): ";
    getline(cin, level);

    appManager.addApplication(name, phone, email, age, language, level, date);
}

void StudentOperations::seeStatusOfApplication() {
    int id;
    cout << "\n=== ПРОВЕРКА СТАТУСА ЗАЯВКИ ===" << endl;
    cout << "Введите номер заявки: ";
    cin >> id;

    if (cin.fail()) {
        cout << "Ошибка! Введите корректный номер заявки." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    appManager.viewApplicationStatus(id);
}

void StudentOperations::deleteApplication() {
    int id;
    cout << "\n=== УДАЛЕНИЕ ЗАЯВКИ ===" << endl;
    cout << "Введите номер заявки для удаления: ";
    cin >> id;

    if (cin.fail()) {
        cout << "Ошибка! Введите корректный номер заявки." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    appManager.deleteApplication(id);
}

// РЕАЛИЗАЦИЯ AdminOperations

void AdminOperations::seeApplications() {
    cout << "\n=== ПРОСМОТР ВСЕХ ЗАЯВОК ===" << endl;
    appManager.viewAllApplications();
}

void AdminOperations::approveApplication() {
    int id;
    cout << "\n=== ОДОБРЕНИЕ ЗАЯВКИ ===" << endl;
    cout << "Введите ID заявки для одобрения: ";
    cin >> id;

    if (cin.fail()) {
        cout << "Ошибка! Введите корректный ID заявки." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (appManager.changeApplicationStatus(id, "подтверждена")) {
        cout << "Заявка #" << id << " успешно одобрена!" << endl;
        cout << "Студент добавлен в файл students.txt" << endl;
    }
    else {
        cout << "Не удалось одобрить заявку #" << id << endl;
    }
}

void AdminOperations::declineApplication() {
    int id;
    cout << "\n=== ОТКЛОНЕНИЕ ЗАЯВКИ ===" << endl;
    cout << "Введите ID заявки для отклонения: ";
    cin >> id;

    if (cin.fail()) {
        cout << "Ошибка! Введите корректный ID заявки." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (appManager.changeApplicationStatus(id, "отклонена")) {
        cout << "Заявка #" << id << " отклонена!" << endl;
    }
    else {
        cout << "Не удалось отклонить заявку #" << id << endl;
    }
}