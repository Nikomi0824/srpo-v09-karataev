#include <algorithm>
#include <chrono>
#include <iostream>
#include <string>
#include <vector>

#include "logger.h"

using Clock = std::chrono::steady_clock;

template <typename F>
double median_ms(F&& fn, int repeats_outer, int repeats_inner) {
  std::vector<double> times;
  times.reserve(repeats_outer);
  for (int r = 0; r < repeats_outer; ++r) {
    auto t0 = Clock::now();
    for (int i = 0; i < repeats_inner; ++i) fn();
    auto t1 = Clock::now();
    times.push_back(std::chrono::duration<double, std::milli>(t1 - t0).count());
  }
  std::sort(times.begin(), times.end());
  return times[times.size() / 2];
}

int main() {
  const std::vector<std::string> samples = {
      "Debug start", "Info ready", "Warn slow", "Error stop",
      "Warn disk almost full", "Info user logged in"};

  const int N = 500000;       // внутренних повторов
  const int R = 5;            // внешних повторов для медианы
  long long checksum = 0;

  // Готовим распарсенные записи заранее, чтобы parse не входил в замеры
  std::vector<Entry> entries;
  for (const auto& s : samples) {
    auto e = parse(s);
    if (e) entries.push_back(*e);
  }

  double t_parse = median_ms([&] {
    for (int i = 0; i < N; ++i) {
      auto e = parse(samples[i % samples.size()]);
      if (e) checksum += (long long)e->text.size();
    }
  }, R, 1);

  double t_name = median_ms([&] {
    for (int i = 0; i < N; ++i) {
      checksum += (long long)name(entries[i % entries.size()].level).size();
    }
  }, R, 1);

  double t_format = median_ms([&] {
    for (int i = 0; i < N; ++i) {
      checksum += (long long)format(entries[i % entries.size()]).size();
    }
  }, R, 1);

  double t_passes = median_ms([&] {
    for (int i = 0; i < N; ++i) {
      checksum += passes(entries[i % entries.size()], Level::Info) ? 1 : 0;
    }
  }, R, 1);

  std::cout << "checksum=" << checksum << "\n";
  std::cout << "parse:  " << t_parse << " ms\n";
  std::cout << "name:   " << t_name << " ms\n";
  std::cout << "format: " << t_format << " ms\n";
  std::cout << "passes: " << t_passes << " ms\n";
  return 0;
}