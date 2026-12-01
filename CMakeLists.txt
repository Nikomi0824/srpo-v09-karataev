cmake_minimum_required(VERSION 3.16)
project(srpo_v09 LANGUAGES CXX)

# Стандарт C++ на уровне проекта (цели унаследуют)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Опция для практики 5 (условная компиляция)
option(SRPO_WITH_EXTRA "Включить дополнительную проверку" OFF)

# --- Цель: Библиотека (ядро логики) ---
add_library(variant_core STATIC
    src/logger.cpp
)
# Подключаем заголовки (PUBLIC, чтобы их видели приложения)
target_include_directories(variant_core PUBLIC include)
# Задаем стандарт C++ свойством цели
target_compile_features(variant_core PUBLIC cxx_std_17)

# Если опция включена, добавляем макрос
if(SRPO_WITH_EXTRA)
    target_compile_definitions(variant_core PUBLIC SRPO_WITH_EXTRA=1)
endif()

# --- Цель: Консольное приложение ---
add_executable(app_cli apps/cli/main.cpp)
# Линкуем библиотеку
target_link_libraries(app_cli PRIVATE variant_core)

# --- Цель: Графическое приложение (Win32) ---
add_executable(app_gui apps/gui/main.cpp)
# Линкуем библиотеку и системные библиотеки для Win32
target_link_libraries(app_gui PRIVATE variant_core -mwindows -static)