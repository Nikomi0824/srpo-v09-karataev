#include <windows.h>
#include <commctrl.h>

#include <string>
#include <vector>

#include "logger.h"

/// <summary>
/// Идентификаторы элементов управления (ресурсы окна).
/// </summary>
enum class ControlId : int {
  kIdInput = 101,
  kIdButton = 102,
  kIdOutput = 103,
};

/// <summary>
/// Глобальные дескрипторы (хэндлы) элементов интерфейса.
/// </summary>
HWND hInput, hButton, hOutput;

/// <summary>
/// Вспомогательная функция для конвертации строки из UTF-8 (std::string)
/// в UTF-16 (std::wstring), которую понимает Windows API (функции с суффиксом W).
/// </summary>
/// <param name="utf8">Строка в кодировке UTF-8.</param>
/// <returns>Строка в кодировке UTF-16 (широкие символы).</returns>
std::wstring Utf8ToUtf16(const std::string& utf8) {
  if (utf8.empty()) return std::wstring();

  int size_needed = MultiByteToWideChar(CP_UTF8, 0, &utf8[0], (int)utf8.size(), NULL, 0);
  std::wstring wstrTo(size_needed, 0);

  MultiByteToWideChar(CP_UTF8, 0, &utf8[0], (int)utf8.size(), &wstrTo[0], size_needed);
  return wstrTo;
}

/// <summary>
/// Функция обратного вызова (Callback) для обработки сообщений главного окна.
/// Сюда Windows отправляет события: создание окна, нажатие кнопок, закрытие и т.д.
/// </summary>
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
  if (uMsg == WM_CREATE) {
    hInput = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
                             10, 10, 360, 25, hwnd,
                             (HMENU)static_cast<int>(ControlId::kIdInput), NULL, NULL);

    hButton = CreateWindowExW(0, L"BUTTON", L"Обработать запись", WS_CHILD | WS_VISIBLE, 10, 45,
                              360, 30, hwnd,
                              (HMENU)static_cast<int>(ControlId::kIdButton), NULL, NULL);

    hOutput = CreateWindowExW(0, L"STATIC", L"Результат появится здесь...",
                              WS_CHILD | WS_VISIBLE | SS_LEFT, 10, 85, 360, 120, hwnd,
                              (HMENU)static_cast<int>(ControlId::kIdOutput), NULL, NULL);

    return 0;
  }

  if (uMsg == WM_COMMAND &&
      LOWORD(wParam) == static_cast<UINT>(ControlId::kIdButton)) {
    int len = GetWindowTextLengthW(hInput);
    std::wstring wtext(len + 1, L'\0');
    GetWindowTextW(hInput, &wtext[0], len + 1);
    std::wstring wtextTrimmed = wtext.c_str();

    std::string text;
    int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wtextTrimmed[0], (int)wtextTrimmed.size(),
                                          NULL, 0, NULL, NULL);
    text.resize(size_needed);
    WideCharToMultiByte(CP_UTF8, 0, &wtextTrimmed[0], (int)wtextTrimmed.size(), &text[0],
                        size_needed, NULL, NULL);

    auto e = parse(text);
    if (!e) {
      SetWindowTextW(hOutput, L"Отказ: неверный формат записи.\nОжидается: <Уровень> <Текст>");
      return 0;
    }

    Level threshold = Level::Info;
    std::string result = "1) Ранг: " + std::to_string(Rang(e->level)) + "\r\n" +
                         "2) Имя: " + std::string(name(e->level)) + "\r\n" +
                         "3) Формат: " + format(*e) + "\r\n" +
                         "4) Проходит: " + (passes(*e, threshold) ? "да" : "нет");

    std::wstring wresult = Utf8ToUtf16(result);
    SetWindowTextW(hOutput, wresult.c_str());
    return 0;
  }

  if (uMsg == WM_DESTROY) {
    PostQuitMessage(0);
    return 0;
  }

  return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

/// <summary>
/// Главная точка входа в приложение.
/// Настраивает консоль, регистрирует класс окна и запускает цикл обработки сообщений.
/// </summary>
int main() {
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);

  HINSTANCE hInstance = GetModuleHandle(NULL);

  WNDCLASSW wc = {};
  wc.lpfnWndProc = WindowProc;
  wc.hInstance = hInstance;
  wc.lpszClassName = L"LoggerGuiClass";
  wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
  wc.hCursor = LoadCursor(NULL, IDC_ARROW);
  RegisterClassW(&wc);

  HWND hwnd = CreateWindowExW(0, L"LoggerGuiClass", L"Система журналирования (Win32 GUI)",
                              WS_OVERLAPPEDWINDOW ^ WS_THICKFRAME ^ WS_MAXIMIZEBOX, CW_USEDEFAULT,
                              CW_USEDEFAULT, 400, 250, NULL, NULL, hInstance, NULL);

  if (hwnd == NULL) return 0;

  ShowWindow(hwnd, SW_SHOW);

  MSG msg = {};
  while (GetMessage(&msg, NULL, 0, 0)) {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }
  return 0;
}