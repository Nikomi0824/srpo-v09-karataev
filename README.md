# Практика 1 — Уровень журнала

**Вариант:** №09 — «Уровень журнала»
**ФИО / группа:** Каратаев В. А. / 956-M

## Что делают четыре операции
1. `Rang(Level)` — числовой ранг уровня (Debug=10, Info=20, Warn=30, Error=40).
2. `name(Level)` — строковое имя уровня.
3. `format(Entry)` — форматирование записи в строку "<Уровень> <текст>".
4. `passes(Entry, threshold)` — проходит ли запись порог фильтрации.

Правило отказа: `parse` возвращает `std::nullopt`, если нет пробела между
уровнем и текстом, уровень не распознан или текст пустой. Оболочка в этом
случае печатает «Отказ: неверный формат записи» и завершается штатно.

## ОС и инструменты
- ОС: Windows 11 x64
- Компилятор: g++ (MinGW-w64) версия ...
  Проверка: `g++ --version`
- (или MSVC: `cl` из x64 Native Tools, версия ...)

## Сборка
Debug:

## Сборка (Makefile)
Для сборки используется Makefile. Перед сборкой убедитесь, что установлен `make` (или `mingw32-make` для Windows).

- Сборка в режиме Debug: `make` (или `make BUILD=debug`)
- Сборка в режиме Release: `make BUILD=release`
- Параллельная сборка: `make -j4`
- Очистка проекта: `make clean`

Цели Makefile:
- `all` — собрать приложение.
- `build/%.o` — скомпилировать объектный файл.
- `$(TARGET)` — слинковать приложение.
- `clean` — удалить папку build и исполняемый файл.

Инкрементальная сборка: при изменении одного `.cpp` файла пересобирается только соответствующий `.o` файл, а затем выполняется линковка. Заголовочные файлы (`.h`) в зависимостях явно не указаны, поэтому их изменение пока не триггерит пересборку.

## Сборка через CMake (Практика 5)
Для сборки используется CMake. Генерация файлов сборки происходит во внешних каталогах, чтобы не засорять исходники.

- Сборка Debug: 
  `cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug`
  `cmake --build build`
- Сборка Release:
  `cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release`
  `cmake --build build-release`

- Опция `SRPO_WITH_EXTRA`:
  По умолчанию `OFF`. Включается флагом `-DSRPO_WITH_EXTRA=ON` при конфигурации. Добавляет макрос `SRPO_WITH_EXTRA=1` при компиляции библиотеки.

### Цели CMake
- `variant_core` — статическая библиотека с логикой логгера.
- `app_cli` — консольное приложение.
- `app_gui` — графическое приложение (Win32).

## Практики 6–7: зависимости и тестирование

### Тестовый фреймворк
- GoogleTest (пакет MSYS2 UCRT64: `mingw-w64-ucrt-x86_64-gtest`).
- Профиль Conan: `compiler=gcc`, `compiler.version=16`, `compiler.cppstd=17`,
  `compiler.libcxx=libstdc++11`, `build_type=Release`.

### Сборка тестов
Из-за конфликта путей заголовков UCRT64 при подключении GTest через CMake
тесты собираются отдельной командой:

    g++ -std=c++17 -Iinclude -isystem /ucrt64/include/c++/16.2.0 -isystem /ucrt64/include \
        tests/test_logger.cpp src/logger.cpp \
        -L/ucrt64/lib -lgtest -lgtest_main -lpthread \
        -o build/logger_tests.exe

Запуск через CTest:

    ctest --test-dir build --output-on-failure

Результат: 100% tests passed (8 тестов: 4 обычных + 4 параметризованных).

### Покрытие
Сборка с `--coverage`, запуск тестов и отчёт:

    g++ -std=c++17 --coverage -Iinclude \
        -isystem /ucrt64/include/c++/16.2.0 -isystem /ucrt64/include \
        tests/test_logger.cpp src/logger.cpp \
        -L/ucrt64/lib -lgtest -lgtest_main -lpthread \
        -o build/logger_tests_cov.exe
    ./build/logger_tests_cov.exe
    python3 -m gcovr -r . --txt --object-directory build

Итог покрытия: **TOTAL 92%** (logger.cpp — 95%, test_logger.cpp — 100%).