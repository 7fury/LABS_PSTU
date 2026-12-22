#include <iostream>
#include <iomanip>
#include <fstream>
#include <list>
#include <string>
#include <cstring>
#include <clocale>
#include <limits>

using namespace std;

// ==================== Структура записи и файл ====================

const char* DB_FILE = "phoenix.dat";

struct Employee
{
    char surname[50];
    char name[50];
    char patronymic[50];
    char address[120];
    char phone[24];
    char education[30];
    char department[60];
    bool deleted;
};

typedef list<Employee> Database;

void copyField(char* dest, size_t size, const string& value)
{
    strncpy(dest, value.c_str(), size - 1);
    dest[size - 1] = '\0';
}

Employee makeEmployee(const string& surname, const string& name,
                      const string& patronymic, const string& address,
                      const string& phone, const string& education,
                      const string& department)
{
    Employee e;
    copyField(e.surname, sizeof(e.surname), surname);
    copyField(e.name, sizeof(e.name), name);
    copyField(e.patronymic, sizeof(e.patronymic), patronymic);
    copyField(e.address, sizeof(e.address), address);
    copyField(e.phone, sizeof(e.phone), phone);
    copyField(e.education, sizeof(e.education), education);
    copyField(e.department, sizeof(e.department), department);
    e.deleted = false;
    return e;
}

void printEmployee(const Employee& e, int number)
{
    cout << setw(2) << number << ". " << e.surname << " " << e.name
         << " " << e.patronymic
         << " | адрес: " << e.address
         << " | тел.: " << e.phone
         << " | образование: " << e.education
         << " | подразделение: " << e.department << "\n";
}

int countActive(const Database& db)
{
    int count = 0;
    for (const Employee& e : db)
        if (!e.deleted)
            ++count;
    return count;
}

int countDeleted(const Database& db)
{
    int count = 0;
    for (const Employee& e : db)
        if (e.deleted)
            ++count;
    return count;
}

Database::iterator findByNumber(Database& db, int number)
{
    if (number < 1)
        return db.end();
    int current = 0;
    for (Database::iterator it = db.begin(); it != db.end(); ++it)
    {
        if (it->deleted)
            continue;
        ++current;
        if (current == number)
            return it;
    }
    return db.end();
}

Database::iterator findBySurname(Database& db, const string& surname,
                                 int* activeNumber = nullptr)
{
    int current = 0;
    for (Database::iterator it = db.begin(); it != db.end(); ++it)
    {
        if (it->deleted)
            continue;
        ++current;
        if (strcmp(it->surname, surname.c_str()) == 0)
        {
            if (activeNumber != nullptr)
                *activeNumber = current;
            return it;
        }
    }
    return db.end();
}

// Вставка в список по номеру среди активных записей (1..active+1).
void insertActiveAt(Database& db, int position, const Employee& e)
{
    int active = countActive(db);
    if (position < 1)
        position = 1;
    if (position > active + 1)
        position = active + 1;

    int current = 0;
    Database::iterator it = db.begin();
    for (; it != db.end(); ++it)
    {
        if (!it->deleted)
        {
            if (current + 1 == position)
                break;
            ++current;
        }
    }
    db.insert(it, e);
}

bool sameEmployee(const Employee& a, const Employee& b)
{
    return strcmp(a.surname, b.surname) == 0 &&
           strcmp(a.name, b.name) == 0 &&
           strcmp(a.patronymic, b.patronymic) == 0 &&
           strcmp(a.address, b.address) == 0 &&
           strcmp(a.phone, b.phone) == 0 &&
           strcmp(a.education, b.education) == 0 &&
           strcmp(a.department, b.department) == 0;
}

void compactDeleted(Database& db)
{
    db.remove_if([](const Employee& e) { return e.deleted; });
}

// ==================== Работа с типизированным файлом ====================

bool loadFromFile(Database& db)
{
    ifstream in(DB_FILE, ios::binary);
    if (!in)
        return false;
    db.clear();
    Employee e;
    while (in.read(reinterpret_cast<char*>(&e), sizeof(Employee)))
        db.push_back(e);
    return true;
}

bool saveToFile(const Database& db)
{
    ofstream out(DB_FILE, ios::binary | ios::trunc);
    if (!out)
        return false;
    for (const Employee& e : db)
        out.write(reinterpret_cast<const char*>(&e), sizeof(Employee));
    return static_cast<bool>(out);
}

void createDemoDatabase(Database& db)
{
    db.clear();
    db.push_back(makeEmployee("Иванов", "Иван", "Иванович",
        "ул. Ленина, 10", "+7-900-100-01-01", "высшее", "Бухгалтерия"));
    db.push_back(makeEmployee("Петров", "Пётр", "Петрович",
        "ул. Мира, 5", "+7-900-100-02-02", "среднее", "Отдел продаж"));
    db.push_back(makeEmployee("Иванова", "Мария", "Сергеевна",
        "ул. Победы, 3", "+7-900-100-03-03", "высшее", "Бухгалтерия"));
    db.push_back(makeEmployee("Сидоров", "Олег", "Иванович",
        "ул. Гагарина, 8", "+7-900-100-04-04", "высшее", "ИТ-отдел"));
    db.push_back(makeEmployee("Кузнецова", "Анна", "Дмитриевна",
        "ул. Строителей, 7", "+7-900-100-05-05", "среднее", "Отдел продаж"));
}

// ==================== Ввод и операции меню ====================

void readField(const char* label, char* dest, size_t size)
{
    string value;
    cout << "  " << label << ": ";
    cin >> ws;
    getline(cin, value);
    copyField(dest, size, value);
}

void inputEmployee(Employee& e)
{
    readField("Фамилия", e.surname, sizeof(e.surname));
    readField("Имя", e.name, sizeof(e.name));
    readField("Отчество", e.patronymic, sizeof(e.patronymic));
    readField("Адрес", e.address, sizeof(e.address));
    readField("Телефон", e.phone, sizeof(e.phone));
    readField("Образование (высшее/среднее)", e.education, sizeof(e.education));
    readField("Подразделение", e.department, sizeof(e.department));
    e.deleted = false;
}

void printActive(const Database& db)
{
    int active = countActive(db);
    if (active == 0)
    {
        cout << "  Активных записей нет.\n";
        return;
    }
    int number = 1;
    for (const Employee& e : db)
        if (!e.deleted)
            printEmployee(e, number++);
    int deleted = countDeleted(db);
    if (deleted > 0)
        cout << "  (В файле также есть помеченные как удалённые записи: "
             << deleted << ")\n";
}

void printAllWithMarks(const Database& db)
{
    if (db.empty())
    {
        cout << "  Файл не содержит записей.\n";
        return;
    }
    int number = 1;
    for (const Employee& e : db)
    {
        if (e.deleted)
        {
            cout << "  [УДАЛЕНА] ";
            printEmployee(e, number++);
        }
        else
        {
            cout << "  [АКТИВНА]  ";
            printEmployee(e, number++);
        }
    }
}

void printMenu()
{
    cout << "\n================ ФИРМА «ФЕНИКС»: БАЗА ДАННЫХ ================\n";
    cout << "1. Просмотр активных записей\n";
    cout << "2. Просмотр всех записей с пометками удалённых\n";
    cout << "3. Добавить запись (в начало / в конец / на номер)\n";
    cout << "4. Удалить запись (по номеру / по фамилии)\n";
    cout << "5. Отменить последнее удаление\n";
    cout << "6. Корректировать запись (по номеру / по фамилии)\n";
    cout << "7. Найти сотрудника по первым буквам фамилии (шаблон)\n";
    cout << "8. Сотрудники с высшим образованием в подразделении\n";
    cout << "9. Сохранить изменения в файл\n";
    cout << "0. Выход\n";
    cout << "Выберите действие: ";
}

int main()
{
    setlocale(LC_ALL, ".65001");

    Database db;
    if (!loadFromFile(db))
    {
        cout << "Файл " << DB_FILE << " не найден. Создаются исходные данные.\n";
        createDemoDatabase(db);
        saveToFile(db);
    }
    else
    {
        cout << "Файл " << DB_FILE << " загружен. Активных записей: "
             << countActive(db) << "\n";
    }

    bool hasUndo = false;
    Employee lastDeleted;
    int lastDeletedPosition = 0;

    int choice;
    do
    {
        printMenu();
        if (!(cin >> choice))
            break;

        switch (choice)
        {
        case 1:
            cout << "\n--- Активные записи ---\n";
            printActive(db);
            break;

        case 2:
            cout << "\n--- Все записи файла (с пометками) ---\n";
            printAllWithMarks(db);
            break;

        case 3:
        {
            int mode;
            cout << "Куда добавить: 1 - в начало, 2 - в конец, "
                    "3 - на заданный номер: ";
            cin >> mode;
            int active = countActive(db);
            int position = 0;
            if (mode == 1)
                position = 1;
            else if (mode == 2)
                position = active + 1;
            else if (mode == 3)
            {
                cout << "Введите номер позиции (1.." << active + 1 << "): ";
                cin >> position;
                if (position < 1 || position > active + 1)
                {
                    cout << "Ошибка: недопустимый номер позиции.\n";
                    break;
                }
            }
            else
            {
                cout << "Ошибка: неверный способ добавления.\n";
                break;
            }

            Employee e;
            cout << "Введите данные нового сотрудника:\n";
            inputEmployee(e);
            insertActiveAt(db, position, e);
            cout << "Запись добавлена на позицию " << position << ".\n";
            break;
        }

        case 4:
        {
            int mode;
            cout << "Удалить: 1 - по номеру, 2 - по фамилии: ";
            cin >> mode;
            Database::iterator it = db.end();
            int activeNumber = 0;

            if (mode == 1)
            {
                int number;
                cout << "Введите номер удаляемой записи: ";
                cin >> number;
                it = findByNumber(db, number);
                activeNumber = number;
            }
            else if (mode == 2)
            {
                string surname;
                cout << "Введите фамилию: ";
                cin >> ws;
                getline(cin, surname);
                it = findBySurname(db, surname, &activeNumber);
            }
            else
            {
                cout << "Ошибка: неверный способ удаления.\n";
                break;
            }

            if (it == db.end())
            {
                cout << "Запись не найдена.\n";
                break;
            }

            lastDeleted = *it;
            lastDeletedPosition = activeNumber;
            hasUndo = true;
            it->deleted = true;
            cout << "Запись помечена как удалённая (позиция "
                 << activeNumber << ").\n";

            // Если помеченных записей больше половины файла,
            // выполняем их физическое удаление.
            if (countDeleted(db) * 2 > static_cast<int>(db.size()))
            {
                compactDeleted(db);
                cout << "Помеченных записей больше половины файла — "
                        "выполнено физическое удаление помеченных записей.\n";
            }
            break;
        }

        case 5:
        {
            if (!hasUndo)
            {
                cout << "Нет удаления, которое можно отменить.\n";
                break;
            }
            // Если запись ещё не удалена физически, просто снимаем пометку
            // удаления (сохраняя исходный порядок записей). Если же она была
            // физически удалена при уплотнении, вставляем сохранённую копию.
            bool foundMarked = false;
            for (Database::iterator it = db.begin(); it != db.end(); ++it)
            {
                if (it->deleted && sameEmployee(*it, lastDeleted))
                {
                    it->deleted = false;
                    foundMarked = true;
                    break;
                }
            }
            if (!foundMarked)
            {
                Employee restored = lastDeleted;
                restored.deleted = false;
                insertActiveAt(db, lastDeletedPosition, restored);
            }
            hasUndo = false;
            cout << "Последнее удаление отменено, запись восстановлена.\n";
            break;
        }

        case 6:
        {
            int mode;
            cout << "Корректировать: 1 - по номеру, 2 - по фамилии: ";
            cin >> mode;
            Database::iterator it = db.end();
            if (mode == 1)
            {
                int number;
                cout << "Введите номер записи: ";
                cin >> number;
                it = findByNumber(db, number);
            }
            else if (mode == 2)
            {
                string surname;
                cout << "Введите фамилию: ";
                cin >> ws;
                getline(cin, surname);
                it = findBySurname(db, surname);
            }
            else
            {
                cout << "Ошибка: неверный способ корректировки.\n";
                break;
            }

            if (it == db.end())
            {
                cout << "Запись не найдена.\n";
                break;
            }
            cout << "Текущие данные:\n";
            printEmployee(*it, 0);
            Employee updated;
            cout << "Введите новые данные:\n";
            inputEmployee(updated);
            *it = updated;
            cout << "Запись скорректирована.\n";
            break;
        }

        case 7:
        {
            string prefix;
            cout << "Введите шаблон (первые буквы фамилии): ";
            cin >> ws;
            getline(cin, prefix);
            if (prefix.empty())
            {
                cout << "Ошибка: шаблон не может быть пустым.\n";
                break;
            }
            int found = 0;
            int activeNumber = 0;
            for (const Employee& e : db)
            {
                if (e.deleted)
                    continue;
                ++activeNumber;
                string surname = e.surname;
                if (surname.rfind(prefix, 0) == 0)
                {
                    printEmployee(e, activeNumber);
                    ++found;
                }
            }
            if (found == 0)
                cout << "Сотрудники с такими фамилиями не найдены.\n";
            break;
        }

        case 8:
        {
            string department;
            cout << "Введите название подразделения: ";
            cin >> ws;
            getline(cin, department);
            int found = 0;
            for (const Employee& e : db)
            {
                if (e.deleted)
                    continue;
                if (strcmp(e.department, department.c_str()) == 0 &&
                    strcmp(e.education, "высшее") == 0)
                {
                    cout << "  " << e.surname << " " << e.name << " "
                         << e.patronymic << "\n";
                    ++found;
                }
            }
            if (found == 0)
                cout << "Сотрудников с высшим образованием в указанном "
                        "подразделении не найдено.\n";
            break;
        }

        case 9:
            if (saveToFile(db))
                cout << "Изменения сохранены в файл " << DB_FILE
                     << ". Записей в файле: " << db.size()
                     << " (активных: " << countActive(db) << ").\n";
            else
                cout << "Ошибка записи файла.\n";
            break;

        case 0:
            cout << "Завершение работы. Несохранённые изменения будут "
                    "потеряны.\n";
            break;

        default:
            cout << "Неверный пункт меню.\n";
        }
    } while (choice != 0);

    return 0;
}
