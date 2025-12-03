#include <fstream>
#include <string>
#include <iostream>
#include <windows.h>
#include <thread>
#include <chrono>
#include <algorithm>
#include <conio.h>
#include <locale>
#include <codecvt>
#include <vector>
#include <sstream>
#include <random>
#include <iomanip>
#include "application.h"
#include "courses.h"
#include "students.h"
using namespace std;

// Генератор случайной соли(16 символов)
string generate_salt() {
    string chars = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(0, chars.size() - 1);

    string salt;
    for (int i = 0; i < 16; ++i) {
        salt += chars[dis(gen)];
    }
    return salt;
}
// Хеш (на основе hash + соль)
string hash_password(const string& password, const string& salt) {
    string salted = password + salt;
    hash<std::string> hasher;
    size_t hash = hasher(salted);

    // Преобразуем в hex-строку
    stringstream ss;
    ss << hex << setw(16) << setfill('0') << hash;
    return ss.str();
}

// Структура для хранения информации о пользователе
struct User {
    string login;
    string password;
    string role;
    int access;
};

// Проверка существует ли пользователь в файле
bool userExistsInFile(const string& login) {
    ifstream file("users.txt");
    if (!file) return false;

    string line;
    while (getline(file, line)) {
        if (line.find("Login: " + login) != string::npos) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// Проверка логина/пароля через файл
bool checkCredentialsInFile(const string& login, const string& password, string& role) {
    ifstream file("users.txt");
    if (!file) return false;

    string line, currentRole, currentLogin, currentSalt, currentHashedPw;
    bool readingUser = false;

    while (getline(file, line)) {
        if (line.empty()) {
            if (currentLogin == login) {
                // Проверяем хеш
                string input_hash = hash_password(password, currentSalt);
                if (input_hash == currentHashedPw) {
                    file.close();
                    role = currentRole; // Обновляем role, если нужно
                    return true;

                }
            }
            currentRole.clear();
            currentLogin.clear();
            currentSalt.clear();
            currentHashedPw.clear();
        }
        else if (line.find("Role: ") == 0) {
            currentRole = line.substr(6);
        }
        else if (line.find("Login: ") == 0) {
            currentLogin = line.substr(7);
        }
        else if (line.find("Salt: ") == 0) {
            currentSalt = line.substr(6);
        }
        else if (line.find("Password: ") == 0) {
            currentHashedPw = line.substr(10);
        }
    }
    file.close();
    return false;
}

// Ввод пароля с отображением звёздочек
string inputPassword() {
    string password;
    char ch;
    bool Stars = true;
    cout << "\rВведите пароль (ESC - показать/скрыть): ";

    while ((ch = _getch()) != 13) { // 13 - код Enter
        if (ch == 8 && !password.empty()) { // Backspace
            password.pop_back();
            cout << "\rВведите пароль (ESC - показать/скрыть): ";
            for (size_t i = 0; i < password.length(); ++i) {
                cout << (Stars ? '*' : password[i]);
            }
            cout << " ";
            cout << "\b";
        }
        else if (ch == 27) { // ESC - переключение отображения
            Stars = !Stars;
            cout << "\rВведите пароль (ESC - показать/скрыть): ";
            for (size_t i = 0; i < password.length(); ++i) {
                cout << (Stars ? '*' : password[i]);
            }
        }
        else if (ch != 8 && ch != 27) { // Остальные символы
            password.push_back(ch);
            cout << (Stars ? '*' : ch);
        }
    }
    cout << endl;
    return password;
}

// Сохранение учётных записей в файл
void writeUsersToFile(const User& user) {
    ofstream file("users.txt", ios::app);
    if (!file) {
        cerr << "Ошибка открытия файла для записи!\n";
        return;
    }
    // Генерируем соль и хеш
    string salt = generate_salt();
    string hashed_pw = hash_password(user.password, salt);
    file << "Role: " << user.role << endl;
    file << "Login: " << user.login << endl;
    file << "Salt: " << salt << endl;          // Сохраняем соль
    file << "Password: " << hashed_pw << endl << endl; // Сохраняем хеш
    file.close();
}

// Регистрация пользователя
void registerUser() {
    User newUser;
    cout << "Логин: "; cin >> newUser.login;
    newUser.password = inputPassword();
    if (newUser.password.length() < 6) {
        cout << "Пароль должен быть не менее 6 символов! Попробуйте снова.\n";
        registerUser();
    }
    else {
        if (userExistsInFile(newUser.login)) {
            cout << "Такой пользователь уже существует!\n";
            return;
        }
        newUser.role = "user";
        newUser.access = 0;
        writeUsersToFile(newUser);
        cout << "Регистрация успешна!\n";
    }
}
// Регистрация администратора
void registerAdmin() {
    User newAdmin;
    cout << "Логин: "; cin >> newAdmin.login;
    newAdmin.password = inputPassword();
    if (newAdmin.password.length() < 6) {
        cout << "Пароль должен быть не менее 6 символов! Попробуйте снова.\n";
        registerUser();
    }
    else {

        if (newAdmin.password.length() < 6) {
            cout << "Пароль должен быть не менее 6 символов!\n";
            return;
        }

        if (userExistsInFile(newAdmin.login)) {
            cout << "Такой пользователь уже существует! Попробуйте снова!\n";
            return;
        }

        newAdmin.role = "admin";
        newAdmin.access = 1;
        writeUsersToFile(newAdmin);
        cout << "Регистрация администратора прошла успешно!\n";
    }
}
// Регистрация преподавателя
void registerTeacher() {
    User newTeacher;
    cout << "Логин: "; cin >> newTeacher.login;
    newTeacher.password = inputPassword();
    if (newTeacher.password.length() < 6) {
        cout << "Пароль должен быть не менее 6 символов! Попробуйте снова.\n";
        registerTeacher();
    }
    else {

        if (newTeacher.password.length() < 6) {
            cout << "Пароль должен быть не менее 6 символов!\n";
            return;
        }
        if (userExistsInFile(newTeacher.login)) {
            cout << "Такой пользователь уже существует! Попробуйте снова!\n";
            return;
        }
        newTeacher.role = "teacher";
        newTeacher.access = 2;
        writeUsersToFile(newTeacher);
        cout << "Регистрация преподавателя прошла успешно!\n";
    }
}


// Меню пользователя
void userMenu() {
    StudentOperations studentOps;
    CourseOperations courseOps;
    TeacherOperations teacherOps;
    int choice;
    cout << "\n========== МОДУЛЬ ПОЛЬЗОВАТЕЛЯ ==========\n";
    do {
        cout << "\n======= МЕНЮ ПОЛЬЗОВАТЕЛЯ =======\n";
        cout << "1. Добавить заявку на обучение\n";
        cout << "2. Посмотреть статус заявки\n";
        cout << "3. Удалить заявку\n";
        cout << "4. Поиск языковых курсов\n";
        cout << "5. Просмотр языковых курсов\n";
        cout << "6. Сортировка языковых курсов\n";
        cout << "7. Просмотр успеваемости\n";
        cout << "8. Выход в главное меню\n";
        cout << "Ваш выбор: ";
        cin >> choice;
        if (cin.fail()) {
            cout << "Ошибка! Введите число.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        switch (choice) {
        case 1: studentOps.addApplication(); break;
        case 2: studentOps.seeStatusOfApplication(); break;
        case 3: studentOps.deleteApplication(); break;
        case 4: courseOps.searchCourses(); break;
        case 5: courseOps.viewAllCourses(); break;
        case 6: courseOps.sortCourses(); break;
        case 7: teacherOps.viewStudentProgress(); break;
        case 8: break;
        default: cout << "Неверный выбор!\n"; break;
        }
    } while (choice != 8);
}
// Авторизация пользователя
void loginUser() {
    string login, password, role;
    cout << "Логин: ";
    cin >> login;
    password = inputPassword();
    if (password.length() < 6) {
        cout << "Пароль должен быть не менее 6 символов! Попробуйте снова.\n";
        return;
    }

    if (checkCredentialsInFile(login, password, role) && role == "user") {
        cout << "Вы успешно вошли в систему как пользователь!\n";
        userMenu();
    }
    else {
        cout << "Неверный логин/пароль или недостаточно прав! Попробуйте снова.\n";
    }
}

// Просмотр всех учетных записей
void viewAccounts() {
    cout << "\nСписок пользователей: " << endl;
    ifstream infile("users.txt");
    if (infile.is_open()) {
        string line;
        while (getline(infile, line)) {
            cout << line << endl;
        }
        infile.close();
    }
    else {
        cout << "Ошибка: файл users.txt не найден!" << endl;
    }
}
// Добавление новой учётной записи
void addAccount() {
    string login, password;
    int accessLevel;
    User userAcc;
    cout << "\n=== ДОБАВЛЕНИЕ НОВОЙ УЧЕТНОЙ ЗАПИСИ ===" << endl;
    cout << "Введите логин: ";
    cin >> login;
    if (userExistsInFile(login)) {
        cout << "Ошибка: пользователь с таким логином уже существует!" << endl;
        return;
    }
    password = inputPassword();
    if (password.length() < 6) {
        cout << "Пароль должен быть не менее 6 символов! Попробуйте снова.\n";
        addAccount();
    }
    else {
        userAcc.login = login;
        userAcc.password = password;
        cout << "Уровень доступа (0 - пользователь, 1 - администратор, 2 - преподаватель): ";
        cin >> accessLevel;
        if (accessLevel == 0) {
            userAcc.access = 0;
            userAcc.role = "user";
        }
        else if (accessLevel == 1) {
            userAcc.access = 1;
            userAcc.role = "admin";
        }
        else if (accessLevel == 2) {
            userAcc.access = 2;
            userAcc.role = "teacher";
        }
        else {
            cout << "Неверное значение!"; return;
        }

        writeUsersToFile(userAcc);
        cout << "Учетная запись успешно добавлена!" << endl;
    }
}
// Редактирование учётной записи
void editAccount() {
    string newUsername, newPassword, username;
    int newAccessLevel;

    cout << "\n=== РЕДАКТИРОВАНИЕ УЧЕТНОЙ ЗАПИСИ ===" << endl;
    cout << "Введите логин учетной записи для редактирования: ";
    cin >> username;

    // Проверка существования пользователя
    if (!userExistsInFile(username)) {
        cout << "Ошибка: пользователь не найден!" << endl;
        return;
    }

    // Запрос новых данных
    cout << "Введите новый логин: ";
    cin >> newUsername;
    //cout << "Введите новый пароль: ";
    newPassword = inputPassword();
    if (newPassword.length() < 6) {
        cout << "Пароль должен быть не менее 6 символов! Попробуйте снова.\n";
        return;
    }

    cout << "Новый уровень доступа (0 - пользователь, 1 - администратор, 2 - преподаватель): ";
    while (!(cin >> newAccessLevel) || (newAccessLevel < 0 || newAccessLevel > 2)) {
        cin.clear(); // Сбрасываем флаги ошибок
        while (cin.get() != '\n'); // Очищаем буфер ввода до конца строки
        cout << "Ошибка: введите 0 или 1 или 2: ";
    }

    // Обновление данных в файле
    ifstream inFile("users.txt");
    if (!inFile) {
        cerr << "Ошибка открытия файла для чтения!" << endl;
        return;
    }

    vector<string> lines;
    string line;
    bool userFound = false;
    int userBlockStart = -1;

    // Читаем весь файл и находим пользователя
    while (getline(inFile, line)) {
        lines.push_back(line);

        if (line.find("Login: " + username) != string::npos) {
            userFound = true;
            userBlockStart = lines.size() - 2; // Начало блока (Роль)
        }
    }
    inFile.close();

    if (!userFound) {
        cout << "Ошибка: пользователь не найден в файле!" << endl;
        return;
    }

    // Обновляем данные
    if (!newUsername.empty()) {
        lines[userBlockStart + 1] = "Login: " + newUsername;
    }
    if (!newPassword.empty()) {
        lines[userBlockStart + 2] = "Password: " + newPassword;
    }

    string newRole;
    if (newAccessLevel == 0) {
        newRole = "user";
    }
    else if (newAccessLevel == 1) {
        newRole = "admin";
    }
    else if (newAccessLevel == 2) {
        newRole = "teacher";
    }
    lines[userBlockStart] = "Role: " + newRole;

    // Перезаписываем файл
    ofstream outFile("users.txt");
    if (!outFile) {
        cerr << "Ошибка открытия файла для записи!" << endl;
        return;
    }

    for (const auto& l : lines) {
        outFile << l << endl;
    }
    outFile.close();

    cout << "Данные пользователя успешно обновлены!" << endl;
}
// Удаление учётной записи
void deleteAccount() {
    string loginToDelete;
    cout << "\n=== УДАЛЕНИЕ УЧЕТНОЙ ЗАПИСИ ===" << endl;
    cout << "Введите логин для удаления: ";
    cin >> loginToDelete;

    if (!userExistsInFile(loginToDelete)) {
        cout << "Пользователь с таким логином не найден!" << endl;
        return;
    }

    char confirm;
    cout << "Вы действительно хотите удалить пользователя '" << loginToDelete << "'? (y/n): ";
    cin >> confirm;
    if (tolower(confirm) != 'y') {
        cout << "Удаление отменено." << endl;
        return;
    }
    // Открываем файл для чтения
    ifstream inFile("users.txt");
    if (!inFile) {
        cerr << "Ошибка открытия файла!" << endl;
        return;
    }

    // Читаем весь файл в память
    vector<string> lines;
    string line;
    while (getline(inFile, line)) {
        lines.push_back(line);
    }
    inFile.close();

    // Ищем и удаляем пользователя
    bool found = false;
    for (size_t i = 0; i < lines.size(); i++) {
        if (lines[i].find("Login: " + loginToDelete) != string::npos) {
            // Удаляем блок пользователя (3 строки: роль, логин, пароль + пустая строка)
            if (i >= 1) { // Проверяем, что есть предыдущая строка с ролью
                lines.erase(lines.begin() + i - 1, lines.begin() + i + 3);
                found = true;
                break;
            }
        }
    }
    if (!found) {
        cout << "Пользователь не найден!" << endl;
        return;
    }
    // Перезаписываем файл
    ofstream outFile("users.txt");
    if (!outFile) {
        cerr << "Ошибка сохранения изменений!" << endl;
        return;
    }

    for (const auto& l : lines) {
        outFile << l << endl;
    }
    outFile.close();

    cout << "Пользователь '" << loginToDelete << "' успешно удален!" << endl;
}
// Работа администратора с учетными записями
void workWithAccounts() {
    int choice;
    do {
        cout << "\n========= РАБОТА С УЧЁТНЫМИ ЗАПИСЯМИ =========" << endl;
        cout << "1. Просмотреть все учетные записи" << endl;
        cout << "2. Добавить учетную запись" << endl;
        cout << "3. Редактировать учетную запись" << endl;
        cout << "4. Удалить учетную запись" << endl;
        cout << "5. Выход в меню администратора" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;
        if (cin.fail()) {
            cout << "Ошибка! Введите число.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            workWithAccounts();
        }
        else {
            switch (choice) {
            case 1:
                viewAccounts(); break;
            case 2:
                addAccount(); break;
            case 3:
                editAccount(); break;
            case 4:
                deleteAccount(); break;
            case 5:
                break;
            default:
                cout << "Введите корректное значение!" << endl;
                break;
            }
        }
    } while (choice != 5);
}


// Режим работы с заявками
void workWithApplications() {
    AdminOperations adminOps;
    int choice;
    do {
        cout << "\n========= РЕЖИМ РАБОТЫ С ЗАЯВКАМИ =========" << endl;
        cout << "1. Просмотр всех заявок" << endl;
        cout << "2. Одобрить заявку" << endl;
        cout << "3. Отклонить заявку" << endl;
        cout << "4. Выход" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;
        if (cin.fail()) {
            cout << "Ошибка! Введите число.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            workWithApplications();
        }
        else {
            switch (choice) {
            case 1: adminOps.seeApplications(); break;
            case 2: adminOps.approveApplication(); break;
            case 3: adminOps.declineApplication(); break;
            case 4: break;
            default: cout << "Введите корректное значение!" << endl; break;
            }
        }
    } while (choice != 4);
}
// Работа с курсами
void workWithCourses() {
    int choice;
    CourseOperations courseOps;
    do {
        cout << "\n========= РЕЖИМ РАБОТЫ С УЧЕБНЫМИ КУРСАМИ =========" << endl;
        cout << "1. Добавить курс" << endl;
        cout << "2. Редактировать курс" << endl;
        cout << "3. Удалить курс" << endl;
        cout << "4. Поиск курсов" << endl;
        cout << "5. Просмотр курсов" << endl;
        cout << "6. Сортировка курсов" << endl;
        cout << "7. Выход" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;
        if (cin.fail()) {
            cout << "Ошибка! Введите число.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            workWithCourses();
        }
        else {
            switch (choice) {
            case 1: courseOps.addCourse(); break;
            case 2: courseOps.editCourse(); break;
            case 3: courseOps.deleteCourse(); break;
            case 4: courseOps.searchCourses(); break;
            case 5: courseOps.viewAllCourses(); break;
            case 6: courseOps.sortCourses(); break;
            case 7: break;
            default: cout << "Введите корректное значение!" << endl; break;
            }
        }
    } while (choice != 7);
}
// Работа администратора с данными
void adminWorkWithData() {
    int choice;
    do {
        cout << "\n========= РАБОТА С ДАННЫМИ (АДМИНИСТРАТОР) =========" << endl;
        cout << "1. Работа с учебными курсами" << endl;
        cout << "2. Работа с заявками" << endl;
        cout << "3. Выход в меню администратора" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;
        if (cin.fail()) {
            cout << "Ошибка! Введите число.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            adminWorkWithData();
        }
        else {
            switch (choice) {
            case 1: workWithCourses(); break;
            case 2: workWithApplications(); break;
            case 3: break;
            default: cout << "Введите корректное значение!" << endl; break;
            }
        }
    } while (choice != 3);
}


// Режим работы с заявками
void workWithProgress() {
    TeacherOperations teacherOps;
    int choice;
    do {
        cout << "\n========= РЕЖИМ РАБОТЫ С УСПЕВАЕМОСТЬЮ СТУДЕНТОВ =========" << endl;
        cout << "1. Выставление оценок" << endl;
        cout << "2. Отметка посещаемости" << endl;
        cout << "3. Посмотреть успеваемость студента" << endl;
        cout << "4. Выход" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;
        if (cin.fail()) {
            cout << "Ошибка! Введите число.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        else {
            switch (choice) {
            case 1:teacherOps.addGrade(); break;
            case 2: teacherOps.markAttendance(); break;
            case 3: teacherOps.viewStudentProgress(); break;
            case 4: break;
            default:
                cout << "Введите корректное значение!" << endl; break;
            }
        }
    } while (choice != 4);
}
// Меню преподавателя
void teacherMenu() {
    int choice;
    cout << "\n========== МОДУЛЬ ПРЕПОДАВАТЕЛЯ ==========\n";
    do {
        cout << "\n======= МЕНЮ ПРЕПОДАВАТЕЛЯ =======\n";
        cout << "1. Работа с учебными курсами\n";
        cout << "2. Работа с успеваемостью студентов\n";
        cout << "3. Выход в главное меню\n";
        cout << "Ваш выбор: ";
        cin >> choice;
        if (cin.fail()) {
            cout << "Ошибка! Введите число.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        switch (choice) {
        case 1: workWithCourses(); break;
        case 2: workWithProgress(); break;
        case 3: break;
        default: cout << "Неверный выбор!\n"; break;
        }
    } while (choice != 3);
}
// Авторизация преподавателя
void loginTeacher() {
    string login, password, role;
    cout << "Логин: "; cin >> login;
    password = inputPassword();
    if (password.length() < 6) {
        cout << "Пароль должен быть не менее 6 символов! Попробуйте снова.\n";
        return;
    }

    if (checkCredentialsInFile(login, password, role) && role == "teacher") {
        cout << "Вы успешно вошли в систему как преподаватель!\n";
        teacherMenu();
    }
    else {
        cout << "Неверный логин/пароль или недостаточно прав! Попробуйте снова.\n";
    }
}

// Меню администратора
void adminMenu() {
    int choice;
    string input;
    cout << "\n========== МОДУЛЬ АДМИНИСТРАТОРА ==========" << endl;
    do {
        cout << "\n======= МЕНЮ АДМИНИСТРАТОРА =======" << endl;
        cout << "1. Работа с учетными записями" << endl;
        cout << "2. Работа с данными" << endl;
        cout << "3. Выход в главное меню" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;
        if (cin.fail()) {
            cout << "Ошибка! Введите число.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            adminMenu();
        }
        else {
            if (choice == 1) { workWithAccounts(); }
            else if (choice == 2) { adminWorkWithData(); }
            else if (choice == 3) { return; }
            else { cout << "Неверное значение! Попробуйте снова!\n";  adminMenu(); }
        }
    } while (choice != 3);
}
// Авторизация администратора
void loginAdmin() {
    string login, password, role;
    cout << "Логин: "; cin >> login;
    password = inputPassword();
    if (password.length() < 6) {
        cout << "Пароль должен быть не менее 6 символов! Попробуйте снова.\n";
        return;
    }

    if (checkCredentialsInFile(login, password, role) && role == "admin") {
        cout << "Вы успешно вошли в систему как администратор!\n";
        adminMenu();
    }
    else {
        cout << "Неверный логин/пароль или недостаточно прав! Попробуйте снова.\n";
    }
}

// Главное меню - регистрация/авторизация
void mainMenu() {
    int choice;
    do {
        cout << "\n===========  ГЛАВНОЕ МЕНЮ  ===========\n";
        cout << "1. Регистрация\n";
        cout << "2. Авторизация\n";
        cout << "3. Выход из программы\n";
        cout << "Ваш выбор: ";
        cin >> choice;

        if (cin.fail()) {
            cout << "Ошибка! Введите число.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
        case 1: {
            cout << "\n========== РЕГИСТРАЦИЯ ==========\n";
            cout << "1. Регистрация пользователя\n";
            cout << "2. Регистрация преподавателя\n";
            cout << "3. Регистрация администратора\n";
            cout << "4. Выход в главное меню\n";
            cout << "Ваш выбор: ";
            int subChoice;
            cin >> subChoice;
            if (cin.fail()) {
                cout << "Ошибка! Введите число.\n";
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }

            if (subChoice == 1) {
                cout << "\n";
                cout << "=== РЕГИСТРАЦИЯ НОВОГО ПОЛЬЗОВАТЕЛЯ ===\n";
                registerUser();
            }
            else if (subChoice == 2) {
                cout << "\n";
                cout << "=== РЕГИСТРАЦИЯ ПРЕПОДАВАТЕЛЯ ===\n";
                registerTeacher();
            }
            else if (subChoice == 3) {
                cout << "\n";
                cout << "=== РЕГИСТРАЦИЯ АДМИНИСТРАТОРА ===\n";
                registerAdmin();
            }
            else if (subChoice == 4) break;
            else cout << "Неверный выбор!\n";
            break;
        }
        case 2: {
            cout << "\n========== АВТОРИЗАЦИЯ ==========\n";
            cout << "1. Авторизация пользователя\n";
            cout << "2. Авторизация преподавателя\n";
            cout << "3. Авторизация администратора\n";
            cout << "4. Выход в главное меню\n";
            cout << "Ваш выбор: ";
            int subChoice;
            cin >> subChoice;
            if (cin.fail()) {
                cout << "Ошибка! Введите число.\n";
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }

            if (subChoice == 1) {
                cout << "\n=== АВТОРИЗАЦИЯ ПОЛЬЗОВАТЕЛЯ ===\n";
                loginUser();
            }
            else if (subChoice == 2) {
                cout << "\n=== АВТОРИЗАЦИЯ ПРЕПОДАВАТЕЛЯ ===\n";
                loginTeacher();
            }
            else if (subChoice == 3) {
                cout << "\n=== АВТОРИЗАЦИЯ АДМИНИСТРАТОРА ===\n";
                loginAdmin();
            }
            else if (subChoice == 4) break;
            else cout << "Неверный выбор!\n";
            break;
        }
        case 3: break;
        default: cout << "Неверный выбор! Попробуйте снова\n";
        }
    } while (choice != 3);
    cout << "Вы вышли из программы!\n";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Rus");
    cout << "---------------------------------------------------------\n";
    cout << "|                 ПРОГРАММНОЕ СРЕДСТВО                  |\n";
    cout << "|    ДЛЯ УЧЁТА ДЕЯТЕЛЬНОСТИ ШКОЛЫ ИНОСТРАННЫХ ЯЗЫКОВ    |\n";
    cout << "---------------------------------------------------------\n";
    mainMenu();
    return 0;
}
