#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <clocale>
#include <limits>

using namespace std;

const int MAX_1D = 1000;
const int MAX_ROWS = 100;
const int MAX_COLS = 100;

// ---------- Одномерный динамический массив ----------

void printArray(const int* a, int n)
{
    if (a == nullptr || n == 0)
    {
        cout << "  (массив пуст)\n";
        return;
    }
    for (int i = 0; i < n; ++i)
        cout << setw(5) << a[i];
    cout << "\n";
}

int* createArray(int n)
{
    int* a = new int[n];
    for (int i = 0; i < n; ++i)
        a[i] = rand() % 41 - 20; // случайные числа из [-20; 20]
    return a;
}

// Удалить все чётные элементы (по значению).
// Возвращает false, если массив пуст.
bool deleteEvenElements(int*& a, int& n)
{
    if (a == nullptr || n == 0)
        return false;

    int oddCount = 0;
    for (int i = 0; i < n; ++i)
        if (a[i] % 2 != 0)
            ++oddCount;

    if (oddCount == n)
    {
        cout << "  Чётных элементов нет, массив не изменён.\n";
        return true;
    }

    if (oddCount == 0)
    {
        delete[] a;
        a = nullptr;
        n = 0;
        cout << "  Все элементы были чётными и удалены. Массив пуст.\n";
        return true;
    }

    int* b = new int[oddCount];
    int k = 0;
    for (int i = 0; i < n; ++i)
        if (a[i] % 2 != 0)
            b[k++] = a[i];

    delete[] a;
    a = b;
    n = oddCount;
    cout << "  Удалены все чётные элементы. Осталось элементов: " << n << "\n";
    return true;
}

// ---------- Двумерный динамический массив ----------

int** createMatrix(int rows, int cols)
{
    int** mat = new int*[rows];
    for (int i = 0; i < rows; ++i)
    {
        mat[i] = new int[cols];
        for (int j = 0; j < cols; ++j)
            mat[i][j] = rand() % 41 - 20;
    }
    return mat;
}

void printMatrix(int** mat, int rows, int cols)
{
    if (mat == nullptr || rows == 0)
    {
        cout << "  (матрица не сформирована)\n";
        return;
    }
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
            cout << setw(5) << mat[i][j];
        cout << "\n";
    }
}

void freeMatrix(int** mat, int rows)
{
    if (mat == nullptr)
        return;
    for (int i = 0; i < rows; ++i)
        delete[] mat[i];
    delete[] mat;
}

// Добавить K строк, начиная со строки с номером N (нумерация с 1,
// N = rows + 1 означает добавление в конец).
// Возвращает false при некорректных параметрах.
bool addRows(int**& mat, int& rows, int cols, int K, int N)
{
    if (mat == nullptr || rows <= 0)
        return false;
    if (K <= 0 || N < 1 || N > rows + 1)
        return false;
    if (rows + K > MAX_ROWS)
        return false;

    // Если добавляем в конец, можно сразу увеличить массив строк.
    if (N == rows + 1)
    {
        int** newMat = new int*[rows + K];
        for (int i = 0; i < rows; ++i)
            newMat[i] = mat[i];
        for (int i = 0; i < K; ++i)
        {
            newMat[rows + i] = new int[cols];
            for (int j = 0; j < cols; ++j)
                newMat[rows + i][j] = rand() % 41 - 20;
        }
        delete[] mat;
        mat = newMat;
        rows += K;
        return true;
    }

    int** newMat = new int*[rows + K];
    int dst = 0;

    for (int i = 0; i < N - 1; ++i)
        newMat[dst++] = mat[i];

    for (int i = 0; i < K; ++i)
    {
        newMat[dst] = new int[cols];
        for (int j = 0; j < cols; ++j)
            newMat[dst][j] = rand() % 41 - 20;
        ++dst;
    }

    for (int i = N - 1; i < rows; ++i)
        newMat[dst++] = mat[i];

    delete[] mat;
    mat = newMat;
    rows += K;
    return true;
}

void printMenu()
{
    cout << "\n================ МЕНЮ (вариант 22) ================\n";
    cout << "1. Сформировать одномерный динамический массив\n";
    cout << "2. Напечатать одномерный массив\n";
    cout << "3. Удалить все чётные элементы одномерного массива\n";
    cout << "4. Сформировать двумерный динамический массив\n";
    cout << "5. Напечатать двумерный массив\n";
    cout << "6. Добавить K строк, начиная со строки с номером N\n";
    cout << "7. Выход\n";
    cout << "Выберите пункт меню: ";
}

int main()
{
    setlocale(LC_ALL, ".65001");
    srand(22); // фиксированное зерно для воспроизводимости результатов

    int* arr = nullptr;
    int n = 0;
    int** mat = nullptr;
    int rows = 0, cols = 0;

    int choice = 0;
    do
    {
        printMenu();
        if (!(cin >> choice))
            break;

        switch (choice)
        {
        case 1:
        {
            int size;
            cout << "Введите количество элементов одномерного массива: ";
            cin >> size;
            if (size <= 0 || size > MAX_1D)
            {
                cout << "Ошибка: размер должен быть от 1 до " << MAX_1D << ".\n";
                break;
            }
            if (arr != nullptr)
                delete[] arr;
            n = size;
            arr = createArray(n);
            cout << "Одномерный массив сформирован.\n";
            break;
        }
        case 2:
            cout << "Одномерный массив (" << n << " элементов):\n";
            printArray(arr, n);
            break;
        case 3:
            if (!deleteEvenElements(arr, n))
                cout << "Ошибка: нельзя удалять элементы из пустого (несформированного) массива.\n";
            break;
        case 4:
        {
            int r, c;
            cout << "Введите количество строк и столбцов: ";
            cin >> r >> c;
            if (r <= 0 || r > MAX_ROWS || c <= 0 || c > MAX_COLS)
            {
                cout << "Ошибка: размеры матрицы вне допустимого диапазона.\n";
                break;
            }
            if (mat != nullptr)
                freeMatrix(mat, rows);
            rows = r;
            cols = c;
            mat = createMatrix(rows, cols);
            cout << "Двумерный массив сформирован.\n";
            break;
        }
        case 5:
            cout << "Двумерный массив (" << rows << "x" << cols << "):\n";
            printMatrix(mat, rows, cols);
            break;
        case 6:
        {
            int K, N;
            cout << "Введите K (сколько строк добавить) и N (с какого номера): ";
            cin >> K >> N;
            if (!addRows(mat, rows, cols, K, N))
                cout << "Ошибка: матрица не сформирована либо параметры K, N недопустимы.\n";
            else
                cout << "Добавлено строк: " << K << ". Новый размер: "
                     << rows << "x" << cols << ".\n";
            break;
        }
        case 7:
            cout << "Завершение работы.\n";
            break;
        default:
            cout << "Ошибка: неверный пункт меню.\n";
        }
    } while (choice != 7);

    if (arr != nullptr)
        delete[] arr;
    if (mat != nullptr)
        freeMatrix(mat, rows);

    return 0;
}
