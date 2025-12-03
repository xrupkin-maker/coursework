#ifndef APPLICATION_H
#define APPLICATION_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Application {
private:
    int id;
    string studentName;
    string phone;
    string email;
    int age;
    string desiredLanguage;
    string desiredLevel;
    string status;
    string applicationDate;

public:
    Application(int appId, const string& name, const string& phone,
        const string& email, int age, const string& language,
        const string& level, const string& date);

    Application(int appId, const string& name, const string& phone,
        const string& email, int age, const string& language,
        const string& level, const string& appStatus, const string& date);

    int getId() const;
    string getStudentName() const;
    string getPhone() const;
    string getEmail() const;
    int getAge() const;
    string getDesiredLanguage() const;
    string getDesiredLevel() const;
    string getStatus() const;
    string getApplicationDate() const;

    void setStatus(const string& newStatus);
    string toFileString() const;
    void display() const;
};

class ApplicationManager {
private:
    vector<Application> applications;
    string applicationsFile;
    string studentsFile;
    int nextId;

    void loadApplications();
    void saveApplications();
    void addStudentToFile(const Application& app);

public:
    ApplicationManager();
    bool addApplication(const string& name, const string& phone,
        const string& email, int age,
        const string& language, const string& level, const string& date);
    bool deleteApplication(int id);
    bool viewApplicationStatus(int id);
    void viewAllApplications();
    bool changeApplicationStatus(int id, const string& newStatus);
};

// БАЗОВЫЙ КЛАСС 
class UserOperations {
protected:
    ApplicationManager& appManager;

public:
    UserOperations(ApplicationManager& manager);
    UserOperations();
    virtual ~UserOperations() = default;
};

// наследование
class StudentOperations : public UserOperations {
public:
    StudentOperations(ApplicationManager& manager);
    StudentOperations();

    void addApplication();
    void seeStatusOfApplication();
    void deleteApplication();
};

// наследование
class AdminOperations : public UserOperations {
public:
    AdminOperations(ApplicationManager& manager);
    AdminOperations();

    void seeApplications();
    void approveApplication();
    void declineApplication();
};

#endif