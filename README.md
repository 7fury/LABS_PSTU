# Лабораторные работы по информатике

* **ФИО:** Филимонов Андрей Дмитриевич
* **Группа:** РИС-26-1б
* **Вариант:** 22

## Студент · Начинающий C++ разработчик

Добро пожаловать в мой профиль GitHub.

Здесь собраны мои лабораторные работы, отчёты и учебные проекты.

## Обо мне

Я студент ПНИПУ, начинающий разработчик. Изучаю программирование
и разработку программного обеспечения, осваиваю C++ и Git.

## Лабораторные работы

Все отчёты и исходные коды находятся в папке [`bachelor/semestr1`](bachelor/semestr1).

| № | Работа | Код | Отчёт | Статус |
|:-:|:--|:--|:--|:--:|
| 0 | Знакомство с C++ | [`lab0/lab0.cpp`](bachelor/semestr1/lab0/lab0.cpp) | — | готово |
| 1 | Вычисление выражений и использование стандартных функций | [`lab1/lab1.cpp`](bachelor/semestr1/lab1/lab1.cpp) | [`Laba_1.docx`](bachelor/semestr1/lab1/Laba_1.docx) | готово |
| 2 | Использование основных операторов языка C++ | [`lab2/lab2.cpp`](bachelor/semestr1/lab2/lab2.cpp) | [`Laba_2.docx`](bachelor/semestr1/lab2/Laba_2.docx) | готово |
| 3 | Работа с одномерными массивами | [`lab3/lab3.cpp`](bachelor/semestr1/lab3/lab3.cpp) | [`Laba_3.docx`](bachelor/semestr1/lab3/Laba_3.docx) | готово |
| 4 | Функции, массивы и строки в C++ | [`lab4/lab4.cpp`](bachelor/semestr1/lab4/lab4.cpp) | [`Laba_4.docx`](bachelor/semestr1/lab4/Laba_4.docx) | готово |
| 5 | Динамические массивы | [`lab5/lab5.cpp`](bachelor/semestr1/lab5/lab5.cpp) | [`Laba_5.docx`](bachelor/semestr1/lab5/Laba_5.docx) | готово |
| 6 | Массивы структур и массивы строк | [`lab6/lab6.cpp`](bachelor/semestr1/lab6/lab6.cpp) | [`Laba_6.docx`](bachelor/semestr1/lab6/Laba_6.docx) | готово |
| 7 | Функции в C++ | [`lab7/lab7.cpp`](bachelor/semestr1/lab7/lab7.cpp) | [`Laba_7.docx`](bachelor/semestr1/lab7/Laba_7.docx) | готово |
| 8 | Динамические структуры данных | [`lab8/lab8.cpp`](bachelor/semestr1/lab8/lab8.cpp), [`lab8_structures.h`](bachelor/semestr1/lab8/lab8_structures.h) | [`Laba_8.docx`](bachelor/semestr1/lab8/Laba_8.docx) | готово |
| 9 | Хранение данных на внешних носителях | [`lab9/lab9.cpp`](bachelor/semestr1/lab9/lab9.cpp) | [`Laba_9.docx`](bachelor/semestr1/lab9/Laba_9.docx) | готово |
| 10 | Базы данных | [`lab10/lab10.cpp`](bachelor/semestr1/lab10/lab10.cpp) | [`Laba_10.docx`](bachelor/semestr1/lab10/Laba_10.docx) | готово |
| 11 | Поиск данных с помощью хэш-таблиц (вариант 22) | [`lab11/lab11.cpp`](bachelor/semestr1/lab11/lab11.cpp) | [`Laba_11.docx`](bachelor/semestr1/lab11/Laba_11.docx) | готово |
| 11.1 | Списки: однонаправленный и двунаправленный (вариант 22) | [`lab11.1/lab11_1.cpp`](bachelor/semestr1/lab11.1/lab11_1.cpp) | [`Laba_11.1.docx`](bachelor/semestr1/lab11.1/Laba_11.1.docx) | готово |
| 11.2 | Стек (вариант 22) | [`lab11.2/lab11_2.cpp`](bachelor/semestr1/lab11.2/lab11_2.cpp) | [`Laba_11.2.docx`](bachelor/semestr1/lab11.2/Laba_11.2.docx) | готово |
| 11.3 | Очередь (вариант 22) | [`lab11.3/lab11_3.cpp`](bachelor/semestr1/lab11.3/lab11_3.cpp) | [`Laba_11.3.docx`](bachelor/semestr1/lab11.3/Laba_11.3.docx) | готово |

> **Примечание по ЛР11.** В таблице 24 методички представлены только варианты 1–20, вариант 22 отсутствует. Для `lab11` применено отображение по циклу 22 → 2: данные — ФИО, № счёта, сумма; ключ — № счёта; хэш-функция — `H(k) = [M · (kA mod 1)]`, `A = 0,6180339887498948`; метод разрешения коллизий — открытая адресация с линейным опробованием (размер рабочей таблицы — простое число 241 для 120 записей, анализ коллизий при `M = 40, 75, 90`). Отдельные работы 11.1–11.3 выполнены по варианту 22 и включают восемь общих операций, удаление элемента с заданным ключом и добавление K элементов перед элементом с заданным ключом; однонаправленный и двунаправленный варианты реализованы только для списков. В работе 11.1 оба списка (однонаправленный и двунаправленный) используют вещественное информационное поле `double`, в работах 11.2–11.3 (стек и очередь) информационное поле имеет тип `char*`.

Все блок-схемы хранятся рядом с исходниками и отчётами в виде PNG-файлов `flowchart_*.png`
(для работ 5–10 схемы построены в редакторе `cpp-gost-studio-pro`, длинные схемы дополнительно
разбиты на части `*_partN.png`). В каждом отчёте есть титульный лист, постановка задачи варианта,
описание алгоритмов, блок-схемы, полный листинг, протокол тестирования, анализ результатов и выводы.

## Архивные материалы по лабораторной работе №7

Старые отдельные работы по функциям сохранены и остаются доступными:

| Работа | Код | Отчёт |
|:--|:--|:--|
| 7.1 — Перегрузка функций | [`lab7.1/lab7_1.cpp`](bachelor/semestr1/lab7.1/lab7_1.cpp) | [`Laba_7.1.docx`](bachelor/semestr1/lab7.1/Laba_7.1.docx) |
| 7.2 — Функции с переменным числом параметров | [`lab7.2/lab7_2.cpp`](bachelor/semestr1/lab7.2/lab7_2.cpp) | [`Laba_7.2.docx`](bachelor/semestr1/lab7.2/Laba_7.2.docx) |

## Дополнительные работы

| Работа | Код | Отчёт |
|:--|:--|:--|
| Функции (вариант 22: умалчиваемые параметры, вариадик, перегрузка и шаблон) и нелинейные уравнения: графическое решение, половинное деление, Ньютон, итерации | [`nonlinear/nonlinear.cpp`](bachelor/semestr1/nonlinear/nonlinear.cpp) | [`Laba_Nonlinear.docx`](bachelor/semestr1/nonlinear/Laba_Nonlinear.docx) |
| Ханойская башня — 5 колец | [`hanoi/hanoi.cpp`](bachelor/semestr1/hanoi/hanoi.cpp) | [`Laba_Hanoi.docx`](bachelor/semestr1/hanoi/Laba_Hanoi.docx) |
| Задача о восьми ферзях | [`queens/queens.cpp`](bachelor/semestr1/queens/queens.cpp) | [`Laba_Queens.docx`](bachelor/semestr1/queens/Laba_Queens.docx) |
| Матрица: главная и побочная диагонали | [`matrix/matrix.cpp`](bachelor/semestr1/matrix/matrix.cpp) | [`Laba_Matrix.docx`](bachelor/semestr1/matrix/Laba_Matrix.docx) |
| Прототипы функций | [`practice1/prototype.cpp`](bachelor/semestr1/practice1/prototype.cpp) | [`Laba_Practice_1.docx`](bachelor/semestr1/practice1/Laba_Practice_1.docx) |
| Ошибка вызова функции без прототипа | [`practice2/`](bachelor/semestr1/practice2) | [`Laba_Practice_2.docx`](bachelor/semestr1/practice2/Laba_Practice_2.docx) |

## Домашние задания

* [`HOmEWORK/FTasks`](HOmEWORK/FTasks) — задачи на массивы и сортировки.
* [`HOmEWORK/Sdacha`](HOmEWORK/Sdacha) — 7 задач для сдачи: указатели, структуры,
  динамические массивы, матрицы. Описание — в [`Sdacha/README.md`](HOmEWORK/Sdacha/README.md).
* [`HOmEWORK/Tasks`](HOmEWORK/Tasks) — дополнительные задачи: Фибоначчи, фигуры из звёзд,
  проверка скобок, сдвиг массива, разбор ссылок и указателей. Описание — в
  [`Tasks/README.md`](HOmEWORK/Tasks/README.md).

## Реферат

Материалы реферата лежат в [`REFERAT`](REFERAT).

## Структура репозитория

```text
LABS_PSTU/
├── bachelor/semestr1/   # лабораторные работы, отчёты и блок-схемы
├── HOmEWORK/            # домашние и дополнительные задачи
├── REFERAT/             # реферат
└── CMakeLists.txt       # сборка всех программ
```

## Как собрать и запустить

### Через CMake

```bash
cmake -S . -B build
cmake --build build
```

Исполняемые файлы появятся в `build/bin/` (в Windows — `build/bin/*.exe`).

### Через компилятор MSVC

```bat
cl /EHsc /utf-8 /Fe:program.exe program.cpp
program.exe
```

### Через g++

```bash
g++ -std=c++17 -o program program.cpp
./program
```

### Из VS Code

Открыть нужный `.cpp` и нажать `Ctrl+Shift+B` — используется задача
`cl.exe build active file`.

![картинка 1](https://m-dekor.by/catalog/1691/main.webp)
