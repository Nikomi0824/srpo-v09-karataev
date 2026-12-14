#include <gtest/gtest.h>

#include <string>

#include "logger.h"

// Тест 1: Успешный разбор и правильный ранг
TEST(LoggerTest, SuccessfulParse) {
  auto e = parse("Warn disk full");
  ASSERT_TRUE(e.has_value());
  EXPECT_EQ(e->level, Level::Warn);
  EXPECT_EQ(e->text, "disk full");

  EXPECT_EQ(Rang(e->level), 999);
  EXPECT_EQ(name(e->level), "Warn");
  EXPECT_EQ(format(*e), "Warn disk full");

  EXPECT_TRUE(passes(*e, Level::Info));
  EXPECT_FALSE(passes(*e, Level::Error));
}

// Тест 2: Отказ из-за неверного уровня
TEST(LoggerTest, RejectsBadLevel) {
  auto e = parse("Warning disk full");
  EXPECT_FALSE(e.has_value());
}

// Тест 3: Отказ из-за отсутствия текста
TEST(LoggerTest, RejectsEmptyText) {
  auto e = parse("Warn   ");
  EXPECT_FALSE(e.has_value());
}

// Тест 4: Отказ из-за отсутствия пробела
TEST(LoggerTest, RejectsNoSpace) {
  auto e = parse("WarnDisk");
  EXPECT_FALSE(e.has_value());
}

// Параметризованный тест для проверки разных уровней
class LevelPassing : public testing::TestWithParam<std::tuple<std::string, Level, int>> {};

TEST_P(LevelPassing, ChecksRang) {
  auto line = std::get<0>(GetParam());
  auto expected_level = std::get<1>(GetParam());
  auto expected_rang = std::get<2>(GetParam());

  auto e = parse(line);
  ASSERT_TRUE(e.has_value());
  EXPECT_EQ(e->level, expected_level);
  EXPECT_EQ(Rang(e->level), expected_rang);
}

INSTANTIATE_TEST_SUITE_P(Levels, LevelPassing,
                         testing::Values(std::make_tuple("Debug start", Level::Debug, 10),
                                         std::make_tuple("Info ready", Level::Info, 20),
                                         std::make_tuple("Warn slow", Level::Warn, 30),
                                         std::make_tuple("Error stop", Level::Error, 40)));