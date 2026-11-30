# Переменные
CXX ?= g++
BUILD ?= debug
CXXFLAGS ?= -std=c++17 -Wall -Iinclude

# Настройка флагов в зависимости от режима
ifeq ($(BUILD),release)
    CXXFLAGS += -O2 -DNDEBUG
else
    CXXFLAGS += -g -O0
endif

# Имена целей и объектных файлов
TARGET_CLI = app
TARGET_GUI = app_gui

OBJS_CLI = build/cli_main.o build/logger.o
OBJS_GUI = build/gui_main.o build/logger.o

# Главная цель (по умолчанию собирает всё)
all: $(TARGET_CLI) $(TARGET_GUI)

# --- Сборка консольного приложения ---
$(TARGET_CLI): $(OBJS_CLI)
	$(CXX) $^ -o $@

# --- Сборка GUI приложения (Win32) ---
$(TARGET_GUI): $(OBJS_GUI)
	$(CXX) $^ -o $@ -mwindows -static

# --- Правила для объектных файлов ---
# 1. Общая библиотека (logger.cpp)
build/logger.o: src/logger.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 2. Консольный main
build/cli_main.o: apps/cli/main.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 3. GUI main
build/gui_main.o: apps/gui/main.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

# --- Очистка ---
clean:
	rm -rf build $(TARGET_CLI).exe $(TARGET_GUI).exe