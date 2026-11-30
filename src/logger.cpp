#include "logger.h"

std::optional<Level> level_form_name(std::string_view name) {
    if (name == "Debug") return Level::Debug;
    if (name == "Info")  return Level::Info;
    if (name == "Warn")  return Level::Warn;
    if (name == "Error") return Level::Error;
    return std::nullopt;
}

std::optional<Entry> parse(std::string_view line) {
    auto sp = line.find(' ');
    if (sp == std::string_view::npos) return std::nullopt;

    auto level = level_form_name(line.substr(0, sp));
    if (!level) return std::nullopt;

    auto text = line.substr(sp + 1);
    auto first = text.find_first_not_of(' ');
    if (first == std::string_view::npos) return std::nullopt;

    return Entry{ *level, std::string(text.substr(first)) };
}

std::string format(const Entry& e) {
    std::string s(name(e.level));
    s += ' ';
    s += e.text;
    return s;
}