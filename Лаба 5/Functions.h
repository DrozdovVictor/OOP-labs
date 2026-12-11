#pragma once
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <iostream>
#include "Classes.h"

// Вспомогательные хранилища для приложений и тестировщиков
extern std::vector<Application> apps;
extern std::vector<Tester> testers;

// Глобальные контейнеры-адаптеры
extern std::queue<Bug> bugQueue;
extern std::stack<Bug> bugStack;
extern std::priority_queue<Vulnerability> vulnPQ;

// Вспомогательные функции ввода
int inputInt(const std::string& prompt);
std::string inputStr(const std::string& prompt);
std::string toLower(std::string s);
void printSeparator();

// Хелперы табличного вывода
void printBugHeader(std::ostream& out);
void printBugRow(std::ostream& out, const Bug& b);
void printVulnHeader(std::ostream& out);
void printVulnRow(std::ostream& out, const Vulnerability& v);

// Инициализация демо-данными
void initDemoData();

// Поиск приложений и тестировщиков по ID
Application* findAppById(int id);
Tester* findTesterById(int id);

// Вспомогательные функции для создания объектов
Bug createBugFromInput();
Vulnerability createVulnFromInput();

// Функции для queue
void addBugToQueue();
void printBugQueue(bool toFile = false);

// Функции для stack
void addBugToStack();
void printBugStack(bool toFile = false);

// Функции для pq
void addVulnToPQ();
void printVulnPQ(bool toFile = false);

// Поиск, сортировка, редактирование и удаление

// Queue
void searchBugInQueue();
void editBugInQueue();
void removeBugFromQueue();
void sortBugQueue();

// Stack
void searchBugInStack();
void editBugInStack();
void removeBugFromStack();
void sortBugStack();

// Priority queue
void searchVulnInPQ();
void editVulnInPQ();
void removeVulnFromPQ();
// Cортировка не нужна, pq сортирует сама
