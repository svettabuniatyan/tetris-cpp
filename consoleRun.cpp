#include "game.h"
#include "console.h"

#include <chrono>
#include <cstdlib>
#include <thread>

void Game::run()
{
    auto lastDrop = std::chrono::steady_clock::now();

    std::system("cls");
    setCursorVisible(false);
    draw();

    while (running)
    {
        Key key = readKey();
        bool redraw = handleInput(key);

        if (key == Key::Pause ||
            key == Key::Restart ||
            (key == Key::HardDrop && redraw))
        {
            lastDrop = std::chrono::steady_clock::now();
        }

        if (!running)
            break;

        if (paused || gameOver)
        {
            if (redraw)
            {
                draw();
            }

            std::this_thread::sleep_for(
                std::chrono::milliseconds(10));

            continue;
        }

        auto now = std::chrono::steady_clock::now();

        auto elapsed =
            std::chrono::duration_cast<std::chrono::milliseconds>(
                now - lastDrop)
                .count();

        int dropInterval = dropIntervalMs();

        if (elapsed >= dropInterval)
        {
            tick();

            redraw = true;
            lastDrop = now;
        }

        if (redraw)
        {
            draw();
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(10));
    }

    setCursorVisible(true);
}

