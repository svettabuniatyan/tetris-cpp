#pragma once

#include "game.h"

#include <QTimer>
#include <QWidget>

class QStackedLayout;
class QLabel;
class QPushButton;

class GameWindow : public QWidget {
public:
    explicit GameWindow(QWidget* parent = nullptr);

private:
    void addShortcut(int key, Key action, bool autoRepeat = false);
    void applyInput(Key key);
    void refresh();

    void showMenu();
    void play(bool newGame);
    QStackedLayout* pages_;
    QPushButton* resume_;
    QLabel* record_;
    bool started_ = false;
    Game game_;
    QTimer dropTimer_;
    QWidget* boardView_;
    QWidget* preview_;
    QLabel* score_;
    QLabel* best_;
    QLabel* lines_;
    QLabel* level_;
    QPushButton* pause_;
};
