#pragma once

enum class Key
{
    None,
    Left,
    Right,
    Down,
    Rotate,
    HardDrop,
    Pause,
    Restart,
    Quit
};

Key readKey();