#include "painter.hpp"

#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
void ClearConsole()
{
#ifdef _WIN32
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (output != nullptr && output != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(output, &info)) {
        const COORD home = {0, 0};
        const DWORD cells = static_cast<DWORD>(info.dwSize.X) * static_cast<DWORD>(info.dwSize.Y);
        DWORD written = 0;
        FillConsoleOutputCharacterA(output, ' ', cells, home, &written);
        FillConsoleOutputAttribute(output, info.wAttributes, cells, home, &written);
        SetConsoleCursorPosition(output, home);
        return;
    }
#endif
    std::cout << "\x1B[2J\x1B[H";
}
}

void Painter::DrawImage(const std::vector<std::string>& image)
{
    ClearConsole();
    for (const std::string& row : image) {
        std::cout << row << '\n';
    }
    std::cout.flush();
}

void Painter::WriteText(const Point&, const std::string& text)
{
    std::cout << text;
}

