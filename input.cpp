#include "input.h"
#include <conio.h>

Key readKey()
{
    if (!_kbhit())
    {
        return Key::None;
    }

    int key = _getch();

    if (key == 0 || key == 224)
    {
        int special = _getch();

        switch (special)
        {
        case 75:
            return Key::Left;
        case 77:
            return Key::Right;
        case 80:
            return Key::Down;
        case 72:
            return Key::Rotate;
        default:
            return Key::None;
        }
    }

    switch (key)
    {
    case 'a':
    case 'A':
        return Key::Left;

    case 'd':
    case 'D':
        return Key::Right;

    case 's':
    case 'S':
        return Key::Down;

    case 'w':
    case 'W':
        return Key::Rotate;

    case ' ':
        return Key::HardDrop;

    case 'p':
    case 'P':
        return Key::Pause;

    case 'q':
    case 'Q':
        return Key::Quit;

    case 'r':
    case 'R':
        return Key::Restart;

    default:
        return Key::None;
    }
}