#include <iostream>
#include <cstring>
#include <clocale>
#include <vector>

using namespace std;

// Лабораторная работа № 11.3. Очередь (обычная, односвязная).
// Вариант 22: информационное поле типа char* (строка символов).
// 8 общих операций:
//   1) добавить элемент в начало (голову); 2) в конец (хвост);
//   3) по индексу; 4) перед заданным элементом; 5) после заданного элемента;
//   6) удалить k элементов с заданного индекса; 7) добавить k элементов с индекса;
//   8) отсортировать методом вставки с пошаговым выводом.
// Дополнительно для варианта 22: удалить элемент с заданным ключом и
// добавить k элементов перед элементом с заданным ключом.
// Индексация элементов очереди — с нуля от головы.

// ==================== Вспомогательные функции ====================

char* copyString(const char* s)
{
    int len = static_cast<int>(strlen(s));
    char* p = new char[len + 1];
    strcpy(p, s);
    return p;
}

struct Node
{
    char* key;
    Node* next;
};

struct Queue
{
    Node* head;
    Node* tail;
    int size;
};

Node* makeNode(const char* value)
{
    Node* p = new Node;
    p->key = copyString(value);
    p->next = NULL;
    return p;
}

void initQueue(Queue& q)
{
    q.head = NULL;
    q.tail = NULL;
    q.size = 0;
}

bool isEmpty(const Queue& q)
{
    return q.head == NULL;
}

void printQueue(const Queue& q, const char* title)
{
    cout << title << ": ";
    if (isEmpty(q))
    {
        cout << "(очередь пуста)\n";
        return;
    }
    Node* p = q.head;
    while (p != NULL)
    {
        cout << p->key;
        if (p->next != NULL)
            cout << " -> ";
        p = p->next;
    }
    cout << "\n";
}

Node* findNode(const Queue& q, const char* target)
{
    Node* p = q.head;
    while (p != NULL && strcmp(p->key, target) != 0)
        p = p->next;
    return p;
}

void clearQueue(Queue& q)
{
    while (q.head != NULL)
    {
        Node* temp = q.head;
        q.head = q.head->next;
        delete[] temp->key;
        delete temp;
    }
    q.tail = NULL;
    q.size = 0;
}

// ==================== Операции с очередью ====================

// 1. Добавление элемента в начало (голову) очереди
void pushFront(Queue& q, const char* value)
{
    Node* node = makeNode(value);
    node->next = q.head;
    q.head = node;
    if (q.tail == NULL)
        q.tail = node;
    q.size++;
}

// 2. Добавление элемента в конец (хвост) очереди
void pushBack(Queue& q, const char* value)
{
    Node* node = makeNode(value);
    if (isEmpty(q))
    {
        q.head = node;
        q.tail = node;
    }
    else
    {
        q.tail->next = node;
        q.tail = node;
    }
    q.size++;
}

// 3. Добавление элемента по индексу (0 — голова, size — хвост)
void insertAt(Queue& q, int index, const char* value)
{
    if (index < 0)
    {
        cout << "Индекс не может быть отрицательным.\n";
        return;
    }
    if (index >= q.size)
    {
        if (index > q.size)
            cout << "Индекс " << index << " больше длины очереди ("
                 << q.size << "), элемент добавлен в конец.\n";
        pushBack(q, value);
        return;
    }
    if (index == 0)
    {
        pushFront(q, value);
        return;
    }

    Node* prev = q.head;
    for (int i = 0; i < index - 1; i++)
        prev = prev->next;

    Node* node = makeNode(value);
    node->next = prev->next;
    prev->next = node;
    q.size++;
}

// 4. Добавление элемента перед заданным элементом
void insertBefore(Queue& q, const char* target, const char* value)
{
    Node* cur = q.head;
    Node* prev = NULL;
    while (cur != NULL && strcmp(cur->key, target) != 0)
    {
        prev = cur;
        cur = cur->next;
    }

    if (cur == NULL)
    {
        cout << "Элемент \"" << target << "\" не найден.\n";
        return;
    }

    Node* node = makeNode(value);
    node->next = cur;
    if (prev == NULL)
        q.head = node;
    else
        prev->next = node;
    q.size++;
}

// 5. Добавление элемента после заданного элемента
void insertAfter(Queue& q, const char* target, const char* value)
{
    Node* cur = findNode(q, target);
    if (cur == NULL)
    {
        cout << "Элемент \"" << target << "\" не найден.\n";
        return;
    }

    Node* node = makeNode(value);
    node->next = cur->next;
    cur->next = node;
    if (cur == q.tail)
        q.tail = node;
    q.size++;
}

// 6. Удаление k элементов, начиная с заданного индекса
void eraseK(Queue& q, int index, int k)
{
    if (isEmpty(q) || k <= 0 || index < 0)
    {
        cout << "Недопустимые параметры удаления.\n";
        return;
    }
    if (index >= q.size)
    {
        cout << "Индекс " << index << " выходит за пределы очереди (длина "
             << q.size << ").\n";
        return;
    }
    if (index + k > q.size)
        k = q.size - index;

    Node* prev = NULL;
    Node* cur = q.head;
    for (int i = 0; i < index; i++)
    {
        prev = cur;
        cur = cur->next;
    }

    for (int i = 0; i < k && cur != NULL; i++)
    {
        Node* nextNode = cur->next;
        if (prev == NULL)
            q.head = nextNode;
        else
            prev->next = nextNode;
        if (cur == q.tail)
            q.tail = prev;
        delete[] cur->key;
        delete cur;
        cur = nextNode;
        q.size--;
    }
}

// 7. Добавление k элементов, начиная с заданного индекса
void insertK(Queue& q, int index, int k, const char values[][128])
{
    if (k <= 0 || index < 0)
    {
        cout << "Недопустимые параметры добавления.\n";
        return;
    }
    for (int i = 0; i < k; i++)
        insertAt(q, index + i, values[i]);
}

// 8. Сортировка очереди методом вставки (вывод хода сортировки)
void insertionSort(Queue& q)
{
    cout << "Ход сортировки вставками (очередь, от головы к хвосту):\n";

    vector<Node*> nodes;
    Node* cur = q.head;
    while (cur != NULL)
    {
        Node* nextNode = cur->next;
        cur->next = NULL;
        nodes.push_back(cur);
        cur = nextNode;
    }
    q.head = NULL;
    q.tail = NULL;
    q.size = 0;

    if (nodes.empty())
    {
        cout << "  Очередь пуста — сортировка не требуется.\n";
        return;
    }

    cout << "  Шаг 1: вставлен элемент \"" << nodes[0]->key
         << "\" | отсортированная часть: " << nodes[0]->key << "\n";

    for (int i = 1; i < static_cast<int>(nodes.size()); i++)
    {
        Node* keyNode = nodes[i];
        int j = i - 1;
        while (j >= 0 && strcmp(nodes[j]->key, keyNode->key) > 0)
        {
            nodes[j + 1] = nodes[j];
            j--;
        }
        nodes[j + 1] = keyNode;

        cout << "  Шаг " << (i + 1) << ": вставлен элемент \""
             << keyNode->key << "\" | отсортированная часть: ";
        for (int k = 0; k <= i; k++)
        {
            cout << nodes[k]->key;
            if (k < i)
                cout << " -> ";
        }
        cout << "\n";
    }

    // Восстанавливаем очередь: голова содержит минимальный элемент.
    for (int i = 0; i < static_cast<int>(nodes.size()); i++)
    {
        nodes[i]->next = NULL;
        if (q.head == NULL)
        {
            q.head = nodes[i];
            q.tail = nodes[i];
        }
        else
        {
            q.tail->next = nodes[i];
            q.tail = nodes[i];
        }
        q.size++;
    }
}

// Удаление первого элемента с заданным ключом (вариант 22)
void deleteByKey(Queue& q, const char* target)
{
    if (isEmpty(q))
    {
        cout << "Очередь пуста.\n";
        return;
    }

    Node* cur = q.head;
    Node* prev = NULL;
    while (cur != NULL && strcmp(cur->key, target) != 0)
    {
        prev = cur;
        cur = cur->next;
    }

    if (cur == NULL)
    {
        cout << "Элемент \"" << target << "\" не найден.\n";
        return;
    }

    if (prev == NULL)
        q.head = cur->next;
    else
        prev->next = cur->next;
    if (cur == q.tail)
        q.tail = prev;
    delete[] cur->key;
    delete cur;
    q.size--;
    cout << "Элемент \"" << target << "\" удалён.\n";
}

// Добавление k элементов перед элементом с заданным ключом (вариант 22)
void insertKBeforeKey(Queue& q, const char* target, int k,
                      const char values[][128])
{
    if (findNode(q, target) == NULL)
    {
        cout << "Элемент \"" << target << "\" не найден.\n";
        return;
    }
    if (k <= 0)
    {
        cout << "Количество элементов должно быть положительным.\n";
        return;
    }
    for (int i = 0; i < k; i++)
        insertBefore(q, target, values[i]);
}

// ==================== Меню очереди ====================

void runQueue()
{
    Queue q;
    initQueue(q);
    int choice;

    do
    {
        cout << "\n--- Очередь (вариант 22) ---\n";
        cout << " 1. Добавить элемент в начало (голову)\n";
        cout << " 2. Добавить элемент в конец (хвост)\n";
        cout << " 3. Добавить элемент по индексу\n";
        cout << " 4. Добавить перед заданным элементом\n";
        cout << " 5. Добавить после заданного элемента\n";
        cout << " 6. Удалить k элементов с заданного индекса\n";
        cout << " 7. Добавить k элементов с заданного индекса\n";
        cout << " 8. Отсортировать методом вставки (пошагово)\n";
        cout << " 9. Удалить элемент с заданным ключом (вариант 22)\n";
        cout << "10. Добавить k элементов перед заданным ключом (вариант 22)\n";
        cout << "11. Показать очередь\n";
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

        char value[128];
        char target[128];
        int index, k;

        switch (choice)
        {
        case 1:
            cout << "Введите значение: ";
            cin >> value;
            pushFront(q, value);
            printQueue(q, "Очередь");
            break;
        case 2:
            cout << "Введите значение: ";
            cin >> value;
            pushBack(q, value);
            printQueue(q, "Очередь");
            break;
        case 3:
            cout << "Введите индекс и значение: ";
            cin >> index >> value;
            insertAt(q, index, value);
            printQueue(q, "Очередь");
            break;
        case 4:
            cout << "Введите заданный элемент и новое значение: ";
            cin >> target >> value;
            insertBefore(q, target, value);
            printQueue(q, "Очередь");
            break;
        case 5:
            cout << "Введите заданный элемент и новое значение: ";
            cin >> target >> value;
            insertAfter(q, target, value);
            printQueue(q, "Очередь");
            break;
        case 6:
            cout << "Введите индекс и количество k: ";
            cin >> index >> k;
            eraseK(q, index, k);
            printQueue(q, "Очередь");
            break;
        case 7:
            cout << "Введите индекс и количество k: ";
            cin >> index >> k;
            if (k > 0 && k <= 100)
            {
                char values[128][128];
                for (int i = 0; i < k; i++)
                {
                    cout << "Введите значение нового элемента " << (i + 1) << ": ";
                    cin >> values[i];
                }
                insertK(q, index, k, values);
            }
            else
                cout << "Недопустимое количество элементов.\n";
            printQueue(q, "Очередь");
            break;
        case 8:
            insertionSort(q);
            printQueue(q, "Отсортированная очередь");
            break;
        case 9:
            cout << "Введите ключ для удаления: ";
            cin >> target;
            deleteByKey(q, target);
            printQueue(q, "Очередь");
            break;
        case 10:
            cout << "Введите заданный ключ и количество k: ";
            cin >> target >> k;
            if (k > 0 && k <= 100)
            {
                char values[128][128];
                for (int i = 0; i < k; i++)
                {
                    cout << "Введите значение нового элемента " << (i + 1) << ": ";
                    cin >> values[i];
                }
                insertKBeforeKey(q, target, k, values);
            }
            else
                cout << "Недопустимое количество элементов.\n";
            printQueue(q, "Очередь");
            break;
        case 11:
            printQueue(q, "Очередь");
            break;
        case 0:
            break;
        default:
            cout << "Нет такого пункта меню.\n";
            break;
        }
    } while (choice != 0);

    clearQueue(q);
}

int main()
{
    setlocale(LC_ALL, ".65001");

    cout << "========== Лабораторная работа № 11.3. Очередь (вариант 22) ==========\n";
    runQueue();
    cout << "Завершение работы.\n";
    return 0;
}
