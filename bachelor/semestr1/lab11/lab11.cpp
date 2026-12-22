#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <random>
#include <cmath>
#include <limits>
#include <locale>
#include <cstdio>
#include <clocale>
#include <algorithm>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

using namespace std;

// ============================================================================
// Лабораторная работа № 11. Поиск данных с помощью хэш-таблиц.
// Вариант № 22.
//
// В таблице 24 методички приведены 5 столбцов:
//   вариант | данные | ключ (string) | хэш-функция | метод рехеширования.
// В таблице описаны варианты 1-20, поэтому вариант 22 отображён на строку 2
// по правилу циклического повторения: (22 - 1) mod 20 + 1 = 2.
// В результате для варианта 22 приняты:
//   данные: ФИО, № счёта, сумма;
//   ключ: № счёта (строка);
//   хэш-функция: H(k) = [M * (k * A mod 1)], A = 0,6180339887498948...;
//   метод рехеширования: метод открытой адресации (линейное опробование).
// ============================================================================

const char* DATA_FILE = "records_lab11.txt";
const long double HASH_A = 0.6180339887498948482L;
const int MIN_RECORDS = 100;
const int EMPTY = 0;
const int OCCUPIED = 1;
const int DELETED = 2;

struct Record
{
    string fio;      // ФИО
    string account;  // № счёта — ключевое поле
    double sum;      // сумма
    bool deleted;    // признак логического удаления

    Record() : sum(0.0), deleted(false) {}
};

struct RecordArray
{
    Record* data;
    int size;

    RecordArray() : data(nullptr), size(0) {}
};

struct HashSlot
{
    int state;       // EMPTY, OCCUPIED или DELETED
    int recordIndex; // индекс записи в динамическом массиве

    HashSlot() : state(EMPTY), recordIndex(-1) {}
};

struct HashTable
{
    int size;
    vector<HashSlot> slots;
    int occupied;

    HashTable() : size(0), occupied(0) {}
};

struct CollisionStats
{
    int M;
    int n;
    int occupied;   // число различных начальных хэш-адресов
    int collisions; // число коллизий хэш-функции
    int maxGroup;   // максимальное число синонимов
    double load;    // коэффициент заполнения n / M
};

// ============================================================================
// Вспомогательные функции
// ============================================================================

string formatSum(double value)
{
    ostringstream out;
    out.imbue(locale::classic());
    out << fixed << setprecision(2) << value;
    return out.str();
}

bool parseNumber(const string& text, double& value)
{
    string s = text;
    for (char& c : s)
        if (c == ',')
            c = '.';
    istringstream in(s);
    in.imbue(locale::classic());
    in >> value;
    return !in.fail();
}

string readLine(const string& prompt)
{
    cout << prompt;
    string line;
    if (!getline(cin, line))
        return string();
    return line;
}

int readInt(const string& prompt, int defaultValue = 0)
{
    string line = readLine(prompt);
    if (line.empty())
        return defaultValue;
    try
    {
        size_t pos = 0;
        int value = stoi(line, &pos);
        return value;
    }
    catch (...)
    {
        return defaultValue;
    }
}

double readDouble(const string& prompt, double defaultValue = 0.0)
{
    string line = readLine(prompt);
    if (line.empty())
        return defaultValue;
    double value = defaultValue;
    if (!parseNumber(line, value))
        return defaultValue;
    return value;
}

bool isPrime(int value)
{
    if (value < 2)
        return false;
    if (value % 2 == 0)
        return value == 2;
    for (int d = 3; d * d <= value; d += 2)
        if (value % d == 0)
            return false;
    return true;
}

// Для открытой адресации размер таблицы должен быть простым и заметно
// превышать число записей. Берём минимальное простое число >= 2n + 1.
int chooseTableSize(int n)
{
    int target = max(17, 2 * n + 1);
    while (!isPrime(target))
        ++target;
    return target;
}

// ============================================================================
// Работа с динамическим массивом и вспомогательным списком
// ============================================================================

void clearArray(RecordArray& array)
{
    delete[] array.data;
    array.data = nullptr;
    array.size = 0;
}

int countDeleted(const list<Record>& records)
{
    int count = 0;
    for (const Record& r : records)
        if (r.deleted)
            ++count;
    return count;
}

int countActive(const list<Record>& records)
{
    return static_cast<int>(records.size()) - countDeleted(records);
}

// Динамический массив содержит только активные (не помеченные удалёнными)
// записи. Именно по нему строятся хэш-таблица и считаются коллизии.
void syncArrayFromList(const list<Record>& records, RecordArray& array)
{
    int active = countActive(records);
    Record* data = (active == 0) ? nullptr : new Record[active];
    int k = 0;
    for (const Record& r : records)
        if (!r.deleted)
            data[k++] = r;
    delete[] array.data;
    array.data = data;
    array.size = active;
}

void printList(const list<Record>& records, const string& title)
{
    cout << "\n" << title << "\n";
    if (records.empty())
    {
        cout << "  Список пуст.\n";
        return;
    }

    int number = 0;
    for (const Record& r : records)
    {
        ++number;
        cout << setw(3) << number << ". " << left << setw(34) << r.fio
             << right << " | счёт: " << r.account
             << " | сумма: " << formatSum(r.sum);
        if (r.deleted)
            cout << "  [УДАЛЕНА]";
        cout << "\n";
    }
    cout << "  Всего записей: " << records.size()
         << ", активных: " << countActive(records)
         << ", помечено удалёнными: " << countDeleted(records) << "\n";
}

bool saveListToFile(const list<Record>& records, const string& fileName)
{
    ofstream out(fileName);
    if (!out)
        return false;

    out << records.size() << "\n";
    for (const Record& r : records)
        out << r.fio << "|" << r.account << "|" << formatSum(r.sum)
            << "|" << (r.deleted ? 1 : 0) << "\n";
    return static_cast<bool>(out);
}

bool saveArrayToFile(const RecordArray& array, const string& fileName)
{
    ofstream out(fileName);
    if (!out)
        return false;

    out << array.size << "\n";
    for (int i = 0; i < array.size; ++i)
        out << array.data[i].fio << "|" << array.data[i].account << "|"
            << formatSum(array.data[i].sum) << "|0\n";
    return static_cast<bool>(out);
}

bool loadFromFile(list<Record>& records, const string& fileName)
{
    ifstream in(fileName);
    if (!in)
        return false;

    string firstLine;
    if (!getline(in, firstLine))
        return false;

    int count = 0;
    {
        istringstream header(firstLine);
        if (!(header >> count) || count < 0)
            return false;
    }

    list<Record> loaded;
    for (int i = 0; i < count; ++i)
    {
        string line;
        if (!getline(in, line))
            return false;

        vector<string> parts;
        size_t start = 0;
        while (true)
        {
            size_t pos = line.find('|', start);
            if (pos == string::npos)
            {
                parts.push_back(line.substr(start));
                break;
            }
            parts.push_back(line.substr(start, pos - start));
            start = pos + 1;
        }
        if (parts.size() < 3)
            return false;

        Record r;
        r.fio = parts[0];
        r.account = parts[1];
        r.deleted = (parts.size() >= 4 && parts[3] == "1");
        if (!parseNumber(parts[2], r.sum))
            r.sum = 0.0;
        loaded.push_back(r);
    }

    records.swap(loaded);
    return true;
}

// ============================================================================
// Формирование набора записей с помощью ДСЧ
// ============================================================================

void generateRecords(list<Record>& records, int count, unsigned seed = 22)
{
    if (count < MIN_RECORDS)
        count = MIN_RECORDS;

    const char* surnames[] = {
        "Иванов", "Петров", "Сидоров", "Смирнов", "Кузнецов",
        "Попов", "Васильев", "Соколов", "Михайлов", "Новиков"};
    const char* names[] = {
        "Иван", "Пётр", "Олег", "Алексей", "Дмитрий",
        "Андрей", "Сергей", "Николай", "Павел", "Максим"};
    const char* patronymics[] = {
        "Иванович", "Петрович", "Сергеевич", "Алексеевич", "Викторович",
        "Николаевич", "Павлович", "Дмитриевич", "Андреевич", "Михайлович"};

    mt19937 rng(seed);
    uniform_int_distribution<int> person(0, 9);
    uniform_int_distribution<int> money(1000, 500000);
    uniform_int_distribution<int> cents(0, 99);
    uniform_int_distribution<unsigned long long> accountDist(1000000000ULL, 9999999999ULL);

    records.clear();
    set<string> usedAccounts;
    for (int i = 0; i < count; ++i)
    {
        Record r;
        r.fio = string(surnames[person(rng)]) + " " + names[person(rng)] + " " +
                patronymics[person(rng)];
        do
        {
            r.account = to_string(accountDist(rng));
        } while (usedAccounts.count(r.account) != 0);
        usedAccounts.insert(r.account);
        r.sum = money(rng) + cents(rng) / 100.0;
        r.deleted = false;
        records.push_back(r);
    }
}

// ============================================================================
// Преобразование ключа и хэш-функция
// ============================================================================

// Ключ — строка. Если она состоит только из цифр, то k — её числовое
// значение. Для произвольной строки используется полиномиальная свёртка.
unsigned long long stringKeyToNumber(const string& key)
{
    bool digitsOnly = !key.empty();
    for (unsigned char c : key)
    {
        if (c < '0' || c > '9')
        {
            digitsOnly = false;
            break;
        }
    }

    if (digitsOnly)
    {
        const unsigned long long MOD = 1000000007ULL;
        unsigned long long value = 0;
        for (char c : key)
        {
            unsigned long long digit = static_cast<unsigned long long>(c - '0');
            if (value > (numeric_limits<unsigned long long>::max() - digit) / 10ULL)
                value = (value * 10ULL + digit) % MOD;
            else
                value = value * 10ULL + digit;
        }
        return value;
    }

    const unsigned long long MOD = 1000000007ULL;
    unsigned long long h = 0;
    for (unsigned char c : key)
        h = (h * 131ULL + static_cast<unsigned long long>(c)) % MOD;
    return h;
}

// H(k) = [M * (k * A mod 1)].
int hashIndex(const string& key, int M)
{
    if (M <= 0)
        return 0;

    unsigned long long k = stringKeyToNumber(key);
    long double x = static_cast<long double>(k) * HASH_A;
    long double fraction = x - floorl(x);
    int index = static_cast<int>(static_cast<long double>(M) * fraction);
    if (index < 0)
        index = 0;
    if (index >= M)
        index = M - 1;
    return index;
}

// ============================================================================
// Хэш-таблица с открытой адресацией и линейным опробованием
// ============================================================================

void initHashTable(HashTable& table, int M)
{
    table.size = M;
    table.slots.assign(M, HashSlot());
    table.occupied = 0;
}

bool insertIntoHashTable(HashTable& table, const Record* records, int n,
                         int recordIndex, int* probeCount = nullptr)
{
    if (table.size <= 0 || records == nullptr ||
        recordIndex < 0 || recordIndex >= n)
        return false;

    int home = hashIndex(records[recordIndex].account, table.size);
    int firstDeleted = -1;
    int probes = 0;

    for (int step = 0; step < table.size; ++step)
    {
        int pos = (home + step) % table.size;
        const HashSlot& slot = table.slots[pos];

        if (slot.state == EMPTY)
        {
            int target = (firstDeleted != -1) ? firstDeleted : pos;
            table.slots[target].state = OCCUPIED;
            table.slots[target].recordIndex = recordIndex;
            ++table.occupied;
            if (probeCount != nullptr)
                *probeCount = probes + 1;
            return true;
        }

        if (slot.state == DELETED)
        {
            if (firstDeleted == -1)
                firstDeleted = pos;
            continue;
        }

        ++probes; // занятая ячейка: потребовалась ещё одна проба
    }

    // Свободных ячеек нет; можно использовать только ячейку с меткой DELETED.
    if (firstDeleted != -1)
    {
        table.slots[firstDeleted].state = OCCUPIED;
        table.slots[firstDeleted].recordIndex = recordIndex;
        ++table.occupied;
        if (probeCount != nullptr)
            *probeCount = probes + 1;
        return true;
    }
    return false;
}

HashTable buildHashTable(const Record* records, int n, int M)
{
    HashTable table;
    initHashTable(table, M);
    for (int i = 0; i < n; ++i)
        insertIntoHashTable(table, records, n, i);
    return table;
}

// Поиск всех записей с заданным ключом. Возвращает индексы в массиве.
vector<int> searchInHashTable(const HashTable& table, const Record* records,
                              int n, const string& key, int& probes)
{
    vector<int> found;
    probes = 0;
    if (table.size <= 0)
        return found;

    int home = hashIndex(key, table.size);
    for (int step = 0; step < table.size; ++step)
    {
        int pos = (home + step) % table.size;
        const HashSlot& slot = table.slots[pos];
        ++probes;

        if (slot.state == EMPTY)
            break;
        if (slot.state == DELETED)
            continue;

        int index = slot.recordIndex;
        if (index >= 0 && index < n && records[index].account == key)
            found.push_back(index);
    }
    return found;
}

void printHashTable(const HashTable& table, const Record* records, int n)
{
    cout << "\n  Размер хэш-таблицы: " << table.size
         << ", занято ячеек: " << table.occupied
         << ", коэффициент заполнения: ";
    if (table.size > 0)
        cout << fixed << setprecision(3)
             << static_cast<double>(table.occupied) / table.size;
    else
        cout << "0.000";
    cout << "\n";

    for (int i = 0; i < table.size; ++i)
    {
        const HashSlot& slot = table.slots[i];
        if (slot.state != OCCUPIED)
            continue;
        int index = slot.recordIndex;
        if (index < 0 || index >= n)
            continue;
        cout << "  [" << setw(3) << i << "] -> запись " << setw(3) << index + 1
             << ": " << records[index].account
             << "  (" << records[index].fio << ")\n";
    }
}

// Коллизия по определению из методички — совпадение значений хэш-функции
// для разных ключей. Поэтому считаем число ключей с одинаковым начальным
// хэш-адресом. Для M < n таблица открытой адресации физически не может
// вместить все записи; этот расчёт характеризует качество хэш-функции.
CollisionStats analyzeCollisions(const Record* records, int n, int M)
{
    CollisionStats stats = {M, n, 0, 0, 0, 0.0};
    if (M <= 0)
        return stats;

    vector<int> counts(M, 0);
    for (int i = 0; i < n; ++i)
        counts[hashIndex(records[i].account, M)]++;

    for (int count : counts)
    {
        if (count > 0)
            ++stats.occupied;
        if (count > 1)
            stats.collisions += count - 1;
        if (count > stats.maxGroup)
            stats.maxGroup = count;
    }
    stats.load = static_cast<double>(n) / M;
    return stats;
}

void printCollisionAnalysis(const Record* records, int n)
{
    if (records == nullptr || n == 0)
    {
        cout << "  Массив записей пуст — анализировать нечего.\n";
        return;
    }

    const int sizes[] = {40, 75, 90};
    cout << "\n  Записей в массиве: " << n << "\n";
    cout << "  +--------+------------+------------+----------------+-------------+\n";
    cout << "  | M      | занято     | коллизий   | макс. синонимов| заполнение  |\n";
    cout << "  +--------+------------+------------+----------------+-------------+\n";
    for (int M : sizes)
    {
        CollisionStats s = analyzeCollisions(records, n, M);
        cout << "  | " << setw(6) << s.M
             << " | " << setw(10) << s.occupied
             << " | " << setw(10) << s.collisions
             << " | " << setw(14) << s.maxGroup
             << " | " << setw(11) << fixed << setprecision(3) << s.load << " |\n";
    }
    cout << "  +--------+------------+------------+----------------+-------------+\n";
}

// ============================================================================
// Операции над вспомогательным списком
// ============================================================================

void addToBeginning(list<Record>& records, const Record& r)
{
    records.push_front(r);
}

void addToEnd(list<Record>& records, const Record& r)
{
    records.push_back(r);
}

bool insertAtPosition(list<Record>& records, int position, const Record& r)
{
    if (position < 1 || position > static_cast<int>(records.size()) + 1)
        return false;
    auto it = records.begin();
    advance(it, position - 1);
    records.insert(it, r);
    return true;
}

bool markDeletedByNumber(list<Record>& records, int number)
{
    if (number < 1 || number > static_cast<int>(records.size()))
        return false;
    auto it = records.begin();
    advance(it, number - 1);
    if (it->deleted)
        return false;
    it->deleted = true;
    return true;
}

int markDeletedByKey(list<Record>& records, const string& key)
{
    int count = 0;
    for (Record& r : records)
    {
        if (!r.deleted && r.account == key)
        {
            r.deleted = true;
            ++count;
        }
    }
    return count;
}

bool needPurge(const list<Record>& records)
{
    int deleted = countDeleted(records);
    return deleted > 0 && deleted * 2 > static_cast<int>(records.size());
}

int purgeDeleted(list<Record>& records)
{
    int before = static_cast<int>(records.size());
    records.remove_if([](const Record& r) { return r.deleted; });
    return before - static_cast<int>(records.size());
}

bool correctByNumber(list<Record>& records, int number,
                     const string& fio, const string& account, double sum)
{
    if (number < 1 || number > static_cast<int>(records.size()))
        return false;
    auto it = records.begin();
    advance(it, number - 1);
    if (it->deleted)
        return false;
    it->fio = fio;
    it->account = account;
    it->sum = sum;
    return true;
}

int correctByKey(list<Record>& records, const string& oldKey,
                 const string& fio, const string& newKey, double sum)
{
    int count = 0;
    for (Record& r : records)
    {
        if (!r.deleted && r.account == oldKey)
        {
            r.fio = fio;
            r.account = newKey;
            r.sum = sum;
            ++count;
        }
    }
    return count;
}

bool undoLastDelete(list<Record>& records, vector<list<Record>>& undoStack)
{
    if (undoStack.empty())
        return false;
    records = undoStack.back();
    undoStack.pop_back();
    return true;
}

// ============================================================================
// Обновление массива и хэш-таблицы после изменения списка
// ============================================================================

void refreshStructures(const list<Record>& records, RecordArray& array,
                       HashTable& table)
{
    syncArrayFromList(records, array);
    initHashTable(table, chooseTableSize(array.size));
    for (int i = 0; i < array.size; ++i)
        insertIntoHashTable(table, array.data, array.size, i);
}

// ============================================================================
// Меню программы
// ============================================================================

void printMenu(const list<Record>& records)
{
    cout << "\n========== Лабораторная работа № 11 (вариант 22) ==========\n";
    cout << "Данные: ФИО, № счёта, сумма. Ключ: № счёта.\n";
    cout << "Хэш-функция: H(k) = [M * (k * A mod 1)], A = 0.6180339887498948\n";
    cout << "Метод рехеширования: открытая адресация, линейное опробование\n";
    cout << "Записей в списке: " << records.size()
         << ", активных: " << countActive(records)
         << ", помечено удалёнными: " << countDeleted(records) << "\n";
    cout << " 1. Сформировать динамический массив (не менее 100 записей)\n";
    cout << " 2. Показать список записей\n";
    cout << " 3. Сохранить массив в файл\n";
    cout << " 4. Загрузить массив из файла\n";
    cout << " 5. Добавить запись (в начало / в конец / на позицию)\n";
    cout << " 6. Удалить запись (по номеру / по ключу)\n";
    cout << " 7. Отменить последнее удаление\n";
    cout << " 8. Корректировать запись (по номеру / по ключу)\n";
    cout << " 9. Сохранить изменения из списка в файл\n";
    cout << "10. Поиск по ключу с помощью хэш-таблицы\n";
    cout << "11. Подсчитать коллизии при M = 40, 75, 90\n";
    cout << "12. Показать текущую хэш-таблицу\n";
    cout << " 0. Выход\n";
}

Record inputRecord()
{
    Record r;
    r.fio = readLine("Введите ФИО: ");
    r.account = readLine("Введите № счёта (строка): ");
    r.sum = readDouble("Введите сумму: ", 0.0);
    r.deleted = false;
    return r;
}

bool validRecord(const Record& r)
{
    return !r.fio.empty() && !r.account.empty();
}

// ============================================================================
// Тесты функций (запуск: lab11.exe --tests)
// ============================================================================

int testsPassed = 0;
int testsTotal = 0;

void checkTest(bool condition, const string& name, const string& detail)
{
    ++testsTotal;
    if (condition)
    {
        ++testsPassed;
        cout << "PASS  " << name << " — " << detail << "\n";
    }
    else
    {
        cout << "FAIL  " << name << " — " << detail << "\n";
    }
}

Record testRecord(const string& fio, const string& account, double sum)
{
    Record r;
    r.fio = fio;
    r.account = account;
    r.sum = sum;
    r.deleted = false;
    return r;
}

void runTests()
{
    cout << "================ ТЕСТЫ ФУНКЦИЙ =================\n";

    // 1. Преобразование ключа и диапазон хэш-адресов.
    checkTest(stringKeyToNumber("4081781000") == 4081781000ULL,
              "stringKeyToNumber", "4081781000 -> 4081781000");
    checkTest(stringKeyToNumber("ABC") > 0 && stringKeyToNumber("ABC") == stringKeyToNumber("ABC"),
              "stringKeyToNumber", "нецифровой ключ преобразуется детерминированно");
    bool hashRange = true;
    for (int i = 0; i < 100; ++i)
    {
        string key = to_string(1000000000ULL + i);
        int h = hashIndex(key, 40);
        if (h < 0 || h >= 40)
            hashRange = false;
    }
    checkTest(hashRange, "hashIndex", "все адреса принадлежат [0; M-1]");
    checkTest(hashIndex("12345", 40) == hashIndex("12345", 40),
              "hashIndex", "одинаковый ключ даёт одинаковый адрес");

    // 2. Вставка в таблицу открытой адресации и поиск.
    {
        const int n = 5;
        Record data[n] = {
            testRecord("Иванов Иван Иванович", "1000000001", 1000.00),
            testRecord("Петров Пётр Петрович", "1000000002", 2000.00),
            testRecord("Сидоров Олег Иванович", "1000000003", 3000.00),
            testRecord("Смирнов Алексей Петрович", "1000000004", 4000.00),
            testRecord("Кузнецов Дмитрий Олегович", "1000000005", 5000.00)};
        HashTable table = buildHashTable(data, n, 7);
        checkTest(table.occupied == n, "buildHashTable",
                  "в таблицу M = 7 вставлены все 5 записей");
        int probes = 0;
        vector<int> found = searchInHashTable(table, data, n, "1000000003", probes);
        checkTest(found.size() == 1 && data[found[0]].account == "1000000003",
                  "searchInHashTable", "ключ 1000000003 найден");
        found = searchInHashTable(table, data, n, "9999999999", probes);
        checkTest(found.empty(), "searchInHashTable", "отсутствующий ключ не найден");
    }

    // 3. Коллизии при M = 40, 75, 90.
    {
        list<Record> records;
        generateRecords(records, 120, 22);
        RecordArray array;
        syncArrayFromList(records, array);
        CollisionStats s40 = analyzeCollisions(array.data, array.size, 40);
        CollisionStats s75 = analyzeCollisions(array.data, array.size, 75);
        CollisionStats s90 = analyzeCollisions(array.data, array.size, 90);
        bool ok = s40.occupied + s40.collisions == 120 &&
                  s75.occupied + s75.collisions == 120 &&
                  s90.occupied + s90.collisions == 120 &&
                  s40.maxGroup >= 1 && s75.maxGroup >= 1 && s90.maxGroup >= 1;
        checkTest(ok, "analyzeCollisions",
                  "для M = 40, 75, 90 сумма занятых и коллизий равна 120");
        cout << "      M=40: занято " << s40.occupied << ", коллизий " << s40.collisions
             << ", максимум синонимов " << s40.maxGroup << "\n";
        cout << "      M=75: занято " << s75.occupied << ", коллизий " << s75.collisions
             << ", максимум синонимов " << s75.maxGroup << "\n";
        cout << "      M=90: занято " << s90.occupied << ", коллизий " << s90.collisions
             << ", максимум синонимов " << s90.maxGroup << "\n";
        clearArray(array);
    }

    // 4. Формирование, сохранение и загрузка.
    {
        list<Record> records;
        generateRecords(records, 120, 22);
        bool generated = records.size() == 120 && countDeleted(records) == 0;
        checkTest(generated, "generateRecords", "сформировано 120 активных записей");
        set<string> accounts;
        bool unique = true;
        for (const Record& r : records)
        {
            if (r.account.size() != 10 || r.fio.empty())
                unique = false;
            if (!accounts.insert(r.account).second)
                unique = false;
        }
        checkTest(unique, "generateRecords",
                  "все № счёта уникальны и состоят из 10 цифр");

        const string testFile = "records_lab11_test.txt";
        bool saved = saveListToFile(records, testFile);
        list<Record> loaded;
        bool loadedOk = loadFromFile(loaded, testFile);
        bool same = saved && loadedOk && loaded.size() == records.size();
        if (same)
        {
            auto a = records.begin();
            auto b = loaded.begin();
            while (a != records.end() && b != loaded.end())
            {
                if (a->fio != b->fio || a->account != b->account ||
                    fabs(a->sum - b->sum) > 1e-9 || a->deleted != b->deleted)
                {
                    same = false;
                    break;
                }
                ++a;
                ++b;
            }
        }
        checkTest(same, "saveListToFile / loadFromFile",
                  "список сохраняется и загружается без потерь");
        remove(testFile.c_str());
    }

    // 5. Добавление в начало, в конец и на позицию.
    {
        list<Record> records;
        addToBeginning(records, testRecord("A", "1", 1.0));
        addToEnd(records, testRecord("B", "2", 2.0));
        addToBeginning(records, testRecord("C", "3", 3.0));
        bool first = records.size() == 3 && records.front().fio == "C" &&
                     records.back().fio == "B";
        checkTest(first, "addToBeginning / addToEnd",
                  "порядок после добавления: C, A, B");
        bool inserted = insertAtPosition(records, 2, testRecord("X", "4", 4.0));
        auto it = records.begin();
        advance(it, 1);
        checkTest(inserted && records.size() == 4 && it->fio == "X",
                  "insertAtPosition", "X вставлен на позицию 2");
        checkTest(!insertAtPosition(records, 0, testRecord("Y", "5", 5.0)) &&
                  !insertAtPosition(records, 99, testRecord("Y", "5", 5.0)),
                  "insertAtPosition", "некорректная позиция отклонена");
    }

    // 6. Логическое удаление, автоматическая очистка и отмена.
    {
        list<Record> records;
        for (int i = 1; i <= 5; ++i)
            addToEnd(records, testRecord("Запись" + to_string(i), to_string(1000 + i), i * 100.0));

        vector<list<Record>> undoStack;
        undoStack.push_back(records);
        bool deletedOne = markDeletedByNumber(records, 2);
        bool marked = deletedOne && countDeleted(records) == 1 && records.size() == 5;
        checkTest(marked, "markDeletedByNumber",
                  "запись № 2 помечена удалённой, физически ещё хранится");

        undoStack.push_back(records);
        bool deletedTwo = markDeletedByKey(records, "1003") == 1;
        undoStack.push_back(records);
        bool deletedThree = markDeletedByNumber(records, 4);
        bool purgeNeeded = needPurge(records);
        int purged = purgeNeeded ? purgeDeleted(records) : 0;
        checkTest(deletedTwo && deletedThree && purgeNeeded && purged == 3 &&
                  records.size() == 2,
                  "purgeDeleted", "после превышения половины удалено 3 записи");

        bool undone = undoLastDelete(records, undoStack);
        checkTest(undone && records.size() == 5 && countDeleted(records) == 2,
                  "undoLastDelete", "отменено последнее удаление, восстановлено 5 записей");
    }

    // 7. Корректировка по номеру и по ключу.
    {
        list<Record> records;
        addToEnd(records, testRecord("Первый", "111", 1.0));
        addToEnd(records, testRecord("Второй", "222", 2.0));
        bool byNumber = correctByNumber(records, 1, "Первый новый", "333", 3.0);
        auto it = records.begin();
        checkTest(byNumber && it->fio == "Первый новый" && it->account == "333" &&
                  fabs(it->sum - 3.0) < 1e-9,
                  "correctByNumber", "запись № 1 изменена");
        int byKey = correctByKey(records, "222", "Второй новый", "444", 4.0);
        checkTest(byKey == 1 && records.back().fio == "Второй новый" &&
                  records.back().account == "444",
                  "correctByKey", "запись с ключом 222 изменена");
    }

    // 8. Синхронизация массива и таблицы после удаления.
    {
        list<Record> records;
        for (int i = 1; i <= 5; ++i)
            addToEnd(records, testRecord("Запись" + to_string(i), to_string(2000 + i), i));
        RecordArray array;
        HashTable table;
        refreshStructures(records, array, table);
        bool before = array.size == 5 && table.occupied == 5;
        markDeletedByNumber(records, 3);
        refreshStructures(records, array, table);
        int probes = 0;
        vector<int> foundDeleted = searchInHashTable(table, array.data, array.size,
                                                      "2003", probes);
        vector<int> foundActive = searchInHashTable(table, array.data, array.size,
                                                     "2004", probes);
        checkTest(before && array.size == 4 && table.occupied == 4 &&
                  foundDeleted.empty() && foundActive.size() == 1,
                  "refreshStructures",
                  "удалённая запись исключена из массива и хэш-таблицы");
        clearArray(array);
    }

    cout << "\nИТОГ: пройдено " << testsPassed << " из " << testsTotal << " проверок.\n";
}

// ============================================================================
// Точка входа
// ============================================================================

int main(int argc, char* argv[])
{
    setlocale(LC_ALL, ".65001");
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    if (argc > 1 && string(argv[1]) == "--tests")
    {
        runTests();
        return 0;
    }

    list<Record> records;
    vector<list<Record>> undoStack;
    RecordArray array;
    HashTable table;
    initHashTable(table, chooseTableSize(0));

    int choice = -1;
    do
    {
        printMenu(records);
        choice = readInt("Выберите действие: ", -1);

        switch (choice)
        {
        case 1:
        {
            int count = readInt("Введите количество записей (не менее 100): ", 120);
            if (count < MIN_RECORDS)
            {
                cout << "Количество увеличено до " << MIN_RECORDS << ".\n";
                count = MIN_RECORDS;
            }
            generateRecords(records, count, 22);
            undoStack.clear();
            refreshStructures(records, array, table);
            bool saved = saveListToFile(records, DATA_FILE);
            cout << "Сформирован динамический массив из " << records.size()
                 << " записей. Размер хэш-таблицы: " << table.size << ".\n";
            if (saved)
                cout << "Массив сохранён в файл " << DATA_FILE << ".\n";
            else
                cout << "Не удалось сохранить файл " << DATA_FILE << ".\n";
            break;
        }
        case 2:
            printList(records, "Текущий список записей:");
            break;
        case 3:
        {
            syncArrayFromList(records, array);
            if (saveArrayToFile(array, DATA_FILE))
                cout << "Динамический массив (" << array.size
                     << " активных записей) сохранён в файл " << DATA_FILE << ".\n";
            else
                cout << "Ошибка сохранения файла.\n";
            break;
        }
        case 4:
            if (loadFromFile(records, DATA_FILE))
            {
                undoStack.clear();
                refreshStructures(records, array, table);
                cout << "Список загружен из файла " << DATA_FILE
                     << ". Записей: " << records.size()
                     << ", активных: " << countActive(records) << ".\n";
            }
            else
                cout << "Ошибка загрузки файла " << DATA_FILE << ".\n";
            break;
        case 5:
        {
            int mode = readInt("Добавить: 1 - в начало, 2 - в конец, 3 - на позицию: ", 2);
            Record r = inputRecord();
            if (!validRecord(r))
            {
                cout << "Ошибка: ФИО и № счёта не могут быть пустыми.\n";
                break;
            }
            if (mode == 1)
            {
                addToBeginning(records, r);
                cout << "Запись добавлена в начало списка.\n";
            }
            else if (mode == 2)
            {
                addToEnd(records, r);
                cout << "Запись добавлена в конец списка.\n";
            }
            else if (mode == 3)
            {
                int position = readInt("Введите позицию (1.." +
                                           to_string(records.size() + 1) + "): ",
                                       1);
                if (insertAtPosition(records, position, r))
                    cout << "Запись добавлена на позицию " << position << ".\n";
                else
                    cout << "Ошибка: неверная позиция.\n";
            }
            else
            {
                cout << "Ошибка: неверный режим добавления.\n";
                break;
            }
            refreshStructures(records, array, table);
            cout << "Всего записей: " << records.size()
                 << ". Для записи изменений в файл выберите пункт 9.\n";
            break;
        }
        case 6:
        {
            if (records.empty())
            {
                cout << "Список пуст.\n";
                break;
            }
            int mode = readInt("Удалить: 1 - по номеру, 2 - по ключу (№ счёта): ", 1);
            list<Record> snapshot = records;
            int removed = 0;
            if (mode == 1)
            {
                int number = readInt("Введите номер записи: ", 0);
                removed = markDeletedByNumber(records, number) ? 1 : 0;
            }
            else if (mode == 2)
            {
                string key = readLine("Введите № счёта: ");
                removed = markDeletedByKey(records, key);
            }
            else
            {
                cout << "Ошибка: неверный режим удаления.\n";
                break;
            }

            if (removed == 0)
            {
                cout << "Запись не найдена или уже помечена удалённой.\n";
                break;
            }

            undoStack.push_back(snapshot);
            cout << "Помечено удалёнными записей: " << removed << ".\n";
            if (needPurge(records))
            {
                int purged = purgeDeleted(records);
                cout << "Помеченных записей больше половины списка — "
                        "выполнена физическая очистка: удалено "
                     << purged << " записей.\n";
            }
            refreshStructures(records, array, table);
            cout << "Осталось записей: " << records.size()
                 << ", активных: " << countActive(records) << ".\n";
            break;
        }
        case 7:
            if (undoLastDelete(records, undoStack))
            {
                refreshStructures(records, array, table);
                cout << "Последнее удаление отменено. Записей: " << records.size()
                     << ", активных: " << countActive(records) << ".\n";
            }
            else
                cout << "Нет операций удаления для отмены.\n";
            break;
        case 8:
        {
            if (records.empty())
            {
                cout << "Список пуст.\n";
                break;
            }
            int mode = readInt("Корректировать: 1 - по номеру, 2 - по ключу: ", 1);
            Record r = inputRecord();
            if (!validRecord(r))
            {
                cout << "Ошибка: ФИО и № счёта не могут быть пустыми.\n";
                break;
            }
            if (mode == 1)
            {
                int number = readInt("Введите номер записи: ", 0);
                if (correctByNumber(records, number, r.fio, r.account, r.sum))
                {
                    refreshStructures(records, array, table);
                    cout << "Запись № " << number << " изменена.\n";
                }
                else
                    cout << "Ошибка: запись не найдена или помечена удалённой.\n";
            }
            else if (mode == 2)
            {
                string key = readLine("Введите старый № счёта: ");
                int changed = correctByKey(records, key, r.fio, r.account, r.sum);
                if (changed > 0)
                {
                    refreshStructures(records, array, table);
                    cout << "Изменено записей: " << changed << ".\n";
                }
                else
                    cout << "Записи с указанным ключом не найдены.\n";
            }
            else
                cout << "Ошибка: неверный режим корректировки.\n";
            break;
        }
        case 9:
            if (saveListToFile(records, DATA_FILE))
                cout << "Изменения сохранены в файл " << DATA_FILE
                     << ". Записей: " << records.size() << ".\n";
            else
                cout << "Ошибка сохранения файла.\n";
            break;
        case 10:
        {
            if (array.size == 0)
            {
                cout << "Нет активных записей. Сформируйте или загрузите массив.\n";
                break;
            }
            string key = readLine("Введите искомый № счёта: ");
            int probes = 0;
            vector<int> found = searchInHashTable(table, array.data, array.size,
                                                  key, probes);
            int home = hashIndex(key, table.size);
            cout << "  Ключ \"" << key << "\" -> начальный хэш-адрес " << home
                 << ", просмотрено ячеек: " << probes << "\n";
            if (found.empty())
            {
                cout << "  Записи с указанным ключом не найдены.\n";
            }
            else
            {
                for (int index : found)
                {
                    cout << "  Найдено: " << array.data[index].fio
                         << " | счёт: " << array.data[index].account
                         << " | сумма: " << formatSum(array.data[index].sum) << "\n";
                }
                cout << "  Найдено записей: " << found.size() << "\n";
            }
            break;
        }
        case 11:
            if (array.size == 0)
                cout << "Нет активных записей для анализа коллизий.\n";
            else
                printCollisionAnalysis(array.data, array.size);
            break;
        case 12:
            if (array.size == 0)
                cout << "Хэш-таблица пуста.\n";
            else
                printHashTable(table, array.data, array.size);
            break;
        case 0:
            cout << "Завершение работы.\n";
            break;
        default:
            cout << "Неверный пункт меню.\n";
            break;
        }
    } while (choice != 0);

    clearArray(array);
    return 0;
}
