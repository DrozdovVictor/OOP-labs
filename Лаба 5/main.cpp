#include <iostream>
#include<iomanip>
#include <windows.h>

#include "classes.h"
#include "functions.h"

using namespace std;

void menuQueue() {
    int ch;
    do {
        printSeparator();
        cout << "Очередь багов | Размер: "
            << bugQueue.size() << "\n";
        printSeparator();
        cout<< "  1. Добавить баг\n"
            << "  2. Удалить баг по ID\n"
            << "  3. Редактировать баг по ID\n"
            << "  4. Вывести на экран\n"
            << "  5. Сохранить в файл (queue_bugs.txt)\n"
            << "  6. Поиск по названию\n"
            << "  7. Сортировать\n"
            << "  0. Назад в главное меню\n";
        ch = inputInt("Выбор: ");
        switch (ch) {
        case 1: addBugToQueue();       break;
        case 2: removeBugFromQueue();  break;
        case 3: editBugInQueue();      break;
        case 4: printBugQueue();       break;
        case 5: printBugQueue(true);   break;
        case 6: searchBugInQueue();    break;
        case 7: sortBugQueue();        break;
        case 0: break;
        default: cout << "Неверный выбор.\n";
        }
    } while (ch != 0);
}

void menuStack() {
    int ch;
    do {
        printSeparator();
        cout << "Стек багов | Размер: "
            << bugStack.size() << "\n";
        printSeparator();
        cout<< "  1. Добавить баг (на вершину)\n"
            << "  2. Удалить баг по ID\n"
            << "  3. Редактировать баг по ID\n"
            << "  4. Вывести на экран\n"
            << "  5. Сохранить в файл (stack_bugs.txt)\n"
            << "  6. Поиск по названию\n"
            << "  7. Сортировать\n"
            << "  0. Назад в главное меню\n";
        ch = inputInt("Выбор: ");
        switch (ch) {
        case 1: addBugToStack();       break;
        case 2: removeBugFromStack();  break;
        case 3: editBugInStack();      break;
        case 4: printBugStack();       break;
        case 5: printBugStack(true);   break;
        case 6: searchBugInStack();    break;
        case 7: sortBugStack();        break;
        case 0: break;
        default: cout << "Неверный выбор.\n";
        }
    } while (ch != 0);
}

void menuPriorityQueue() {
    int ch;
    do {
        printSeparator();
        cout << "Уязвимости | Размер: "
            << vulnPQ.size() << "\n";
        printSeparator();
        cout<< "  1. Добавить уязвимость\n"
            << "  2. Удалить по ID\n"
            << "  3. Редактировать по ID\n"
            << "  4. Вывести на экран (от самого опасного)\n"
            << "  5. Сохранить в файл (pq_vulnerabilities.txt)\n"
            << "  6. Поиск по названию\n"
            << "  0. Назад в главное меню\n";
        ch = inputInt("Выбор: ");
        switch (ch) {
        case 1: addVulnToPQ();        break;
        case 2: removeVulnFromPQ();   break;
        case 3: editVulnInPQ();       break;
        case 4: printVulnPQ();        break;
        case 5: printVulnPQ(true);    break;
        case 6: searchVulnInPQ();     break;
        case 0: break;
        default: cout << "Неверный выбор.\n";
        }
    } while (ch != 0);
}

// Список приложений и тестировкщиков
void showReference() {
    printSeparator();
    cout << "  СПРАВОЧНИК: ПРИЛОЖЕНИЯ\n";
    printSeparator();
    cout << left << "  " << setw(6) << "ID" << setw(20) << "Название"
        << setw(10) << "Версия" << "Платформа\n";
    cout << "  " << string(50, '-') << "\n";
    for (auto& a : apps) {
        cout << "  " << left << setw(6) << a.getId()
            << setw(20) << a.getAppName()
            << setw(10) << a.getVersion() << "unknown\n";
    }

    printSeparator();
    cout << "  СПРАВОЧНИК: ТЕСТИРОВЩИКИ\n";
    printSeparator();
    cout << left << "  " << setw(6) << "ID" << setw(25) << "ФИО"
        << "Специализация\n";
    cout << "  " << string(50, '-') << "\n";
    for (auto& t : testers) {
        cout << "  " << left << setw(6) << t.getId()
            << setw(25) << t.getFullName()
            << t.getSpecialization() << "\n";
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    initDemoData();

    int ch;
    do {
        cout << "\n=====================================================\n";
        cout << "  УЧЁТ БАГОВ И УЯЗВИМОСТЕЙ\n";
        cout << "=====================================================\n";
        cout << "  1. Очередь багов\n";
        cout << "  2. Стек багов\n";
        cout << "  3. Уязвимости\n";
        cout << "  4. Справочник (приложения и тестировщики)\n";
        cout << "  0. Выход\n";
        ch = inputInt("Выбор: ");

        switch (ch) {
        case 1: menuQueue();         break;
        case 2: menuStack();         break;
        case 3: menuPriorityQueue(); break;
        case 4: showReference();     break;
        case 0: cout << "\nПрограмма завершена. До свидания!\n"; break;
        default: cout << "Неверный выбор.\n";
        }
    } while (ch != 0);

    return 0;
}