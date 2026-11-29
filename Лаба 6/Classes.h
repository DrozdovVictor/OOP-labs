#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <cstdarg>
#include <typeinfo>

using namespace std;

// Базовые классы
class Application {
private:
    int id;
    string appName;
    string platform;
    string version;
public:
    Application(int id = 0, string name = "Unknown", string plat = "Any", string ver = "1.0")
        : id(id), appName(name), platform(plat), version(ver) {
    }

    int getId() const { return id; }
    string getAppName() const { return appName; }
    void setAppName(string n) { appName = n; }
    string getPlatform() const { return platform; }
    void setPlatform(string p) { platform = p; }
    string getVersion() const { return version; }
    void setVersion(string v) { version = v; }

    void printInfo(ostream& os = cout) const {
        os << "  [Application] ID: " << id << ", Name: " << appName
            << ", Platform: " << platform << ", Version: " << version << "\n";
    }
};

class Tester {
private:
    int id;
    string fullName;
    string specialization;
public:
    Tester(int id = 0, string name = "Unknown", string spec = "General")
        : id(id), fullName(name), specialization(spec) {
    }
    virtual ~Tester() {}

    int getId() const { return id; }
    string getFullName() const { return fullName; }
    void setFullName(string n) { fullName = n; }
    string getSpecialization() const { return specialization; }
    void setSpecialization(string s) { specialization = s; }

    bool operator<(const Tester& other) const { return id < other.id; }
    bool operator==(const Tester& other) const { return id == other.id; }

    virtual void printInfo(ostream& os = cout) const {
        os << "  [Tester] ID: " << id << ", Name: " << fullName
            << ", Spec: " << specialization << "\n";
    }
};


// Классы для демонстрации ковариантных возвращаемых типов (Полиморфная фабрика)
class RegularTester : public Tester {
public:
    RegularTester() : Tester(101, "Ivan Petrov", "Manual QA") {}
};

class SecurityTester : public Tester {
public:
    SecurityTester() : Tester(202, "Elena Smirnova", "Penetration Testing") {}
};

// Иерархия
class BaseEntity {
protected:
    int id;
    string name;
public:
    BaseEntity(int id = 0, string name = "Entity") : id(id), name(name) {
        // Демонстрация работы typeid (виртуальный конструктор невозможен)
        cout << "    [TypeID] BaseEntity::BaseEntity() -> " << typeid(*this).name() << "\n";
    }
    virtual ~BaseEntity() {
        cout << "    [TypeID] BaseEntity::~BaseEntity() -> " << typeid(*this).name() << "\n";
    }

    int getId() const { return id; }
    void setId(int i) { id = i; }
    string getName() const { return name; }
    void setName(string n) { name = n; }

    virtual void printInfo(ostream& os = cout) const {
        os << "  [Entity] ID: " << id << ", Name: " << name << "\n";
    }
};

class Bug : public BaseEntity {
protected:
    Application* application;
    Tester* assignedTester;
    string dateFound;
    string description;
    int priority;
    string reproductionSteps;
    string status;
public:
    Bug(int id = 0, string name = "Bug", Application* app = nullptr, Tester* tester = nullptr,
        string desc = "", int prio = 1, string repro = "None", string stat = "Open")
        : BaseEntity(id, name), application(app), assignedTester(tester),
        dateFound("2024-05-20"), description(desc), priority(prio),
        reproductionSteps(repro), status(stat) {
        cout << "    [TypeID] Bug::Bug() -> " << typeid(*this).name() << "\n";
    }
    virtual ~Bug() {
        cout << "    [TypeID] Bug::~Bug() -> " << typeid(*this).name() << "\n";
    }

    Application* getApplication() const { return application; }
    void setApplication(Application* app) { application = app; }
    Tester* getAssignedTester() const { return assignedTester; }
    void setAssignedTester(Tester* t) { assignedTester = t; }
    string getDescription() const { return description; }
    void setDescription(string d) { description = d; }
    int getPriority() const { return priority; }
    void setPriority(int p) { priority = p; }
    string getReproductionSteps() const { return reproductionSteps; }
    void setReproductionSteps(string r) { reproductionSteps = r; }
    string getStatus() const { return status; }
    void setStatus(string s) { status = s; }

    bool operator<(const Bug& other) const { return priority < other.priority; }
    bool operator==(const Bug& other) const { return id == other.id; }

    // Полиморфная фабрика (ковариантный возврат)
    virtual Tester* createAssignedTester() const { return new RegularTester(); }

    virtual void printInfo(ostream& os = cout) const override {
        os << "  [Bug] ID: " << id << ", Name: " << name << "\n"
            << "    Description: " << description << "\n"
            << "    Priority: " << priority << ", Status: " << status
            << ", Steps: " << reproductionSteps << "\n";
        if (application) application->printInfo(os);
        else os << "    Application: [Not Assigned]\n";
        if (assignedTester) assignedTester->printInfo(os);
        else os << "    Tester: [Not Assigned]\n";
    }
};

class Vulnerability : public Bug {
protected:
    double cvssScore;
    string vulnType;
public:
    Vulnerability(int id = 0, string name = "Vulnerability", Application* app = nullptr, Tester* tester = nullptr,
        string desc = "", double cvss = 0.0, string type = "Unknown")
        : Bug(id, name, app, tester, desc, 10), cvssScore(cvss), vulnType(type) {
        cout << "    [TypeID] Vulnerability::Vulnerability() -> " << typeid(*this).name() << "\n";
    }
    virtual ~Vulnerability() {
        cout << "    [TypeID] Vulnerability::~Vulnerability() -> " << typeid(*this).name() << "\n";
    }

    double getCvssScore() const { return cvssScore; }
    void setCvssScore(double c) { cvssScore = c; }
    string getVulnType() const { return vulnType; }
    void setVulnType(string t) { vulnType = t; }

    // Ковариантный возврат (возвращает наследника Tester*)
    SecurityTester* createAssignedTester() const override { return new SecurityTester(); }

    void printInfo(ostream& os = cout) const override {
        Bug::printInfo(os);
        os << "    -> Vulnerability Type: " << vulnType << ", CVSS: " << cvssScore << "\n";
    }
};


// Паттерны (Реестр, va_list, Spec-объекты)
typedef BaseEntity* (*EntityFactory)();
vector<pair<int, EntityFactory>> entityRegistry;

void RegisterEntity(EntityFactory factory) {
    entityRegistry.push_back(make_pair((int)entityRegistry.size(), factory));
}

BaseEntity* createBugFromRegistry() { return new Bug(); }
BaseEntity* createVulnFromRegistry() { return new Vulnerability(); }

// Фабрика с переменным числом аргументов
BaseEntity* makeEntityWithVaList(int typeId, ...) {
    va_list args;
    va_start(args, typeId);
    BaseEntity* result = nullptr;

    if (typeId == 0) { // Bug
        int id = va_arg(args, int);
        string name = va_arg(args, const char*);
        string desc = va_arg(args, const char*);
        int prio = va_arg(args, int);
        result = new Bug(id, name, nullptr, nullptr, desc, prio);
    }
    else if (typeId == 1) { // Vulnerability
        int id = va_arg(args, int);
        string name = va_arg(args, const char*);
        string desc = va_arg(args, const char*);
        double cvss = va_arg(args, double);
        string vType = va_arg(args, const char*);
        result = new Vulnerability(id, name, nullptr, nullptr, desc, cvss, vType);
    }
    va_end(args);
    return result;
}

// Фабрика со Spec-объектами
class EntitySpec {
public:
    virtual ~EntitySpec() {}
    virtual int getTypeId() const = 0;
};

class BugSpec : public EntitySpec {
public:
    int id; string name; string desc; int priority;
    BugSpec(int i, string n, string d, int p) : id(i), name(n), desc(d), priority(p) {}
    int getTypeId() const override { return 0; }
};

class VulnSpec : public EntitySpec {
public:
    int id; string name; string desc; double cvss; string vType;
    VulnSpec(int i, string n, string d, double c, string t) : id(i), name(n), desc(d), cvss(c), vType(t) {}
    int getTypeId() const override { return 1; }
};

BaseEntity* makeEntityWithSpec(const EntitySpec* spec) {
    if (spec->getTypeId() == 0) {
        const BugSpec* bs = static_cast<const BugSpec*>(spec);
        return new Bug(bs->id, bs->name, nullptr, nullptr, bs->desc, bs->priority);
    }
    else if (spec->getTypeId() == 1) {
        const VulnSpec* vs = static_cast<const VulnSpec*>(spec);
        return new Vulnerability(vs->id, vs->name, nullptr, nullptr, vs->desc, vs->cvss, vs->vType);
    }
    return nullptr;
}
