#include <iostream>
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

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int choice;
    while (true) {
        cout << "\n=== ГЛАВНОЕ МЕНЮ ===\n";
        cout << "1. Добавить объект\n";
        cout << "2. Удалить объект\n";
        cout << "3. Редактировать объект\n";
        cout << "4. Вывести все объекты на экран\n";
        cout << "5. Сохранить все объекты в файл\n";
        cout << "6. Демонстрация паттернов (ЛР №6)\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1: {
            cout << "1. Application\n2. Tester\n3. Bug\n4. Vulnerability\nВыбор: ";
            int c; cin >> c;
            if (c == 1) addApplication();
            else if (c == 2) addTester();
            else if (c == 3) addBug();
            else if (c == 4) addVulnerability();
            break;
        }
        case 2: deleteObject(); break;
        case 3: editObject(); break;
        case 4: printAll(); break;
        case 5: saveToFile(); break;
        case 6: demoPatterns(); break;
        default: cout << "Неверный выбор.\n";
        }
    }

    // Очистка памяти перед выходом
    for (auto e : entities) delete e;
    for (auto a : applications) delete a;
    for (auto t : testers) delete t;

    cout << "Выход из программы.\n";
    return 0;
}