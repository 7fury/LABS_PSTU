#include <iostream>
#include <cstring>
#include <cstdio>
#include <clocale>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const char* FILE_NAME = "list11.txt";
const int MAX_KEY = 128;
const int MAX_ADD = 16;

// Узел двунаправленного списка: ключ-строка и два указателя
struct Node
{
    char* key;
    Node* prev;
    Node* next;
};

// Копия строки в динамической памяти: строка живёт столько же, сколько узел
char* copyString(const char* s)
{
    int len = (int)strlen(s);
    char* result = new char[len + 1];
    strcpy(result, s);
    return result;
}

Node* createNode(const char* key)
{
    Node* node = new Node;
    node->key = copyString(key);
    node->prev = NULL;
    node->next = NULL;
    return node;
}

// Добавление элемента в конец списка
Node* append(Node* head, const char* key)
{
    Node* node = createNode(key);

    if (head == NULL)
        return node;

    Node* current = head;
    while (current->next != NULL)
        current = current->next;

    current->next = node;
    node->prev = current;
    return head;
}

// Поиск узла по ключу (первое совпадение)
Node* findNode(Node* head, const char* key)
{
    for (Node* p = head; p != NULL; p = p->next)
        if (strcmp(p->key, key) == 0)
            return p;

    return NULL;
}

// Печать списка в прямом направлении
void printList(Node* head)
{
    if (head == NULL)
    {
        cout << "Список пустой" << endl;
        return;
    }

    int number = 1;
    for (Node* p = head; p != NULL; p = p->next)
        cout << number++ << ". " << p->key << endl;
}

// Печать списка в обратном направлении — используется указатель prev
void printReverse(Node* head)
{
    if (head == NULL)
    {
        cout << "Список пустой" << endl;
        return;
    }

    Node* p = head;
    while (p->next != NULL)
        p = p->next;

    cout << "Обратный порядок: ";
    for (; p != NULL; p = p->prev)
        cout << p->key << " ";
    cout << endl;
}

// Удаление первого элемента с заданным ключом
bool deleteByKey(Node*& head, const char* key)
{
    Node* current = findNode(head, key);

    if (current == NULL)
        return false;

    // Переставляем указатель предыдущего элемента на следующий
    if (current->prev != NULL)
        current->prev->next = current->next;
    else
        head = current->next;

    // Переставляем указатель следующего элемента на предыдущий
    if (current->next != NULL)
        current->next->prev = current->prev;

    delete[] current->key;
    delete current;
    return true;
}

// Вставка нового элемента перед заданным узлом
void insertBeforeNode(Node*& head, Node* target, const char* key)
{
    Node* node = createNode(key);

    node->prev = target->prev;
    node->next = target;

    if (target->prev != NULL)
        target->prev->next = node;
    else
        head = node;

    target->prev = node;
}

// Добавление K элементов перед элементом с заданным ключом
int addKBefore(Node*& head, const char* targetKey, int k, char keys[][MAX_KEY])
{
    Node* target = findNode(head, targetKey);

    if (target == NULL)
        return 0;

    for (int i = 0; i < k; ++i)
        insertBeforeNode(head, target, keys[i]);

    return k;
}

// Запись списка в текстовый файл: по одному ключу в строке
bool saveList(Node* head, const char* fileName, int& count)
{
    FILE* f = fopen(fileName, "w");
    if (f == NULL)
    {
        cout << "Ошибка: не удалось создать файл " << fileName << "\n";
        return false;
    }

    count = 0;
    for (Node* p = head; p != NULL; p = p->next)
    {
        if (fprintf(f, "%s\n", p->key) < 0)
        {
            cout << "Ошибка записи файла " << fileName << "\n";
            fclose(f);
            return false;
        }
        ++count;
    }

    fclose(f);
    return true;
}

// Восстановление списка из файла
Node* loadList(const char* fileName)
{
    FILE* f = fopen(fileName, "r");
    if (f == NULL)
    {
        cout << "Ошибка: не удалось открыть файл " << fileName << "\n";
        return NULL;
    }

    Node* head = NULL;
    char buffer[MAX_KEY];

    while (fgets(buffer, MAX_KEY, f) != NULL)
    {
        int len = (int)strlen(buffer);
        while (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r'))
            buffer[--len] = '\0';

        if (len > 0)
            head = append(head, buffer);
    }

    if (ferror(f))
        cout << "Ошибка чтения файла " << fileName << "\n";

    fclose(f);
    return head;
}

// Уничтожение списка: освобождаются и ключи, и сами узлы
void destroyList(Node*& head)
{
    while (head != NULL)
    {
        Node* next = head->next;
        delete[] head->key;
        delete head;
        head = next;
    }
}

int main()
{
#if defined(_WIN32)
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    setlocale(LC_ALL, "Russian");

    cout << "Лабораторная работа № 11. Информационные динамические структуры" << endl;
    cout << "Вариант 22: двунаправленный список, удалить элемент с заданным ключом," << endl;
    cout << "добавить K элементов перед элементом с заданным ключом" << endl;
    cout << endl;
    cout << "1 - демонстрационный набор данных" << endl;
    cout << "2 - ввод данных с клавиатуры" << endl;
    cout << "Выберите режим: ";

    int mode = 1;
    cin >> mode;
    cin.ignore();

    Node* head = NULL;

    const char* demoKeys[] = { "Москва", "Пермь", "Казань", "Самара", "Омск" };
    const int demoCount = sizeof(demoKeys) / sizeof(demoKeys[0]);
    const char* demoDeleteKey = "Казань";
    const char* demoTargetKey = "Омск";
    char demoAdd[MAX_ADD][MAX_KEY] = { "Тверь", "Тула" };
    int demoAddCount = 2;

    if (mode == 1)
    {
        for (int i = 0; i < demoCount; ++i)
            head = append(head, demoKeys[i]);
        cout << "\nСформирован список из " << demoCount << " элементов." << endl;
    }
    else
    {
        int n;
        cout << "\nВведите количество элементов (1..16): ";
        cin >> n;
        cin.ignore();

        if (n < 1 || n > 16)
        {
            cout << "Недопустимое количество элементов." << endl;
            return 1;
        }

        char buffer[MAX_KEY];
        for (int i = 0; i < n; ++i)
        {
            cout << "Элемент " << i + 1 << ": ";
            cin >> buffer;
            head = append(head, buffer);
        }
    }

    cout << "\nИсходный список:" << endl;
    printList(head);
    printReverse(head);

    char deleteKey[MAX_KEY];
    if (mode == 1)
        strcpy(deleteKey, demoDeleteKey);
    else
    {
        cout << "\nВведите ключ удаляемого элемента: ";
        cin >> deleteKey;
    }

    cout << "\nУдаляется элемент с ключом \"" << deleteKey << "\"." << endl;
    if (deleteByKey(head, deleteKey))
        cout << "Элемент \"" << deleteKey << "\" удалён." << endl;
    else
        cout << "Элемент с ключом \"" << deleteKey << "\" не найден." << endl;

    cout << "\nСписок после удаления:" << endl;
    printList(head);

    char targetKey[MAX_KEY];
    int addCount = 0;
    char addKeys[MAX_ADD][MAX_KEY];

    if (mode == 1)
    {
        strcpy(targetKey, demoTargetKey);
        addCount = demoAddCount;
        for (int i = 0; i < addCount; ++i)
            strcpy(addKeys[i], demoAdd[i]);
    }
    else
    {
        cout << "\nВведите ключ элемента, перед которым добавлять: ";
        cin >> targetKey;
        cout << "Введите количество добавляемых элементов (1..16): ";
        cin >> addCount;

        if (addCount < 1 || addCount > MAX_ADD)
        {
            cout << "Недопустимое количество элементов." << endl;
            destroyList(head);
            return 1;
        }

        for (int i = 0; i < addCount; ++i)
        {
            cout << "Новый элемент " << i + 1 << ": ";
            cin >> addKeys[i];
        }
    }

    cout << "\nДобавление элементов перед элементом с ключом \"" << targetKey
         << "\" (K = " << addCount << ")." << endl;
    int inserted = addKBefore(head, targetKey, addCount, addKeys);

    if (inserted == 0)
        cout << "Элемент с ключом \"" << targetKey << "\" не найден, добавление не выполнено." << endl;

    cout << "\nСписок после добавления:" << endl;
    printList(head);

    int saved = 0;
    if (saveList(head, FILE_NAME, saved))
        cout << "\nСписок записан в файл " << FILE_NAME << " (" << saved << " элементов)." << endl;

    destroyList(head);
    cout << "Список уничтожен." << endl;
    cout << "Список пустой" << endl;
    cout << "\nВосстановление списка из файла " << FILE_NAME << ":" << endl;
    head = loadList(FILE_NAME);

    cout << "Восстановленный список:" << endl;
    printList(head);

    destroyList(head);
    cout << "\nСписок уничтожен. Динамическая память освобождена." << endl;

    return 0;
}
