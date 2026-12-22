cmake_minimum_required(VERSION 3.20)
project(LABS_PSTU LANGUAGES CXX)

# Все программы курса собираются как отдельные исполняемые файлы.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Исходники записаны в UTF-8, поэтому MSVC нужно явно попросить об этом.
if(MSVC)
    add_compile_options(/utf-8)
endif()

# add_pstu_program(<имя цели> <путь к .cpp>)
function(add_pstu_program target_name source_file)
    add_executable(${target_name} "${source_file}")
    set_target_properties(${target_name} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/bin"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/bin"
    )
endfunction()

# ---------------------------------------------------------------------------
# Лабораторные работы (вариант 22)
# ---------------------------------------------------------------------------
add_pstu_program(lab0        "bachelor/semestr1/lab0/lab0.cpp")

add_pstu_program(lab1        "bachelor/semestr1/lab1/lab1.cpp")
add_pstu_program(lab1_2      "bachelor/semestr1/lab1/lab1_2.cpp")

add_pstu_program(lab2        "bachelor/semestr1/lab2/lab2.cpp")
add_pstu_program(lab3        "bachelor/semestr1/lab3/lab3.cpp")
add_pstu_program(lab4        "bachelor/semestr1/lab4/lab4.cpp")
add_pstu_program(lab5        "bachelor/semestr1/lab5/lab5.cpp")
add_pstu_program(lab6        "bachelor/semestr1/lab6/lab6.cpp")

add_pstu_program(lab7        "bachelor/semestr1/lab7/lab7.cpp")
add_pstu_program(lab7_1      "bachelor/semestr1/lab7.1/lab7_1.cpp")
add_pstu_program(lab7_2      "bachelor/semestr1/lab7.2/lab7_2.cpp")

add_pstu_program(lab8        "bachelor/semestr1/lab8/lab8.cpp")
add_pstu_program(lab9        "bachelor/semestr1/lab9/lab9.cpp")
add_pstu_program(lab10       "bachelor/semestr1/lab10/lab10.cpp")
add_pstu_program(lab11       "bachelor/semestr1/lab11/lab11.cpp")
add_pstu_program(lab11_1     "bachelor/semestr1/lab11.1/lab11_1.cpp")
add_pstu_program(lab11_2     "bachelor/semestr1/lab11.2/lab11_2.cpp")
add_pstu_program(lab11_3     "bachelor/semestr1/lab11.3/lab11_3.cpp")
add_pstu_program(nonlinear   "bachelor/semestr1/nonlinear/nonlinear.cpp")

# ---------------------------------------------------------------------------
# Дополнительные практические работы
# ---------------------------------------------------------------------------
add_pstu_program(hanoi       "bachelor/semestr1/hanoi/hanoi.cpp")
add_pstu_program(queens      "bachelor/semestr1/queens/queens.cpp")
add_pstu_program(matrix      "bachelor/semestr1/matrix/matrix.cpp")

add_pstu_program(practice1   "bachelor/semestr1/practice1/prototype.cpp")
add_pstu_program(practice2   "bachelor/semestr1/practice2/fixed.cpp")

# no_prototype.cpp намеренно не компилируется: это демонстрация ошибки C3861.
# add_pstu_program(practice2_error "bachelor/semestr1/practice2/no_prototype.cpp")

# ---------------------------------------------------------------------------
# Домашние задания
# ---------------------------------------------------------------------------
add_pstu_program(hw_task1            "HOmEWORK/FTasks/task1.cpp")
add_pstu_program(hw_task2            "HOmEWORK/FTasks/task2.cpp")
add_pstu_program(hw_task3            "HOmEWORK/FTasks/task3.cpp")
add_pstu_program(hw_arr_task1        "HOmEWORK/FTasks/arr_task/1.cpp")
add_pstu_program(hw_arr_task2        "HOmEWORK/FTasks/arr_task/2.cpp")
add_pstu_program(hw_arr_task4        "HOmEWORK/FTasks/arr_task/4.cpp")
add_pstu_program(hw_arr_sort1        "HOmEWORK/FTasks/arr_sorting/1.cpp")
add_pstu_program(hw_arr_sort2        "HOmEWORK/FTasks/arr_sorting/2.cpp")
add_pstu_program(hw_arr_sort3        "HOmEWORK/FTasks/arr_sorting/3.cpp")

add_pstu_program(hw_pointers1        "HOmEWORK/Sdacha/01_pointers/task1_swap.cpp")
add_pstu_program(hw_pointers2        "HOmEWORK/Sdacha/01_pointers/task2_array_sum.cpp")
add_pstu_program(hw_pointers3        "HOmEWORK/Sdacha/01_pointers/task3_array_max.cpp")
add_pstu_program(hw_pointers4        "HOmEWORK/Sdacha/01_pointers/task4_array_reverse.cpp")
add_pstu_program(hw_pointers5        "HOmEWORK/Sdacha/01_pointers/task5_string_copy.cpp")
add_pstu_program(hw_advertising      "HOmEWORK/Sdacha/02_advertising/advertising.cpp")
add_pstu_program(hw_salary           "HOmEWORK/Sdacha/03_salary/salary.cpp")
add_pstu_program(hw_array_resize     "HOmEWORK/Sdacha/04_array_resize/array_resize.cpp")
add_pstu_program(hw_replace_even     "HOmEWORK/Sdacha/05_replace_even/replace_even.cpp")
add_pstu_program(hw_diamond_ones     "HOmEWORK/Sdacha/06_diamond_ones/diamond_ones.cpp")
add_pstu_program(hw_diamond_border   "HOmEWORK/Sdacha/07_diamond_border/diamond_border.cpp")

add_pstu_program(hw_fibonacci        "HOmEWORK/Tasks/fibonacci.cpp")
add_pstu_program(hw_triangle         "HOmEWORK/Tasks/triangle.cpp")
add_pstu_program(hw_square           "HOmEWORK/Tasks/square.cpp")
add_pstu_program(hw_brackets         "HOmEWORK/Tasks/brackets.cpp")
add_pstu_program(hw_shift            "HOmEWORK/Tasks/shift.cpp")
add_pstu_program(hw_string_replace   "HOmEWORK/Tasks/string_replace.cpp")
add_pstu_program(hw_link1            "HOmEWORK/Tasks/link1.cpp")
add_pstu_program(hw_link2            "HOmEWORK/Tasks/link2.cpp")
add_pstu_program(hw_link3            "HOmEWORK/Tasks/link3.cpp")
add_pstu_program(hw_link4            "HOmEWORK/Tasks/link4.cpp")
add_pstu_program(hw_link5            "HOmEWORK/Tasks/link5.cpp")
