#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <cstdarg>
#include <typeinfo>
#include <windows.h>

#include "Classes.h"
#include "Functions.h"


using namespace std;

vector<Application*> applications;
vector<Tester*> testers;
vector<BaseEntity*> entities;

int nextAppId = 1;
int nextTesterId = 1;
int nextEntityId = 1;

Application* findApp(int id) {
    for (auto a : applications) if (a->getId() == id) return a;
    return nullptr;
}

Tester* findTester(int id) {
    for (auto t : testers) if (t->getId() == id) return t;
    return nullptr;
}

BaseEntity* findEntity(int id) {
    for (auto e : entities) if (e->getId() == id) return e;
    return nullptr;
}


// Функции меню
void addApplication() {
    string name, plat, ver;
    cout << "Введите имя приложения: "; cin >> name;
    cout << "Введите платформу: "; cin >> plat;
    cout << "Введите версию: "; cin >> ver;
    applications.push_back(new Application(nextAppId++, name, plat, ver));
    cout << "Приложение добавлено с ID " << (nextAppId - 1) << "\n";
}

void addTester() {
    string name, spec;
    cout << "Введите ФИО тестировщика: "; cin.ignore(); getline(cin, name);
    cout << "Введите специализацию: "; getline(cin, spec);
    testers.push_back(new Tester(nextTesterId++, name, spec));
    cout << "Тестировщик добавлен с ID " << (nextTesterId - 1) << "\n";
}

void addBug() {
    if (applications.empty() || testers.empty()) {
        cout << "Сначала добавьте хотя бы одно приложение и одного тестировщика.\n";
        return;
    }
    cout << "Доступные приложения:\n";
    for (auto a : applications) a->printInfo();
    int appId; cout << "Выберите ID приложения: "; cin >> appId;
    Application* app = findApp(appId);
    if (!app) { cout << "Неверный ID.\n"; return; }

    cout << "Доступные тестировщики:\n";
    for (auto t : testers) t->printInfo();
    int tId; cout << "Выберите ID тестировщика: "; cin >> tId;
    Tester* tester = findTester(tId);
    if (!tester) { cout << "Неверный ID.\n"; return; }

    string name, desc, repro;
    int prio;
    cout << "Введите имя бага: "; cin.ignore(); getline(cin, name);
    cout << "Введите описание: "; getline(cin, desc);
    cout << "Введите приоритет (1-10): "; cin >> prio;
    cout << "Введите шаги воспроизведения: "; cin.ignore(); getline(cin, repro);

    entities.push_back(new Bug(nextEntityId++, name, app, tester, desc, prio, repro));
    cout << "Баг добавлен с ID " << (nextEntityId - 1) << "\n";
}

void addVulnerability() {
    if (applications.empty() || testers.empty()) {
        cout << "Сначала добавьте хотя бы одно приложение и одного тестировщика.\n";
        return;
    }
    cout << "Доступные приложения:\n";
    for (auto a : applications) a->printInfo();
    int appId; cout << "Выберите ID приложения: "; cin >> appId;
    Application* app = findApp(appId);
    if (!app) { cout << "Неверный ID.\n"; return; }

    cout << "Доступные тестировщики:\n";
    for (auto t : testers) t->printInfo();
    int tId; cout << "Выберите ID тестировщика: "; cin >> tId;
    Tester* tester = findTester(tId);
    if (!tester) { cout << "Неверный ID.\n"; return; }

    string name, desc, vType;
    double cvss;
    cout << "Введите имя уязвимости: "; cin.ignore(); getline(cin, name);
    cout << "Введите описание: "; getline(cin, desc);
    cout << "Введите CVSS (0.0-10.0): "; cin >> cvss;
    cout << "Введите тип (CWE): "; cin >> vType;

    entities.push_back(new Vulnerability(nextEntityId++, name, app, tester, desc, cvss, vType));
    cout << "Уязвимость добавлена с ID " << (nextEntityId - 1) << "\n";
}

void deleteObject() {
    cout << "1. Удалить Application\n2. Удалить Tester\n3. Удалить Bug/Vulnerability\nВыбор: ";
    int choice; cin >> choice;
    if (choice == 1) {
        int id; cout << "ID: "; cin >> id;
        for (auto it = applications.begin(); it != applications.end(); ++it) {
            if ((*it)->getId() == id) {
                // Отвязываем от багов
                for (auto e : entities) {
                    Bug* b = dynamic_cast<Bug*>(e);
                    if (b && b->getApplication() == *it) b->setApplication(nullptr);
                }
                delete* it;
                applications.erase(it);
                cout << "Приложение удалено.\n";
                return;
            }
        }
    }
    else if (choice == 2) {
        int id; cout << "ID: "; cin >> id;
        for (auto it = testers.begin(); it != testers.end(); ++it) {
            if ((*it)->getId() == id) {
                // Отвязываем от багов
                for (auto e : entities) {
                    Bug* b = dynamic_cast<Bug*>(e);
                    if (b && b->getAssignedTester() == *it) b->setAssignedTester(nullptr);
                }
                delete* it;
                testers.erase(it);
                cout << "Тестировщик удален.\n";
                return;
            }
        }
    }
    else if (choice == 3) {
        int id; cout << "ID: "; cin >> id;
        for (auto it = entities.begin(); it != entities.end(); ++it) {
            if ((*it)->getId() == id) {
                delete* it;
                entities.erase(it);
                cout << "Сущность удалена.\n";
                return;
            }
        }
    }
    cout << "Объект не найден.\n";
}

void editObject() {
    cout << "1. Редактировать Application\n2. Редактировать Tester\n3. Редактировать Bug/Vulnerability\nВыбор: ";
    int choice; cin >> choice;
    if (choice == 1) {
        int id; cout << "ID: "; cin >> id;
        Application* app = findApp(id);
        if (app) {
            string n, p, v;
            cout << "Новое имя (" << app->getAppName() << "): "; cin >> n; app->setAppName(n);
            cout << "Новая платформа (" << app->getPlatform() << "): "; cin >> p; app->setPlatform(p);
            cout << "Новая версия (" << app->getVersion() << "): "; cin >> v; app->setVersion(v);
            cout << "Обновлено.\n";
        }
        else cout << "Не найдено.\n";
    }
    else if (choice == 2) {
        int id; cout << "ID: "; cin >> id;
        Tester* t = findTester(id);
        if (t) {
            string n, s;
            cout << "Новое ФИО (" << t->getFullName() << "): "; cin.ignore(); getline(cin, n); t->setFullName(n);
            cout << "Новая специализация (" << t->getSpecialization() << "): "; getline(cin, s); t->setSpecialization(s);
            cout << "Обновлено.\n";
        }
        else cout << "Не найдено.\n";
    }
    else if (choice == 3) {
        int id; cout << "ID: "; cin >> id;
        BaseEntity* e = findEntity(id);
        if (e) {
            Bug* b = dynamic_cast<Bug*>(e);
            if (b) {
                string n, d, r, s;
                cout << "Новое имя (" << b->getName() << "): "; cin.ignore(); getline(cin, n); b->setName(n);
                cout << "Новое описание (" << b->getDescription() << "): "; getline(cin, d); b->setDescription(d);
                cout << "Новые шаги (" << b->getReproductionSteps() << "): "; getline(cin, r); b->setReproductionSteps(r);
                cout << "Новый статус (" << b->getStatus() << "): "; getline(cin, s); b->setStatus(s);

                Vulnerability* v = dynamic_cast<Vulnerability*>(e);
                if (v) {
                    string cStr, t;
                    cout << "Новый CVSS (" << v->getCvssScore() << "): "; getline(cin, cStr); v->setCvssScore(stod(cStr));
                    cout << "Новый тип (" << v->getVulnType() << "): "; getline(cin, t); v->setVulnType(t);
                }
                cout << "Обновлено.\n";
            }
        }
        else cout << "Не найдено.\n";
    }
}

void printAll() {
    cout << "\n=== ПРИЛОЖЕНИЯ ===\n";
    for (auto a : applications) a->printInfo();
    cout << "\n=== ТЕСТИРОВЩИКИ ===\n";
    for (auto t : testers) t->printInfo();
    cout << "\n=== БАГИ И УЯЗВИМОСТИ ===\n";
    for (auto e : entities) e->printInfo();
}

void saveToFile() {
    ofstream out("report.txt");
    if (!out) { cout << "Ошибка открытия файла.\n"; return; }

    out << "=== ПРИЛОЖЕНИЯ ===\n";
    for (auto a : applications) a->printInfo(out);
    out << "\n=== ТЕСТИРОВЩИКИ ===\n";
    for (auto t : testers) t->printInfo(out);
    out << "\n=== БАГИ И УЯЗВИМОСТИ ===\n";
    for (auto e : entities) e->printInfo(out);

    out.close();
    cout << "Данные успешно сохранены в report.txt\n";
}

void demoPatterns() {
    cout << "\n--- ДЕМОНСТРАЦИЯ ПАТТЕРНОВ (ЛР №6) ---\n";

    cout << "\n[1] typeid и порядок вызова конструкторов:\n";
    { Vulnerability v; } // Вызовется BaseEntity -> Bug -> Vulnerability

    cout << "\n[2] Простая фабрика (switch):\n";
    BaseEntity* b = new Bug(100, "DemoBug");
    b->printInfo();
    delete b;

    cout << "\n[3] Фабрика с переменным числом аргументов (va_list):\n";
    BaseEntity* vaBug = makeEntityWithVaList(0, 101, "VaListBug", "Desc", 5);
    vaBug->printInfo();
    delete vaBug;

    cout << "\n[4] Фабрика со Spec-объектами:\n";
    VulnSpec vs(102, "SpecVuln", "Desc", 9.5, "CWE-89");
    BaseEntity* specEntity = makeEntityWithSpec(&vs);
    specEntity->printInfo();
    delete specEntity;

    cout << "\n[5] Динамический реестр типов:\n";
    if (entityRegistry.empty()) {
        RegisterEntity(createBugFromRegistry);
        RegisterEntity(createVulnFromRegistry);
    }
    for (int i = 0; i < entityRegistry.size(); ++i) {
        BaseEntity* e = entityRegistry[i].second();
        cout << "  Создан из реестра (ID " << i << "): " << typeid(*e).name() << "\n";
        delete e;
    }

    cout << "\n[6] Полиморфная фабрика (ковариантный возврат):\n";
    Bug demoBug;
    cout << "Баг назначает: ";
    Tester* t1 = demoBug.createAssignedTester();
    t1->printInfo();
    delete t1;

    Vulnerability demoVuln;
    cout << "Уязвимость назначает: ";
    SecurityTester* t2 = demoVuln.createAssignedTester(); // Ковариантный тип!
    t2->printInfo();
    delete t2;
}