#pragma once

#include <optional>
#include <string>
#include <string_view>

constexpr int kRankDebug = 10;
constexpr int kRankInfo = 20;
constexpr int kRankWarn = 30;
constexpr int kRankError = 40;

enum class Level { Debug, Info, Warn, Error };

struct Entry {
  Level level;
  std::string text;
};

constexpr int Rang(Level i) {
  switch (i) {
    case Level::Debug:
      return kRankDebug;
    case Level::Info:
      return kRankInfo;
    case Level::Warn:
      return kRankWarn;
    case Level::Error:
      return kRankError;
    default:
      return 0;
  }
}

constexpr std::string_view name(Level i) {
  switch (i) {
    case Level::Debug:
      return "Debug";
    case Level::Info:
      return "Info";
    case Level::Warn:
      return "Warn";
    case Level::Error:
      return "Error";
    default:
      return {};
  }
}

std::optional<Level> level_form_name(std::string_view name);

constexpr bool passes(const Entry& e, Level threshold) { return Rang(e.level) >= Rang(threshold); }

std::optional<Entry> parse(std::string_view line);

std::string format(const Entry& e);