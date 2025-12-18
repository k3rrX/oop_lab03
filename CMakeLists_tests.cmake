cmake_minimum_required(VERSION 3.10)
project(FigureTests)

# Добавляем Google Test
add_subdirectory(libs/googletest)

# Основной исполняемый файл тестов
add_executable(FigureTests tests/gtest_simple.cpp)
target_link_libraries(FigureTests gtest)

# Подключаем наши заголовки
target_include_directories(FigureTests PRIVATE include)

# Для Windows
if(WIN32)
    target_compile_definitions(FigureTests PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
