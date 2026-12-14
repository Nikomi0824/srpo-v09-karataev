cmake_minimum_required(VERSION 3.16)
project(srpo_v09 VERSION 0.1.0 LANGUAGES CXX)

# Стандарт C++ на уровне проекта
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Опции сборки ---
option(SRPO_WITH_EXTRA "Включить дополнительную проверку" OFF)
option(SRPO_TESTS "Собрать модульные тесты" ON)
option(SRPO_APPS "Собрать приложения (консоль и GUI)" ON)

# --- Цель: Библиотека (ядро логики) ---
add_library(logger STATIC
    src/logger.cpp
)

# Подключаем заголовки (PUBLIC, чтобы их видели приложения и тесты)
target_include_directories(logger PUBLIC include)

# Задаем стандарт C++ свойством цели
target_compile_features(logger PUBLIC cxx_std_17)

# Если опция включена, добавляем макрос
if(SRPO_WITH_EXTRA)
    target_compile_definitions(logger PUBLIC SRPO_WITH_EXTRA=1)
endif()

# --- Приложения ---
if(SRPO_APPS)
    # Консольное приложение
    add_executable(app_cli apps/cli/main.cpp)
    target_link_libraries(app_cli PRIVATE logger)

    # Графическое приложение (Win32)
    add_executable(app_gui apps/gui/main.cpp)
    # Линкуем библиотеку и системные библиотеки для Win32
    target_link_libraries(app_gui PRIVATE logger -mwindows -static)
endif()

# --- Тесты (Практики 6 и 7) ---
if(SRPO_TESTS)
    enable_testing()
    # Тесты собираются вручную (см. README), здесь только регистрируем для CTest
    add_test(NAME logger_tests COMMAND ${CMAKE_SOURCE_DIR}/build/logger_tests.exe)
endif()

# --- Установка (для conan create) ---
install(TARGETS logger ARCHIVE DESTINATION lib)
install(DIRECTORY include/ DESTINATION include)