#pragma once

#include <string>
#include <string_view>
#include <optional>

// Уровни журналирования
enum class Level { Debug, Info, Warn, Error };

// Запись журнала: уровень + текст сообщения
struct Entry {
    Level level;
    std::string text;
};

// --- Четыре операции карточки ---

// 1) Числовой ранг уровня
constexpr int Rang(Level i) {
    switch (i) {
    case Level::Debug: return 10;
    case Level::Info:  return 20;
    case Level::Warn:  return 30;
    case Level::Error: return 40;
    default:           return 0;
    }
}

// 2) Строковое имя уровня
constexpr std::string_view name(Level i) {
    switch (i) {
    case Level::Debug: return "Debug";
    case Level::Info:  return "Info";
    case Level::Warn:  return "Warn";
    case Level::Error: return "Error";
    default:           return {};
    }
}

// 3) Разбор имени уровня (обратная к name)
std::optional<Level> level_form_name(std::string_view name);

// 4) Проходит ли запись порог фильтрации
constexpr bool passes(const Entry& e, Level threshold) {
    return Rang(e.level) >= Rang(threshold);
}

// --- Правило отказа: разбор строки входа ---
// Возвращает std::nullopt, если:
//  - нет пробела между уровнем и текстом;
//  - уровень не распознан;
//  - текст пустой (одни пробелы).
std::optional<Entry> parse(std::string_view line);

// Форматирование записи в строку "<Уровень> <текст>"
std::string format(const Entry& e);