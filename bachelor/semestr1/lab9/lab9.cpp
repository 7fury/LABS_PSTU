#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstdio>
#include <cstring>
#include <clocale>
#include <limits>

using namespace std;

// Структура варианта 22: "Владелец автомобиля".
struct Owner
{
    char fullName[128];   // фамилия, имя, отчество
    char carNumber[32];   // номер автомобиля
    char passport[32];    // номер техпаспорта
    char gaiDept[80];     // отделение регистрации ГАИ
};

void printOwner(const Owner& o, int number)
{
    cout << setw(2) << number << ". " << o.fullName
         << " | авто: " << o.carNumber
         << " | техпаспорт: " << o.passport
         << " | ГАИ: " << o.gaiDept << "\n";
}

void readOwner(Owner& o)
{
    cout << "  ФИО: ";
    cin >> ws;
    cin.getline(o.fullName, sizeof(o.fullName));
    cout << "  Номер автомобиля: ";
    cin >> ws;
    cin.getline(o.carNumber, sizeof(o.carNumber));
    cout << "  Номер техпаспорта: ";
    cin >> ws;
    cin.getline(o.passport, sizeof(o.passport));
    cout << "  Отделение регистрации ГАИ: ";
    cin >> ws;
    cin.getline(o.gaiDept, sizeof(o.gaiDept));
}

// ==================== Ввод-вывод в стиле C ====================

void writeFileC(const char* fileName, const Owner* owners, int count)
{
    FILE* f = fopen(fileName, "wb");
    if (f == nullptr)
    {
        cout << "Ошибка открытия файла " << fileName << " для записи.\n";
        return;
    }
    fwrite(owners, sizeof(Owner), count, f);
    fclose(f);
}

void printFileC(const char* fileName)
{
    FILE* f = fopen(fileName, "rb");
    if (f == nullptr)
    {
        cout << "Ошибка открытия файла " << fileName << " для чтения.\n";
        return;
    }
    Owner o;
    int number = 1;
    while (fread(&o, sizeof(Owner), 1, f) == 1)
        printOwner(o, number++);
    fclose(f);
}

bool deleteFromFileC(const char* fileName, int deleteNumber)
{
    FILE* in = fopen(fileName, "rb");
    if (in == nullptr)
        return false;

    const char* tempName = "owners_c.tmp";
    FILE* out = fopen(tempName, "wb");
    if (out == nullptr)
    {
        fclose(in);
        return false;
    }

    Owner o;
    int number = 1;
    int total = 0;
    bool deleted = false;
    while (fread(&o, sizeof(Owner), 1, in) == 1)
    {
        ++total;
        if (number != deleteNumber)
            fwrite(&o, sizeof(Owner), 1, out);
        else
            deleted = true;
        ++number;
    }
    fclose(in);
    fclose(out);

    if (!deleted || deleteNumber < 1 || deleteNumber > total)
    {
        remove(tempName);
        cout << "Запись с номером " << deleteNumber << " не найдена.\n";
        return false;
    }

    remove(fileName);
    rename(tempName, fileName);
    return true;
}

void appendToFileC(const char* fileName, int K)
{
    FILE* f = fopen(fileName, "ab");
    if (f == nullptr)
    {
        cout << "Ошибка открытия файла для добавления.\n";
        return;
    }
    for (int i = 0; i < K; ++i)
    {
        Owner o;
        cout << "Добавление записи " << i + 1 << " (стиль C):\n";
        readOwner(o);
        fwrite(&o, sizeof(Owner), 1, f);
    }
    fclose(f);
}

// ==================== Ввод-вывод в стиле C++ ====================

void writeFileCpp(const char* fileName, const Owner* owners, int count)
{
    ofstream out(fileName, ios::binary);
    if (!out)
    {
        cout << "Ошибка открытия файла " << fileName << " для записи.\n";
        return;
    }
    for (int i = 0; i < count; ++i)
        out.write(reinterpret_cast<const char*>(&owners[i]), sizeof(Owner));
}

void printFileCpp(const char* fileName)
{
    ifstream in(fileName, ios::binary);
    if (!in)
    {
        cout << "Ошибка открытия файла " << fileName << " для чтения.\n";
        return;
    }
    Owner o;
    int number = 1;
    while (in.read(reinterpret_cast<char*>(&o), sizeof(Owner)))
        printOwner(o, number++);
}

bool deleteFromFileCpp(const char* fileName, int deleteNumber)
{
    ifstream in(fileName, ios::binary);
    if (!in)
        return false;

    const char* tempName = "owners_cpp.tmp";
    ofstream out(tempName, ios::binary);
    if (!out)
        return false;

    Owner o;
    int number = 1;
    int total = 0;
    bool deleted = false;
    while (in.read(reinterpret_cast<char*>(&o), sizeof(Owner)))
    {
        ++total;
        if (number != deleteNumber)
            out.write(reinterpret_cast<const char*>(&o), sizeof(Owner));
        else
            deleted = true;
        ++number;
    }
    in.close();
    out.close();

    if (!deleted || deleteNumber < 1 || deleteNumber > total)
    {
        remove(tempName);
        cout << "Запись с номером " << deleteNumber << " не найдена.\n";
        return false;
    }

    remove(fileName);
    rename(tempName, fileName);
    return true;
}

void appendToFileCpp(const char* fileName, int K)
{
    ofstream out(fileName, ios::binary | ios::app);
    if (!out)
    {
        cout << "Ошибка открытия файла для добавления.\n";
        return;
    }
    for (int i = 0; i < K; ++i)
    {
        Owner o;
        cout << "Добавление записи " << i + 1 << " (стиль C++):\n";
        readOwner(o);
        out.write(reinterpret_cast<const char*>(&o), sizeof(Owner));
    }
}

int main()
{
    setlocale(LC_ALL, ".65001");

    Owner initial[] = {
        {"Иванов Иван Иванович", "А111АА59", "59АА111111", "ГИБДД Ленинского района"},
        {"Петров Пётр Петрович", "В222ВВ59", "59ВВ222222", "МРЭО ГИБДД Перми"},
        {"Сидорова Анна Сергеевна", "Е333ЕЕ59", "59СС333333", "ГИБДД Свердловского района"},
        {"Кузнецов Олег Дмитриевич", "К444КК59", "59КК444444", "ГИБДД Индустриального района"}
    };
    const int initialCount = 4;

    // ---------------- Стиль C ----------------
    cout << "==================== ВВОД-ВЫВОД В СТИЛЕ C ====================\n";
    const char* fileC = "owners_c.dat";
    writeFileC(fileC, initial, initialCount);

    cout << "\nИсходное содержимое файла " << fileC << ":\n";
    printFileC(fileC);

    int deleteNumberC;
    cout << "\nВведите номер удаляемой записи (стиль C): ";
    cin >> deleteNumberC;
    if (deleteFromFileC(fileC, deleteNumberC))
        cout << "Запись с номером " << deleteNumberC << " удалена.\n";

    int Kc;
    cout << "Введите количество добавляемых записей (стиль C): ";
    cin >> Kc;
    appendToFileC(fileC, Kc);

    cout << "\nИзменённое содержимое файла " << fileC << ":\n";
    printFileC(fileC);

    // ---------------- Стиль C++ ----------------
    cout << "\n==================== ВВОД-ВЫВОД В СТИЛЕ C++ ====================\n";
    const char* fileCpp = "owners_cpp.dat";
    writeFileCpp(fileCpp, initial, initialCount);

    cout << "\nИсходное содержимое файла " << fileCpp << ":\n";
    printFileCpp(fileCpp);

    int deleteNumberCpp;
    cout << "\nВведите номер удаляемой записи (стиль C++): ";
    cin >> deleteNumberCpp;
    if (deleteFromFileCpp(fileCpp, deleteNumberCpp))
        cout << "Запись с номером " << deleteNumberCpp << " удалена.\n";

    int Kcpp;
    cout << "Введите количество добавляемых записей (стиль C++): ";
    cin >> Kcpp;
    appendToFileCpp(fileCpp, Kcpp);

    cout << "\nИзменённое содержимое файла " << fileCpp << ":\n";
    printFileCpp(fileCpp);

    return 0;
}
