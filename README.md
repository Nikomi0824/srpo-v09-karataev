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

## Практика 8: статический анализ

### Форматирование
- Файл `.clang-format`: `BasedOnStyle: Google`, `ColumnLimit: 100`.
- Команда: `find include src apps tests -type f \( -name "*.cpp" -o -name "*.h" \) -exec clang-format -i --style=file {} +`

### База компиляции
- Команда: `cmake -S . -B build-tidy -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON`
- Файл `build-tidy/compile_commands.json` создан.
- Из-за несовпадения форматов путей MSYS2 (`/d/...`) и Windows-путей, которые ожидает `clang-tidy.exe` (`D:/...`), анализ запускался с явными флагами:
  `--extra-arg=-Iinclude --extra-arg=-std=c++17`

### Анализ clang-tidy
Команда:
clang-tidy <файл> --header-filter=include/.*
-checks=-,bugprone-,clang-analyzer-,cppcoreguidelines-
--extra-arg=-Iinclude --extra-arg=-std=c++17

Прогон по файлам: `src/logger.cpp`, `apps/cli/main.cpp`, `apps/gui/main.cpp`.

### Исправлено
1. `include/logger.h` — 4 предупреждения `cppcoreguidelines-avoid-magic-numbers`
   (числа 10, 20, 30, 40). Заменены на именованные константы `kRankDebug`,
   `kRankInfo`, `kRankWarn`, `kRankError`. Значения рангов и контракт не изменились.
2. `apps/gui/main.cpp` — предупреждение `cppcoreguidelines-use-enum-class`
   для `enum ControlId`. Заменено на `enum class ControlId` с обращением
   `ControlId::kIdInput/kIdButton/kIdOutput`. Контракт оболочки не изменился.

### Осталось (осознанно не менялось)
- `apps/gui/main.cpp`: `cppcoreguidelines-avoid-magic-numbers` для координат и размеров
  элементов Win32 (10, 360, 25, 45, 30, 85, 120, 400, 250) — визуальные константы формы,
  их вынос не влияет на контракт.
- `apps/gui/main.cpp`: `cppcoreguidelines-pro-type-cstyle-cast` для `(HMENU)` и `(HBRUSH)` —
  стандартный идиом Win32 API.
- `apps/gui/main.cpp`: `cppcoreguidelines-avoid-non-const-global-variables` для
  `hInput/hButton/hOutput` — глобальные дескрипторы окна, требуются `WindowProc`.
- `apps/gui/main.cpp`: `cppcoreguidelines-pro-bounds-avoid-unchecked-container-access`
  для `&str[0]` при передаче буфера в Win32 API — стандартный способ получить указатель
  на данные `std::string`/`std::wstring`.

### Повторный прогон
После исправлений предупреждения `avoid-magic-numbers` (для рангов) и `use-enum-class`
не возвращаются. Сборка и `ctest` после правок: `100% tests passed`.

## Практика 9: профилирование и оптимизация

- Стенд: `docs/bench.cpp`, компиляция `g++ -std=c++17 -O2 -DNDEBUG`.
- Отчёт: `docs/perf.md`.
- Горячие точки: `format` (~11.5 мс) и `parse` (~8.4 мс); `name`/`passes` — < 1 мс.
- Оптимизация `format` через `reserve`/`append` дала эффект в пределах шума; результат (`checksum`) не изменился.
- Тесты: `ctest --test-dir build --output-on-failure` — `100% tests passed`.

## Практика 10: непрерывная интеграция (CI)

### Workflow
- Файл: `.gitverse/workflows/ci.yaml`.
- Триггеры: `push`, `pull_request`.
- Job `build_test` (runs-on: ubuntu-latest):
  1. Checkout (`actions/checkout@v4`).
  2. Install tools: `g++`, `cmake`, `make`, `libgtest-dev`.
  3. Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DSRPO_TESTS=OFF`.
  4. Build: `cmake --build build --parallel 2`.
  5. Build tests: `g++ -std=c++17 -Iinclude tests/test_logger.cpp src/logger.cpp -lgtest -lgtest_main -lpthread -o build/logger_tests`.
  6. Test: `./build/logger_tests`.

### Локальная проверка (перед пушем)
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DSRPO_TESTS=OFF
cmake --build build --parallel 2
g++ -std=c++17 -Iinclude tests/test_logger.cpp src/logger.cpp -lgtest -lgtest_main -lpthread -o build/logger_tests
./build/logger_tests

text
Ожидается: 8/8 PASSED.

### Где смотреть журналы CI
GitVerse → вкладка **Actions** (или **CI/CD**) → выбрать запуск → открыть шаги.
Первый упавший шаг — причина ошибки (Configure / Build / Test).

### Красный и зелёный запуск
- Красный: в ветке `feature/ci-cd` временно изменено ожидаемое значение в `tests/test_logger.cpp` (`EXPECT_EQ(Rang(e->level), 999)` вместо `30`). CI показал **Test failed** (в журнале CTest — несовпадение 30 и 999).
- Зелёный: значение возвращено на `30`, повторный push — все шаги успешны.
- История красного запуска сохранена в Actions как доказательство работы проверки.

## Практика 11: непрерывная доставка (CD)

### Job `deliver`
- Зависит от `build_test` (`needs: build_test`).
- Шаги: Checkout → Install tools → Configure Release → Build Release → Package artifact → Upload artifact.
- Создаётся архив `app-cli-release.tar.gz`, содержащий `app_cli` и `README.md`.

### Артефакты и предыдущая версия
- Артефакт доступен в интерфейсе GitVerse: вкладка **Actions** → выбрать запуск → **Artifacts** → скачать `app-cli-release`.
- Предыдущую версию можно получить, открыв более ранний успешный запуск и скачав его артефакт.