#include "logger.h"

#include <iostream>
#include <string>
#include <clocale>

#ifdef _WIN32
#include <windows.h>
#endif

/// <summary>
/// Точка входа в консольное приложение системы журналирования.
/// Запрашивает у пользователя одну строку, разбирает её через библиотеку и выводит результат.
/// </summary>
/// <returns>Код возврата: 0 — успешное завершение или штатный отказ.</returns>
int main() {

#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    setlocale(LC_ALL, "Russian.UTF-8");

    std::cout << "=== Система журналирования ===\n";
    std::cout << "Доступные уровни: Debug, Info, Warn, Error\n";
    std::cout << "Формат ввода: <Уровень> <Текст сообщения>\n";
    std::cout << "Пример: Warn disk almost full\n\n";

    const Level threshold = Level::Info;
    std::cout << "Текущий порог фильтрации: " << name(threshold) << "\n";
    std::cout << "Введите строку:\n> ";

    std::string line;
    if (!std::getline(std::cin, line) || line.empty()) {
        std::cout << "Отказ: пустой ввод\n";
        return 0;
    }

    auto e = parse(line);
    if (!e) {
        std::cout << "Отказ: неверный формат записи.\n";
        std::cout << "Ожидается: <Уровень> <Текст>, уровень из списка выше.\n";
        return 0;
    }

    std::cout << "1) Ранг уровня:        " << Rang(e->level) << "\n";
    std::cout << "2) Имя уровня:         " << name(e->level) << "\n";
    std::cout << "3) Отформатировано:    " << format(*e) << "\n";
    std::cout << "4) Проходит порог " << name(threshold) << ": "
              << (passes(*e, threshold) ? "да" : "нет") << "\n";

    return 0;
}