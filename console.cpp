#include "console.h"
#include <windows.h>

void moveCursorToTop()
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    COORD position;
    position.X = 0;
    position.Y = 0;

    SetConsoleCursorPosition(console, position);
}

void setCursorVisible(bool visible)
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO info;

    if (!GetConsoleCursorInfo(console, &info))
    {
        return;
    }

    info.bVisible = visible ? TRUE : FALSE;
    SetConsoleCursorInfo(console, &info);
}