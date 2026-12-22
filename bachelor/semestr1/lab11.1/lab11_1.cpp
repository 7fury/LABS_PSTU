#include <iostream>
#include <clocale>

using namespace std;

// Лабораторная работа № 11.1. Списки (однонаправленный и двунаправленный).
// Вариант 22: информационное поле элемента списка — вещественное число double.
// Оба списка (однонаправленный и двунаправленный) работают с типом double.
// Реализованы 8 общих операций:
//   1) добавление в начало; 2) добавление в конец; 3) добавление по индексу;
//   4) добавление перед заданным элементом; 5) добавление после заданного элемента;
//   6) удаление k элементов с заданного индекса; 7) добавление k элементов с индекса;
//   8) сортировка методом вставки с пошаговым выводом.
// Дополнительно для варианта 22: удаление элемента с заданным ключом и
// добавление k элементов перед элементом с заданным ключом.
// Индексация элементов списка — с нуля.

// ==================== Однонаправленный список ====================

struct SNode
{
    double key;
    SNode* next;
};

SNode* makeSNode(double value)
{
    SNode* p = new SNode;
    p->key = value;
    p->next = NULL;
    return p;
}

void printSingly(SNode* first, const char* title)
{
    cout << title << ": ";
    if (first == NULL)
    {
        cout << "(список пуст)\n";
        return;
    }
    SNode* p = first;
    while (p != NULL)
    {
        cout << p->key;
        if (p->next != NULL)
            cout << " -> ";
        p = p->next;
    }
    cout << "\n";
}

// 1. Добавление элемента в начало списка
SNode* addSinglyFront(SNode* first, double value)
{
    SNode* p = makeSNode(value);
    p->next = first;
    return p;
}

// 2. Добавление элемента в конец списка
SNode* addSinglyBack(SNode* first, double value)
{
    SNode* p = makeSNode(value);
    if (first == NULL)
        return p;
    SNode* cur = first;
    while (cur->next != NULL)
        cur = cur->next;
    cur->next = p;
    return first;
}

// 3. Добавление элемента по заданному индексу (0..длина)
SNode* addSinglyAt(SNode* first, int index, double value)
{
    if (index < 0)
    {
        cout << "Индекс не может быть отрицательным.\n";
        return first;
    }
    if (index == 0 || first == NULL)
        return addSinglyFront(first, value);

    SNode* cur = first;
    for (int i = 0; i < index - 1 && cur->next != NULL; i++)
        cur = cur->next;

    if (cur->next == NULL && index > 1)
    {
        // Индекс больше длины списка — добавляем в конец с сообщением.
        int length = 1;
        SNode* q = first;
        while (q->next != NULL)
        {
            q = q->next;
            length++;
        }
        if (index > length)
        {
            cout << "Индекс " << index << " больше длины списка, элемент добавлен в конец.\n";
            return addSinglyBack(first, value);
        }
    }

    SNode* p = makeSNode(value);
    p->next = cur->next;
    cur->next = p;
    return first;
}

// 4. Добавление элемента перед заданным элементом
SNode* addSinglyBefore(SNode* first, double target, double value)
{
    if (first == NULL)
    {
        cout << "Список пуст, элемент " << target << " не найден.\n";
        return first;
    }
    if (first->key == target)
        return addSinglyFront(first, value);

    SNode* cur = first;
    while (cur->next != NULL && cur->next->key != target)
        cur = cur->next;

    if (cur->next == NULL)
    {
        cout << "Элемент " << target << " не найден.\n";
        return first;
    }
    SNode* p = makeSNode(value);
    p->next = cur->next;
    cur->next = p;
    return first;
}

// 5. Добавление элемента после заданного элемента
SNode* addSinglyAfter(SNode* first, double target, double value)
{
    SNode* cur = first;
    while (cur != NULL && cur->key != target)
        cur = cur->next;

    if (cur == NULL)
    {
        cout << "Элемент " << target << " не найден.\n";
        return first;
    }
    SNode* p = makeSNode(value);
    p->next = cur->next;
    cur->next = p;
    return first;
}

// 6. Удаление k элементов, начиная с заданного индекса
SNode* eraseSinglyK(SNode* first, int index, int k)
{
    if (first == NULL || k <= 0 || index < 0)
    {
        cout << "Недопустимые параметры удаления.\n";
        return first;
    }

    int length = 0;
    SNode* q = first;
    while (q != NULL)
    {
        length++;
        q = q->next;
    }

    if (index >= length)
    {
        cout << "Индекс " << index << " выходит за пределы списка (длина " << length << ").\n";
        return first;
    }
    if (index + k > length)
        k = length - index;

    SNode* head = first;
    if (index == 0)
    {
        for (int i = 0; i < k && head != NULL; i++)
        {
            SNode* temp = head;
            head = head->next;
            delete temp;
        }
        return head;
    }

    SNode* prev = first;
    for (int i = 0; i < index - 1; i++)
        prev = prev->next;

    for (int i = 0; i < k && prev->next != NULL; i++)
    {
        SNode* temp = prev->next;
        prev->next = temp->next;
        delete temp;
    }
    return head;
}

// 7. Добавление k элементов, начиная с заданного индекса
SNode* insertSinglyK(SNode* first, int index, int k)
{
    if (k <= 0 || index < 0)
    {
        cout << "Недопустимые параметры добавления.\n";
        return first;
    }
    for (int i = 0; i < k; i++)
    {
        double value;
        cout << "Введите значение нового элемента " << (i + 1) << ": ";
        cin >> value;
        first = addSinglyAt(first, index + i, value);
    }
    return first;
}

// 8. Сортировка однонаправленного списка методом вставки (пошаговый вывод)
SNode* sortSinglyInsertion(SNode* first)
{
    cout << "Ход сортировки вставками (однонаправленный список):\n";
    if (first == NULL)
    {
        cout << "  Список пуст — сортировка не требуется.\n";
        return first;
    }

    SNode* sorted = NULL;
    SNode* cur = first;
    int step = 1;

    while (cur != NULL)
    {
        SNode* nextNode = cur->next;
        cur->next = NULL;

        if (sorted == NULL || sorted->key >= cur->key)
        {
            cur->next = sorted;
            sorted = cur;
        }
        else
        {
            SNode* s = sorted;
            while (s->next != NULL && s->next->key < cur->key)
                s = s->next;
            cur->next = s->next;
            s->next = cur;
        }

        cout << "  Шаг " << step << ": вставлен элемент " << cur->key << " | ";
        printSingly(sorted, "отсортированная часть");
        step++;
        cur = nextNode;
    }
    return sorted;
}

// Удаление первого элемента с заданным ключом (вариант 22)
SNode* deleteSinglyByKey(SNode* first, double target)
{
    if (first == NULL)
    {
        cout << "Список пуст.\n";
        return first;
    }
    if (first->key == target)
    {
        SNode* temp = first;
        first = first->next;
        delete temp;
        cout << "Элемент " << target << " удалён.\n";
        return first;
    }

    SNode* cur = first;
    while (cur->next != NULL && cur->next->key != target)
        cur = cur->next;

    if (cur->next == NULL)
    {
        cout << "Элемент " << target << " не найден.\n";
        return first;
    }
    SNode* temp = cur->next;
    cur->next = temp->next;
    delete temp;
    cout << "Элемент " << target << " удалён.\n";
    return first;
}

// Добавление k элементов перед элементом с заданным ключом (вариант 22)
SNode* insertSinglyKBeforeKey(SNode* first, double target, int k)
{
    SNode* cur = first;
    while (cur != NULL && cur->key != target)
        cur = cur->next;

    if (cur == NULL)
    {
        cout << "Элемент " << target << " не найден.\n";
        return first;
    }
    if (k <= 0)
    {
        cout << "Количество элементов должно быть положительным.\n";
        return first;
    }

    for (int i = 0; i < k; i++)
    {
        double value;
        cout << "Введите значение нового элемента " << (i + 1) << ": ";
        cin >> value;
        first = addSinglyBefore(first, target, value);
    }
    return first;
}

void clearSingly(SNode* first)
{
    while (first != NULL)
    {
        SNode* temp = first;
        first = first->next;
        delete temp;
    }
}

// ==================== Двунаправленный список ====================

struct DNode
{
    double key;
    DNode* next;
    DNode* prev;
};

DNode* makeDNode(double value)
{
    DNode* p = new DNode;
    p->key = value;
    p->next = NULL;
    p->prev = NULL;
    return p;
}

void printDoubly(DNode* first, const char* title)
{
    cout << title << ": ";
    if (first == NULL)
    {
        cout << "(список пуст)\n";
        return;
    }
    DNode* p = first;
    while (p != NULL)
    {
        cout << p->key;
        if (p->next != NULL)
            cout << " <-> ";
        p = p->next;
    }
    cout << "\n";
}

// 1. Добавление элемента в начало двунаправленного списка
DNode* addDoublyFront(DNode* first, double value)
{
    DNode* p = makeDNode(value);
    p->next = first;
    if (first != NULL)
        first->prev = p;
    return p;
}

// 2. Добавление элемента в конец двунаправленного списка
DNode* addDoublyBack(DNode* first, double value)
{
    DNode* p = makeDNode(value);
    if (first == NULL)
        return p;
    DNode* cur = first;
    while (cur->next != NULL)
        cur = cur->next;
    cur->next = p;
    p->prev = cur;
    return first;
}

// 3. Добавление элемента по индексу (0..длина)
DNode* addDoublyAt(DNode* first, int index, double value)
{
    if (index < 0)
    {
        cout << "Индекс не может быть отрицательным.\n";
        return first;
    }
    if (index == 0 || first == NULL)
        return addDoublyFront(first, value);

    DNode* cur = first;
    int length = 1;
    while (cur->next != NULL && length < index)
    {
        cur = cur->next;
        length++;
    }

    if (length < index)
    {
        cout << "Индекс " << index << " больше длины списка, элемент добавлен в конец.\n";
        return addDoublyBack(first, value);
    }

    DNode* p = makeDNode(value);
    p->next = cur->next;
    p->prev = cur;
    if (cur->next != NULL)
        cur->next->prev = p;
    cur->next = p;
    return first;
}

// 4. Добавление элемента перед заданным элементом
DNode* addDoublyBefore(DNode* first, double target, double value)
{
    DNode* cur = first;
    while (cur != NULL && cur->key != target)
        cur = cur->next;

    if (cur == NULL)
    {
        cout << "Элемент " << target << " не найден.\n";
        return first;
    }
    if (cur == first)
        return addDoublyFront(first, value);

    DNode* p = makeDNode(value);
    p->next = cur;
    p->prev = cur->prev;
    cur->prev->next = p;
    cur->prev = p;
    return first;
}

// 5. Добавление элемента после заданного элемента
DNode* addDoublyAfter(DNode* first, double target, double value)
{
    DNode* cur = first;
    while (cur != NULL && cur->key != target)
        cur = cur->next;

    if (cur == NULL)
    {
        cout << "Элемент " << target << " не найден.\n";
        return first;
    }
    DNode* p = makeDNode(value);
    p->next = cur->next;
    p->prev = cur;
    if (cur->next != NULL)
        cur->next->prev = p;
    cur->next = p;
    return first;
}

// 6. Удаление k элементов, начиная с заданного индекса
DNode* eraseDoublyK(DNode* first, int index, int k)
{
    if (first == NULL || k <= 0 || index < 0)
    {
        cout << "Недопустимые параметры удаления.\n";
        return first;
    }

    int length = 0;
    DNode* q = first;
    while (q != NULL)
    {
        length++;
        q = q->next;
    }

    if (index >= length)
    {
        cout << "Индекс " << index << " выходит за пределы списка (длина " << length << ").\n";
        return first;
    }
    if (index + k > length)
        k = length - index;

    DNode* cur = first;
    for (int i = 0; i < index; i++)
        cur = cur->next;

    for (int i = 0; i < k && cur != NULL; i++)
    {
        DNode* temp = cur;
        cur = cur->next;
        if (temp->prev != NULL)
            temp->prev->next = cur;
        else
            first = cur;
        if (cur != NULL)
            cur->prev = temp->prev;
        delete temp;
    }
    return first;
}

// 7. Добавление k элементов, начиная с заданного индекса
DNode* insertDoublyK(DNode* first, int index, int k)
{
    if (k <= 0 || index < 0)
    {
        cout << "Недопустимые параметры добавления.\n";
        return first;
    }
    for (int i = 0; i < k; i++)
    {
        double value;
        cout << "Введите значение нового элемента " << (i + 1) << ": ";
        cin >> value;
        first = addDoublyAt(first, index + i, value);
    }
    return first;
}

// 8. Сортировка двунаправленного списка методом вставки (пошаговый вывод)
DNode* sortDoublyInsertion(DNode* first)
{
    cout << "Ход сортировки вставками (двунаправленный список):\n";
    if (first == NULL)
    {
        cout << "  Список пуст — сортировка не требуется.\n";
        return first;
    }

    DNode* sorted = NULL;
    DNode* cur = first;
    int step = 1;

    while (cur != NULL)
    {
        DNode* nextNode = cur->next;
        cur->next = NULL;
        cur->prev = NULL;

        if (sorted == NULL || sorted->key >= cur->key)
        {
            cur->next = sorted;
            if (sorted != NULL)
                sorted->prev = cur;
            sorted = cur;
        }
        else
        {
            DNode* s = sorted;
            while (s->next != NULL && s->next->key < cur->key)
                s = s->next;
            cur->next = s->next;
            cur->prev = s;
            if (s->next != NULL)
                s->next->prev = cur;
            s->next = cur;
        }

        cout << "  Шаг " << step << ": вставлен элемент " << cur->key << " | ";
        printDoubly(sorted, "отсортированная часть");
        step++;
        cur = nextNode;
    }
    return sorted;
}

// Удаление первого элемента с заданным ключом (вариант 22)
DNode* deleteDoublyByKey(DNode* first, double target)
{
    DNode* cur = first;
    while (cur != NULL && cur->key != target)
        cur = cur->next;

    if (cur == NULL)
    {
        cout << "Элемент " << target << " не найден.\n";
        return first;
    }
    if (cur->prev != NULL)
        cur->prev->next = cur->next;
    else
        first = cur->next;
    if (cur->next != NULL)
        cur->next->prev = cur->prev;
    delete cur;
    cout << "Элемент " << target << " удалён.\n";
    return first;
}

// Добавление k элементов перед элементом с заданным ключом (вариант 22)
DNode* insertDoublyKBeforeKey(DNode* first, double target, int k)
{
    DNode* check = first;
    while (check != NULL && check->key != target)
        check = check->next;

    if (check == NULL)
    {
        cout << "Элемент " << target << " не найден.\n";
        return first;
    }
    if (k <= 0)
    {
        cout << "Количество элементов должно быть положительным.\n";
        return first;
    }

    for (int i = 0; i < k; i++)
    {
        double value;
        cout << "Введите значение нового элемента " << (i + 1) << ": ";
        cin >> value;
        first = addDoublyBefore(first, target, value);
    }
    return first;
}

void clearDoubly(DNode* first)
{
    while (first != NULL)
    {
        DNode* temp = first;
        first = first->next;
        delete temp;
    }
}

// ==================== Меню ====================

void runSingly()
{
    SNode* first = NULL;
    int choice;

    do
    {
        cout << "\n--- Однонаправленный список ---\n";
        cout << " 1. Добавить элемент в начало\n";
        cout << " 2. Добавить элемент в конец\n";
        cout << " 3. Добавить элемент по индексу\n";
        cout << " 4. Добавить перед заданным элементом\n";
        cout << " 5. Добавить после заданного элемента\n";
        cout << " 6. Удалить k элементов с заданного индекса\n";
        cout << " 7. Добавить k элементов с заданного индекса\n";
        cout << " 8. Отсортировать методом вставки (пошагово)\n";
        cout << " 9. Удалить элемент с заданным ключом (вариант 22)\n";
        cout << "10. Добавить k элементов перед заданным ключом (вариант 22)\n";
        cout << "11. Показать список\n";
        cout << " 0. Назад\n";
        cout << "Выбор: ";
        cin >> choice;

        if (!cin)
        {
            cin.clear();
            cin.ignore(1024, '\n');
            cout << "Некорректный ввод.\n";
            continue;
        }

        double value;
        double target;
        int index, k;

        switch (choice)
        {
        case 1:
            cout << "Введите значение: ";
            cin >> value;
            first = addSinglyFront(first, value);
            printSingly(first, "Список");
            break;
        case 2:
            cout << "Введите значение: ";
            cin >> value;
            first = addSinglyBack(first, value);
            printSingly(first, "Список");
            break;
        case 3:
            cout << "Введите индекс и значение: ";
            cin >> index >> value;
            first = addSinglyAt(first, index, value);
            printSingly(first, "Список");
            break;
        case 4:
            cout << "Введите заданный элемент и новое значение: ";
            cin >> target >> value;
            first = addSinglyBefore(first, target, value);
            printSingly(first, "Список");
            break;
        case 5:
            cout << "Введите заданный элемент и новое значение: ";
            cin >> target >> value;
            first = addSinglyAfter(first, target, value);
            printSingly(first, "Список");
            break;
        case 6:
            cout << "Введите индекс и количество k: ";
            cin >> index >> k;
            first = eraseSinglyK(first, index, k);
            printSingly(first, "Список");
            break;
        case 7:
            cout << "Введите индекс и количество k: ";
            cin >> index >> k;
            first = insertSinglyK(first, index, k);
            printSingly(first, "Список");
            break;
        case 8:
            first = sortSinglyInsertion(first);
            printSingly(first, "Отсортированный список");
            break;
        case 9:
            cout << "Введите ключ для удаления: ";
            cin >> target;
            first = deleteSinglyByKey(first, target);
            printSingly(first, "Список");
            break;
        case 10:
            cout << "Введите заданный ключ и количество k: ";
            cin >> target >> k;
            first = insertSinglyKBeforeKey(first, target, k);
            printSingly(first, "Список");
            break;
        case 11:
            printSingly(first, "Список");
            break;
        case 0:
            break;
        default:
            cout << "Нет такого пункта меню.\n";
            break;
        }
    } while (choice != 0);

    clearSingly(first);
}

void runDoubly()
{
    DNode* first = NULL;
    int choice;

    do
    {
        cout << "\n--- Двунаправленный список ---\n";
        cout << " 1. Добавить элемент в начало\n";
        cout << " 2. Добавить элемент в конец\n";
        cout << " 3. Добавить элемент по индексу\n";
        cout << " 4. Добавить перед заданным элементом\n";
        cout << " 5. Добавить после заданного элемента\n";
        cout << " 6. Удалить k элементов с заданного индекса\n";
        cout << " 7. Добавить k элементов с заданного индекса\n";
        cout << " 8. Отсортировать методом вставки (пошагово)\n";
        cout << " 9. Удалить элемент с заданным ключом (вариант 22)\n";
        cout << "10. Добавить k элементов перед заданным ключом (вариант 22)\n";
        cout << "11. Показать список\n";
        cout << " 0. Назад\n";
        cout << "Выбор: ";
        cin >> choice;

        if (!cin)
        {
            cin.clear();
            cin.ignore(1024, '\n');
            cout << "Некорректный ввод.\n";
            continue;
        }

        double value;
        double target;
        int index, k;

        switch (choice)
        {
        case 1:
            cout << "Введите значение: ";
            cin >> value;
            first = addDoublyFront(first, value);
            printDoubly(first, "Список");
            break;
        case 2:
            cout << "Введите значение: ";
            cin >> value;
            first = addDoublyBack(first, value);
            printDoubly(first, "Список");
            break;
        case 3:
            cout << "Введите индекс и значение: ";
            cin >> index >> value;
            first = addDoublyAt(first, index, value);
            printDoubly(first, "Список");
            break;
        case 4:
            cout << "Введите заданный элемент и новое значение: ";
            cin >> target >> value;
            first = addDoublyBefore(first, target, value);
            printDoubly(first, "Список");
            break;
        case 5:
            cout << "Введите заданный элемент и новое значение: ";
            cin >> target >> value;
            first = addDoublyAfter(first, target, value);
            printDoubly(first, "Список");
            break;
        case 6:
            cout << "Введите индекс и количество k: ";
            cin >> index >> k;
            first = eraseDoublyK(first, index, k);
            printDoubly(first, "Список");
            break;
        case 7:
            cout << "Введите индекс и количество k: ";
            cin >> index >> k;
            first = insertDoublyK(first, index, k);
            printDoubly(first, "Список");
            break;
        case 8:
            first = sortDoublyInsertion(first);
            printDoubly(first, "Отсортированный список");
            break;
        case 9:
            cout << "Введите ключ для удаления: ";
            cin >> target;
            first = deleteDoublyByKey(first, target);
            printDoubly(first, "Список");
            break;
        case 10:
            cout << "Введите заданный ключ и количество k: ";
            cin >> target >> k;
            first = insertDoublyKBeforeKey(first, target, k);
            printDoubly(first, "Список");
            break;
        case 11:
            printDoubly(first, "Список");
            break;
        case 0:
            break;
        default:
            cout << "Нет такого пункта меню.\n";
            break;
        }
    } while (choice != 0);

    clearDoubly(first);
}

int main()
{
    setlocale(LC_ALL, ".65001");

    int choice;
    do
    {
        cout << "\n========== Лабораторная работа № 11.1. Списки (вариант 22) ==========\n";
        cout << "1. Однонаправленный список\n";
        cout << "2. Двунаправленный список\n";
        cout << "0. Выход\n";
        cout << "Выберите структуру: ";
        cin >> choice;

        if (!cin)
        {
            cin.clear();
            cin.ignore(1024, '\n');
            cout << "Некорректный ввод.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            runSingly();
            break;
        case 2:
            runDoubly();
            break;
        case 0:
            cout << "Завершение работы.\n";
            break;
        default:
            cout << "Нет такого пункта меню.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}
