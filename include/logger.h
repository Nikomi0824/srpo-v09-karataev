#pragma once

#include <string>
#include <string_view>
#include <optional>


enum class Level { Debug, Info, Warn, Error };


struct Entry {
    Level level;
    std::string text;
};


constexpr int Rang(Level i) {
    switch (i) {
    case Level::Debug: return 10;
    case Level::Info:  return 20;
    case Level::Warn:  return 30;
    case Level::Error: return 40;
    default:           return 0;
    }
}


constexpr std::string_view name(Level i) {
    switch (i) {
    case Level::Debug: return "Debug";
    case Level::Info:  return "Info";
    case Level::Warn:  return "Warn";
    case Level::Error: return "Error";
    default:           return {};
    }
}

std::optional<Level> level_form_name(std::string_view name);


constexpr bool passes(const Entry& e, Level threshold) {
    return Rang(e.level) >= Rang(threshold);
}


std::optional<Entry> parse(std::string_view line);

std::string format(const Entry& e);