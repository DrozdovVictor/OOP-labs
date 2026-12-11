#include <iostream>
#include <iomanip>
#include <fstream> 
#include <algorithm> // для std::sort

#include"Functions.h"

using namespace std;

// Инициализация глобальных переменных
vector<Application> apps;
vector<Tester> testers;

queue<Bug> bugQueue;
stack<Bug> bugStack;
priority_queue<Vulnerability> vulnPQ;

// Вспомогательные функции
int inputInt(const string& prompt) {
    int x;
    cout << prompt;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Ошибка! Введите ЧИСЛО: ";
    }
    cin.ignore();
    return x;
}

string inputStr(const string& prompt) {
    string s;
    do {
        cout << prompt;
        getline(cin, s);
        if (s.empty())
            cout << "Пустая строка недопустима. Повторите ввод.\n";
    } while (s.empty());
    return s;
}

string toLower(string s) {
    for (auto& c : s) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return s;
}

void printSeparator() {
    cout << string(50, '-') << endl;
}

// Хелперы табличного вывода
// Обрезает строку, если она длиннее ширины колонки
string truncate(const string& str, size_t width) {
    if (str.length() <= width) return str;
    if (width <= 3) return str.substr(0, width);
    return str.substr(0, width - 3) + "...";
}

// Универсальная отрисовка таблицы
void drawTable(
    ostream& out,
    const vector<string>& headers,
    const vector<vector<string>>& rows,
    const vector<int>& widths
) {
    // Верхняя рамка
    out << "+";
    for (int w : widths) out << string(w + 2, '-') << "+";
    out << "\n";

    // Заголовки
    out << "|";
    for (size_t i = 0; i < headers.size(); ++i) {
        out << " " << left << setw(widths[i]) << headers[i] << " |";
    }
    out << "\n";

    // Разделитель
    out << "+";
    for (int w : widths) out << string(w + 2, '-') << "+";
    out << "\n";

    // Данные
    if (rows.empty()) {
        out << "|" << left << setw(widths[0] + 2) << " (Нет данных) ";
        for (size_t i = 1; i < widths.size(); ++i) {
            out << "|" << string(widths[i] + 2, ' ');
        }
        out << "|\n";
    }
    else {
        for (const auto& row : rows) {
            out << "|";
            for (size_t i = 0; i < row.size(); ++i) {
                out << " " << left << setw(widths[i]) << truncate(row[i], widths[i]) << " |";
            }
            out << "\n";
        }
    }

    // Нижняя рамка
    out << "+";
    for (int w : widths) out << string(w + 2, '-') << "+";
    out << "\n";
}

// Константы для таблиц
const vector<string> bugHeaders = { "ID", "Название", "Приоритет", "Статус", "Приложение", "Тестировщик" };
const vector<int> bugWidths = { 4, 22, 10, 12, 14, 20 };

const vector<string> vulnHeaders = { "ID", "Название", "Тип", "CVSS", "Статус", "Приложение" };
const vector<int> vulnWidths = { 4, 22, 15, 6, 12, 14 };

// Конвертация объектов в строки для таблицы
vector<string> bugToRow(const Bug& b) {
    return {
        to_string(b.getId()),
        b.getName(),
        b.getPriority(),
        b.getStatus(),
        b.getApplication() ? b.getApplication()->getAppName() : "-",
        b.getAssignedTester() ? b.getAssignedTester()->getFullName() : "-"
    };
}
vector<string> vulnToRow(const Vulnerability& v) {
    return {
        to_string(v.getId()),
        v.getName(),
        v.getVulnType(),
        to_string(v.getCvssScore()).substr(0, 4), // Обрезаем до 4 символов (9.8)
        v.getStatus(),
        v.getApplication() ? v.getApplication()->getAppName() : "-"
    };
}

// Справочники
Application* findAppById(int id) {
    for (auto& a : apps) {
        if (a.getId() == id) return &a;
    }
    return nullptr;
}
Tester* findTesterById(int id) {
    for (auto& t : testers) {
        if (t.getId() == id) return &t;
    }
    return nullptr;
}

// Инициализация тестовыми данными
void initDemoData() {
    // Резервируем память, чтобы указатели не стали невалидными при добавлении
    testers.reserve(10);
    apps.reserve(10);

    // --- ТЕСТИРОВЩИКИ ---
    testers.push_back(Tester(1, "Иванов И.И.", "Manual QA"));
    testers.push_back(Tester(2, "Петров П.П.", "Security QA"));
    testers.push_back(Tester(3, "Сидоров С.С.", "Automation QA"));

    // --- ПРИЛОЖЕНИЯ ---
    apps.push_back(Application(100, "WebShop", "1.2", "Web"));
    apps.push_back(Application(101, "BankApp", "3.0", "Mobile"));

    // --- БАГИ В QUEUE (Очередь на исправление) ---
    bugQueue.push(Bug(1, "Кнопка не реагирует", "Кнопка 'Купить' не работает",
        "High", "Open", "2024-05-01", "1. Открыть карточку\n2. Нажать",
        &apps[0], &testers[0]));

    bugQueue.push(Bug(2, "Падение при запуске", "Крашится без интернета",
        "Critical", "In Progress", "2024-05-03", "1. Отключить сеть\n2. Запустить",
        &apps[1], &testers[1]));

    // --- БАГИ В STACK (Стек последних открытых багов) ---
    // Добавляем в стек те же баги (или новые), чтобы продемонстрировать LIFO
    bugStack.push(Bug(3, "Опечатка в меню", "Текст 'Выход' написан с ошибкой",
        "Low", "Open", "2024-05-04", "1. Посмотреть меню",
        &apps[0], &testers[2]));

    bugStack.push(Bug(4, "Долгая загрузка", "Загрузка главной страницы > 5 сек",
        "Medium", "Open", "2024-05-05", "1. Замерить время",
        &apps[1], &testers[0]));

    // --- УЯЗВИМОСТИ В PRIORITY_QUEUE (Сортировка по CVSS) ---
    // Благодаря перегруженному оператору < в классе Vulnerability,
    // уязвимость с самым высоким CVSS будет на вершине (top)
    vulnPQ.push(Vulnerability(10, "XSS в поиске", "Отраженный XSS",
        "High", "Open", "2024-05-06", "Ввести <script>",
        &apps[0], &testers[1], 6.1, "XSS"));

    vulnPQ.push(Vulnerability(11, "SQL Injection", "Обход авторизации",
        "Critical", "Open", "2024-05-07", "Ввести ' OR 1=1--",
        &apps[1], &testers[1], 9.8, "SQL Injection"));

    vulnPQ.push(Vulnerability(12, "CSRF", "Подделка запроса",
        "Medium", "Open", "2024-05-08", "Отправить форму",
        &apps[0], &testers[2], 4.5, "CSRF"));
}

// Функция для тестирования (временная, чтобы проверить, что данные загрузились)
void testAdapters() {
    cout << "\n=== ТЕСТИРОВАНИЕ АДАПТЕРОВ ===\n";

    cout << "\n[QUEUE] Размер очереди багов: " << bugQueue.size() << endl;
    cout << "[STACK] Размер стека багов: " << bugStack.size() << endl;
    cout << "[PRIORITY_QUEUE] Размер очереди уязвимостей: " << vulnPQ.size() << endl;

    cout << "\nВерхушка PRIORITY_QUEUE (самая опасная уязвимость):\n";
    vulnPQ.top().printInfo();
}

// Вспомогательные функции

// Создание объектов
Bug createBugFromInput() {
    int id = inputInt("  ID бага: ");
    string name = inputStr("  Название: ");
    string desc = inputStr("  Описание: ");
    string prio = inputStr("  Приоритет (Low/Medium/High/Critical): ");
    string stat = inputStr("  Статус (Open/In Progress/Resolved): ");
    string date = inputStr("  Дата обнаружения: ");
    string steps = inputStr("  Шаги воспроизведения: ");

    cout << "  Доступные ID приложений: ";
    for (auto& a : apps) cout << a.getId() << " ";
    cout << endl;
    int appId = inputInt("  ID приложения: ");
    Application* app = findAppById(appId);
    if (!app) cout << "  [!] Приложение не найдено. Будет пусто.\n";

    cout << "  Доступные ID тестировщиков: ";
    for (auto& t : testers) cout << t.getId() << " ";
    cout << endl;
    int tid = inputInt("  ID тестировщика: ");
    Tester* tester = findTesterById(tid);
    if (!tester) cout << "  [!] Тестировщик не найден. Будет пусто.\n";

    return Bug(id, name, desc, prio, stat, date, steps, app, tester);
}
Vulnerability createVulnFromInput() {
    int id = inputInt("  ID уязвимости: ");
    string name = inputStr("  Название: ");
    string desc = inputStr("  Описание: ");
    string prio = inputStr("  Приоритет (Low/Medium/High/Critical): ");
    string stat = inputStr("  Статус (Open/In Progress/Resolved): ");
    string date = inputStr("  Дата обнаружения: ");
    string steps = inputStr("  Шаги воспроизведения: ");

    double cvss;
    while (true) {
        cout << "  CVSS (0.0 - 10.0): ";
        if (cin >> cvss && cvss >= 0.0 && cvss <= 10.0) {
            cin.ignore();
            break;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "  [!] Ошибка! Введите число от 0.0 до 10.0\n";
    }

    string type = inputStr("  Тип уязвимости (SQL Injection/XSS/...): ");

    cout << "  Доступные ID приложений: ";
    for (auto& a : apps) cout << a.getId() << " ";
    cout << endl;
    int appId = inputInt("  ID приложения: ");
    Application* app = findAppById(appId);

    cout << "  Доступные ID тестировщиков: ";
    for (auto& t : testers) cout << t.getId() << " ";
    cout << endl;
    int tid = inputInt("  ID тестировщика: ");
    Tester* tester = findTesterById(tid);

    return Vulnerability(id, name, desc, prio, stat, date, steps, app, tester, cvss, type);
}

// Функции для queue
void addBugToQueue() {
    Bug b = createBugFromInput();
    bugQueue.push(b);
    cout << "Баг добавлен в очередь (QUEUE).\n";
}
void printBugQueue(bool toFile) {
    ostream* out = &cout;
    ofstream fout;
    if (toFile) { fout.open("queue_bugs.txt"); out = &fout; }

    *out << "=== ОЧЕРЕДЬ БАГОВ ===" << endl;

    vector<vector<string>> rows;
    queue<Bug> temp = bugQueue;
    while (!temp.empty()) {
        rows.push_back(bugToRow(temp.front()));
        temp.pop();
    }
    drawTable(*out, bugHeaders, rows, bugWidths);

    if (toFile) { fout.close(); cout << "Сохранено в queue_bugs.txt\n"; }
}

// Функции для stack
void addBugToStack() {
    Bug b = createBugFromInput();
    bugStack.push(b);
    cout << "Баг добавлен в стек (STACK).\n";
}
void printBugStack(bool toFile) {
    ostream* out = &cout;
    ofstream fout;
    if (toFile) { fout.open("stack_bugs.txt"); out = &fout; }

    *out << "=== СТЕК БАГОВ ===" << endl;
    
    vector<vector<string>> rows;
    stack<Bug> temp = bugStack;
    while (!temp.empty()) {
        rows.push_back(bugToRow(temp.top()));
        temp.pop();
    }
    drawTable(*out, bugHeaders, rows, bugWidths);

    if (toFile) { fout.close(); cout << "Сохранено в stack_bugs.txt\n"; }
}

// Функции для priority_queue
void addVulnToPQ() {
    Vulnerability v = createVulnFromInput();
    vulnPQ.push(v);
    cout << "Уязвимость добавлена в очередь с приоритетом (PRIORITY_QUEUE).\n";
}
void printVulnPQ(bool toFile) {
    ostream* out = &cout;
    ofstream fout;
    if (toFile) { fout.open("pq_vulnerabilities.txt"); out = &fout; }

    *out << "=== УЯЗВИМОСТИ ===" << endl;
    
    vector<vector<string>> rows;
    priority_queue<Vulnerability> temp = vulnPQ;
    while (!temp.empty()) {
        rows.push_back(vulnToRow(temp.top()));
        temp.pop();
    }
    drawTable(*out, vulnHeaders, rows, vulnWidths);

    if (toFile) { fout.close(); cout << "Сохранено в pq_vulnerabilities.txt\n"; }
}

// Поиск, сортировка, редактирование и удаление

// Queue
void searchBugInQueue() {
    string key = inputStr("  Введите часть названия для поиска: ");
    string keyLower = toLower(key);

    queue<Bug> temp = bugQueue;
    bool found = false;

    cout << "\n--- Результаты поиска в QUEUE ---\n";

    vector<vector<string>> rows;
    while (!temp.empty()) {
        Bug b = temp.front(); temp.pop();
        if (toLower(b.getName()).find(keyLower) != string::npos) {
            rows.push_back(bugToRow(b));
            found = true;
        }
    }


    if (rows.empty()) cout << "Ничего не найдено.\n";
    else drawTable(cout, bugHeaders, rows, bugWidths);
}
void editBugInQueue() {
    int id = inputInt("  ID бага для редактирования: ");
    queue<Bug> temp;
    bool found = false;

    while (!bugQueue.empty()) {
        Bug b = bugQueue.front(); bugQueue.pop();

        if (!found && b.getId() == id) {
            found = true;
            cout << "\n--- Найден ---\n";
            drawTable(cout, bugHeaders, { bugToRow(b) }, bugWidths);
            cout << "\n  Введите новые данные:\n";

            b.setName(inputStr("  Новое название (" + b.getName() + "): "));
            b.setPriority(inputStr("  Новый приоритет (" + b.getPriority() + "): "));
            b.setStatus(inputStr("  Новый статус (" + b.getStatus() + "): "));

            int tid = inputInt("  Новый ID тестировщика (0 - не менять): ");
            if (tid != 0) {
                Tester* t = findTesterById(tid);
                if (t) b.setAssignedTester(t);
                else cout << "Тестировщик не найден. Поле не изменено.\n";
            }

            cout << "\n--- После редактирования ---\n";
            drawTable(cout, bugHeaders, { bugToRow(b) }, bugWidths);
        }
        temp.push(b);
    }
    bugQueue = temp;

    if (found) cout << "Баг отредактирован.\n";
    else cout << "Баг с таким ID не найден.\n";
}
void removeBugFromQueue() {
    int id = inputInt("  ID бага для удаления: ");
    queue<Bug> temp;
    bool found = false;

    while (!bugQueue.empty()) {
        Bug b = bugQueue.front(); bugQueue.pop();
        if (!found && b.getId() == id) {
            found = true;
            cout << "\n--- Удалён ---\n";
            drawTable(cout, bugHeaders, { bugToRow(b) }, bugWidths);
        }
        else {
            temp.push(b);
        }
    }
    bugQueue = temp;

    if (found) cout << "Баг удалён из очереди.\n";
    else cout << "Баг не найден.\n";
}
void sortBugQueue() {
    cout << "  Сортировка по: 1 - ID | 2 - Приоритету\n";
    int ch = inputInt("  Выбор: ");

    vector<Bug> vec;
    while (!bugQueue.empty()) {
        vec.push_back(bugQueue.front());
        bugQueue.pop();
    }

    if (ch == 1) {
        sort(vec.begin(), vec.end(), [](const Bug& a, const Bug& b) { return a.getId() < b.getId(); });
    }
    else {
        sort(vec.begin(), vec.end(), [](const Bug& a, const Bug& b) { return a.getPriorityWeight() < b.getPriorityWeight(); });
    }

    // Возвращаем в очередь. В queue front() — это ПЕРВЫЙ добавленный элемент.
    // Значит, чтобы на front() оказался наименьший, пушим его первым.
    for (auto& b : vec) bugQueue.push(b);

    cout << "Очередь отсортирована.\n";
}

// Stack
void searchBugInStack() {
    string key = inputStr("  Введите часть названия для поиска: ");
    string keyLower = toLower(key);

    stack<Bug> temp = bugStack;
    bool found = false;

    cout << "\n--- Результаты поиска в STACK ---\n";

    // Собираем все найденные элементы в один вектор rows
    vector<vector<string>> rows;
    while (!temp.empty()) {
        Bug b = temp.top(); temp.pop();
        if (toLower(b.getName()).find(keyLower) != string::npos) {
            rows.push_back(bugToRow(b));
            found = true;
        }
    }

    if (rows.empty()) cout << "Ничего не найдено.\n";
    else drawTable(cout, bugHeaders, rows, bugWidths);
}
void editBugInStack() {
    int id = inputInt("  ID бага для редактирования: ");
    vector<Bug> vec;
    bool found = false;

    while (!bugStack.empty()) { vec.push_back(bugStack.top()); bugStack.pop(); }

    for (auto& b : vec) {
        if (!found && b.getId() == id) {
            found = true;
            cout << "\n--- Найден ---\n";
            drawTable(cout, bugHeaders, { bugToRow(b) }, bugWidths);
            cout << "\n  Введите новые данные:\n";

            b.setName(inputStr("  Новое название (" + b.getName() + "): "));
            b.setPriority(inputStr("  Новый приоритет (" + b.getPriority() + "): "));
            b.setStatus(inputStr("  Новый статус (" + b.getStatus() + "): "));

            cout << "\n--- После редактирования ---\n";
            drawTable(cout, bugHeaders, { bugToRow(b) }, bugWidths);
        }
    }

    for (auto it = vec.rbegin(); it != vec.rend(); ++it) bugStack.push(*it);

    if (found) cout << "Баг отредактирован.\n";
    else cout << "Баг не найден.\n";
}
void removeBugFromStack() {
    int id = inputInt("  ID бага для удаления: ");
    vector<Bug> vec;
    bool found = false;

    while (!bugStack.empty()) { vec.push_back(bugStack.top()); bugStack.pop(); }

    vector<Bug> keep;
    for (auto& b : vec) {
        if (!found && b.getId() == id) {
            found = true;
            cout << "\n--- Удалён ---\n";
            drawTable(cout, bugHeaders, { bugToRow(b) }, bugWidths);
        }
        else {
            keep.push_back(b);
        }
    }

    for (auto it = keep.rbegin(); it != keep.rend(); ++it) bugStack.push(*it);

    if (found) cout << "Баг удалён из стека.\n";
    else cout << "Баг не найден.\n";
}
void sortBugStack() {
    cout << "  Сортировка по: 1 - ID | 2 - Приоритету\n";
    int ch = inputInt("  Выбор: ");

    vector<Bug> vec;
    while (!bugStack.empty()) {
        vec.push_back(bugStack.top());
        bugStack.pop();
    }

    if (ch == 1) {
        sort(vec.begin(), vec.end(), [](const Bug& a, const Bug& b) { return a.getId() < b.getId(); });
    }
    else {
        sort(vec.begin(), vec.end(), [](const Bug& a, const Bug& b) { return a.getPriorityWeight() < b.getPriorityWeight(); });
    }

    // В stack top() — это ПОСЛЕДНИЙ добавленный элемент.
    // Наименьший по сортировке лежит в vec[0] — значит, пушим его ПОСЛЕДНИМ.
    for (auto it = vec.rbegin(); it != vec.rend(); ++it) bugStack.push(*it);

    cout << "Стек отсортирован (на вершине — минимальный).\n";
}

// pq
void searchVulnInPQ() {
    string key = inputStr("  Введите часть названия для поиска: ");
    string keyLower = toLower(key);

    priority_queue<Vulnerability> temp = vulnPQ;
    bool found = false;

    cout << "\n--- Результаты поиска в PRIORITY_QUEUE ---\n";

    // Собираем данные для таблицы
    vector<vector<string>> rows;
    while (!temp.empty()) {
        Vulnerability v = temp.top(); temp.pop();
        if (toLower(v.getName()).find(keyLower) != string::npos) {
            rows.push_back(vulnToRow(v));
            found = true;
        }
    }

    if (rows.empty()) cout << "Ничего не найдено.\n";
    else drawTable(cout, vulnHeaders, rows, vulnWidths);
}
void editVulnInPQ() {
    int id = inputInt("  ID уязвимости для редактирования: ");
    vector<Vulnerability> vec;
    bool found = false;

    while (!vulnPQ.empty()) { vec.push_back(vulnPQ.top()); vulnPQ.pop(); }

    for (auto& v : vec) {
        if (!found && v.getId() == id) {
            found = true;
            cout << "\n--- Найдено ---\n";
            drawTable(cout, vulnHeaders, { vulnToRow(v) }, vulnWidths);
            cout << "\n  Введите новые данные:\n";

            v.setName(inputStr("  Новое название (" + v.getName() + "): "));
            v.setStatus(inputStr("  Новый статус (" + v.getStatus() + "): "));
            v.setPriority(inputStr("  Новый приоритет (" + v.getPriority() + "): "));
            v.setVulnType(inputStr("  Новый тип (" + v.getVulnType() + "): "));

            double cvss;
            while (true) {
                cout << "  Новый CVSS (" << v.getCvssScore() << "): ";
                if (cin >> cvss && cvss >= 0.0 && cvss <= 10.0) { cin.ignore(); break; }
                cin.clear(); cin.ignore(1000, '\n');
                cout << "  [!] Ошибка! Введите число 0.0-10.0\n";
            }
            v.setCvssScore(cvss);

            cout << "\n--- После редактирования ---\n";
            drawTable(cout, vulnHeaders, { vulnToRow(v) }, vulnWidths);
        }
    }

    for (auto& v : vec) vulnPQ.push(v);

    if (found) cout << "Уязвимость отредактирована.\n";
    else cout << "Уязвимость не найдена.\n";
}
void removeVulnFromPQ() {
    int id = inputInt("  ID уязвимости для удаления: ");
    vector<Vulnerability> vec;
    bool found = false;

    while (!vulnPQ.empty()) { vec.push_back(vulnPQ.top()); vulnPQ.pop(); }

    for (auto& v : vec) {
        if (!found && v.getId() == id) {
            found = true;
            cout << "\n--- Удалено ---\n";
            drawTable(cout, vulnHeaders, { vulnToRow(v) }, vulnWidths);
        }
        else {
            vulnPQ.push(v);
        }
    }

    if (found) cout << "Уязвимость удалена.\n";
    else cout << "Уязвимость не найдена.\n";
}