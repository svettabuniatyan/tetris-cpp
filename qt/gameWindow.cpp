#include "sky.h"
#include <QStackedLayout>
#include <QFrame>
#include "gameWindow.h"

#include <QFont>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QShortcut>
#include <QVariant>
#include <QVBoxLayout>

#include <algorithm>

namespace {

const QColor well("#0c050b");
const QColor grid("#331321");
const QColor stacked("#c94177");
const QColor active("#ffb6d1");
const QColor guide("#ff86b4");

void paintBlock(QPainter& painter, const QRect& cell, const QColor& color) {
    const QRect tile = cell.adjusted(2, 2, -2, -2);
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);
    painter.setBrush(color.darker(132));
    painter.drawRect(tile);
    painter.setBrush(color);
    painter.drawRect(tile.adjusted(0,0,0,-3));
    painter.setBrush(color.lighter(125));
    painter.drawRect(tile.left()+2,tile.top()+2,tile.width()-4,2);
    painter.restore();
}

class BoardView : public QWidget {
public:
    explicit BoardView(const Game& game) : game_(game) {
        setMinimumSize(360, 408);
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        const int cellSize = std::min((width()-16) / Board::kWidth, (height()-16) / Board::kHeight);
        const int boardWidth = Board::kWidth * cellSize;
        const int boardHeight = Board::kHeight * cellSize;
        const QRect field((width() - boardWidth) / 2, (height() - boardHeight) / 2,
                          boardWidth, boardHeight);
        for(int k=12;k>=2;k-=2) {
            painter.setPen(QPen(QColor(255,68,138,18),k));
            painter.drawRect(field);
        }
        painter.fillRect(field, well);

        painter.setPen(grid);
        for (int col = 1; col < Board::kWidth; ++col) {
            const int x = field.left() + col * cellSize;
            painter.drawLine(x, field.top(), x, field.bottom());
        }
        for (int row = 1; row < Board::kHeight; ++row) {
            const int y = field.top() + row * cellSize;
            painter.drawLine(field.left(), y, field.right(), y);
        }
        painter.setPen(QColor("#ff92b9"));
        painter.drawRect(field.adjusted(0, 0, -1, -1));

        const Board& board = game_.getBoard();
        const Piece& piece = game_.currentPiece();
        const bool showPiece = !game_.isGameOver();
        const Piece ghost = showPiece ? game_.ghostPiece() : piece;
        for (int row = 0; row < Board::kHeight; ++row) {
            for (int col = 0; col < Board::kWidth; ++col) {
                const QRect cell(field.left() + col * cellSize, field.top() + row * cellSize,
                                 cellSize, cellSize);
                if (showPiece && piece.occupies(row, col)) {
                    paintBlock(painter, cell, active);
                } else if (board.cell(row, col) != 0) {
                    paintBlock(painter, cell, stacked);
                } else if (showPiece && ghost.occupies(row, col)) {
                    painter.fillRect(cell.adjusted(3, 3, -3, -3), QColor("#441326"));
                    painter.setPen(guide);
                    painter.drawRect(cell.adjusted(3, 3, -4, -4));
                }
            }
        }

        if (game_.isPaused() || game_.isGameOver()) {
            painter.fillRect(field, QColor(10, 2, 8, 225));
            painter.setPen(QPen(QColor("#ff93ba"), 2));
            painter.setBrush(QColor("#180811"));
            painter.drawRoundedRect(QRect(field.center().x()-150,field.center().y()-74,300,148),10,10);
            painter.setBrush(Qt::NoBrush);
            Neon::heart(painter,field.center().x()-10,field.center().y()-64,3);
            const QRect message(field.left(), field.center().y() - 42, field.width(), 40);
            QFont heading = font();
            heading.setPixelSize(29);
            heading.setBold(true);
            painter.setFont(heading);
            painter.setPen(QColor("#ffddec"));
            painter.drawText(message, Qt::AlignCenter,
                             game_.isGameOver() ? tr("GAME OVER") : tr("PAUSED"));

            painter.setFont(font());
            painter.setPen(QColor("#ffaacb"));
            painter.drawText(message.translated(0, 34), Qt::AlignCenter,
                             game_.isGameOver() ? tr("Press R to play again")
                                                : tr("Press P to resume"));
        }
    }

private:
    const Game& game_;
};

class NextPreview : public QWidget {
public:
    explicit NextPreview(const Game& game) : game_(game) {
        setFixedHeight(82);
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        const Piece& piece = game_.nextPiece();
        constexpr int cellSize = 21;
        QRect bounds;

        for (int row = 0; row < 4; ++row) {
            for (int col = 0; col < 4; ++col) {
                if (piece.cell(row, col)) {
                    bounds |= QRect(col * cellSize, row * cellSize, cellSize, cellSize);
                }
            }
        }
        const QPoint offset = rect().center() - bounds.center();

        for (int row = 0; row < 4; ++row) {
            for (int col = 0; col < 4; ++col) {
                if (piece.cell(row, col)) {
                    paintBlock(painter, QRect(offset.x() + col * cellSize,
                                              offset.y() + row * cellSize,
                                              cellSize, cellSize), active);
                }
            }
        }
    }

private:
    const Game& game_;
};

QLabel* makeLabel(const QString& text, const char* style) {
    auto* label = new QLabel(text);
    label->setProperty("role", style);
    return label;
}

QLabel* addStat(QGridLayout& layout, int row, int col, const QString& title) {
    auto* card = new QWidget;
    card->setProperty("card", true);
    auto* content = new QVBoxLayout(card);
    content->setContentsMargins(12, 8, 12, 8);
    content->setSpacing(2);
    content->addWidget(makeLabel(title, "caption"));
    auto* value = makeLabel(QString(), "value");
    content->addWidget(value);
    layout.addWidget(card, row, col);
    return value;
}

} // namespace

GameWindow::GameWindow(QWidget* parent) : QWidget(parent) {
    setWindowTitle(tr("Tetris"));
    setObjectName("gameWindow");
    resize(900, 710);

    setStyleSheet(R"(
        QWidget { font-family: "Consolas", "Courier New", monospace; }
        QFrame#manual { background: #0e060c; border: 2px solid #ff91b9; border-radius: 14px; }
        QPushButton[arcade="true"] { font-size: 16px; padding: 11px; border: 2px solid #ff99bf;
            background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #812347,stop:1 #2a0b1a); }
        QPushButton[arcade="true"]:hover { background: #a43563; }
        QWidget#gameWindow { background: #090408; }
        QLabel { color: #ffe2ee; background: transparent; font-size: 14px; }
        QPushButton#start { background: #ffb6d1; color: #2a0616; }
        QPushButton#start:hover { background: #ffdae9; }
        QLabel[role="title"] { font-size: 24px; font-weight: bold; color: #ffaaca; }
        QLabel[role="caption"] { font-size: 12px; font-weight: bold; color: #ff9bc1; }
        QLabel[role="value"] { font-size: 22px; font-weight: bold; color: #ffd1e3; }
        QLabel[role="control"] { color: #f6bbd6; }
        QWidget[card="true"] {
            background: #180811;
            border: 1px solid #9a4167;
            border-radius: 8px;
        }
        QPushButton {
            background: #44142b;
            color: #ffe2ee;
            border: 1px solid #ff92b9;
            border-radius: 3px;
            padding: 9px 6px;
            font-size: 13px;
            font-weight: bold;
        }
        QPushButton:hover, QPushButton:focus { border-color: #ffd1e3; }
        QPushButton:pressed { background: #9a2857; }
        QPushButton:disabled { color: #92536c; border-color: #9a4167; }
    )");

    pages_ = new QStackedLayout(this);
    pages_->setContentsMargins(0,0,0,0);
    auto* menu = new Neon::Screen(true);
    auto* panel = new QVBoxLayout(menu);
    panel->setSpacing(10);
    panel->addStretch();
    panel->addWidget(new Neon::Logo);
    record_ = makeLabel("", "caption");
    panel->addWidget(record_,0,Qt::AlignHCenter);
    panel->addSpacing(10);
    auto button = [&](const QString& text) {
        auto* b = new QPushButton(text);
        b->setFixedWidth(264);
        b->setProperty("arcade",true);
        b->setFocusPolicy(Qt::StrongFocus);
        panel->addWidget(b,0,Qt::AlignHCenter);
        return b;
    };
    resume_ = button(tr("CONTINUE"));
    auto* start = button(tr("> PLAY GAME"));
    start->setObjectName("start");
    auto* help = button(tr("HOW TO PLAY"));
    auto* quit = button(tr("QUIT"));
    panel->addStretch();
    pages_->addWidget(menu);
    auto* playPage = new Neon::Screen(false);
    pages_->addWidget(playPage);
    connect(start,&QPushButton::clicked,this,[this]{play(true);});
    connect(resume_,&QPushButton::clicked,this,[this]{play(false);});
    connect(quit,&QPushButton::clicked,this,&QWidget::close);
    auto* manual = new Neon::Screen(false);
    pages_->addWidget(manual);
    auto* center = new QVBoxLayout(manual);
    auto* frame = new QFrame;
    frame->setObjectName("manual");
    center->addWidget(frame,0,Qt::AlignCenter);
    auto* sheet = new QVBoxLayout(frame);
    sheet->setContentsMargins(32,26,32,26);
    sheet->setSpacing(18);
    sheet->addWidget(makeLabel(tr(">_< how to play"),"title"));
    auto* info = makeLabel(tr(
        "Fill a row to clear it. Leave room at the top\n"
        "for the next piece. Every 10 lines speed up the game.\n\n"
        "A / D   or   Left / Right    Move\n"
        "W       or   Up              Rotate\n"
        "S       or   Down            Move down\n"
        "Space                        Drop instantly\n"
        "P                            Pause / Resume\n"
        "R                            Restart\n"
        "Esc                          Menu / Continue\n"
        "Q                            Quit"),"control");
    info->setTextFormat(Qt::PlainText);
    info->setStyleSheet("border-top: 1px dashed #a3476d; padding-top: 18px; font-size: 16px;");
    sheet->addWidget(info);
    auto* back = new QPushButton(tr("< BACK    [Esc]"));
    sheet->addWidget(back);
    connect(help,&QPushButton::clicked,this,[this]{pages_->setCurrentIndex(2);});
    connect(back,&QPushButton::clicked,this,[this]{showMenu();});
    auto* root = new QVBoxLayout(playPage);

    root->setContentsMargins(32, 26, 32, 30);
    root->setSpacing(12);
    root->addWidget(makeLabel(tr(">_< tetris"), "title"));

    auto* body = new QHBoxLayout;
    body->setSpacing(20);
    root->addLayout(body, 1);

    boardView_ = new BoardView(game_);
    body->addWidget(boardView_, 1);

    auto* sidebar = new QWidget;
    sidebar->setFixedWidth(228);
    body->addWidget(sidebar);
    auto* sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(0, 0, 0, 0);
    sidebarLayout->setSpacing(10);

    auto* stats = new QGridLayout;
    stats->setSpacing(8);
    score_ = addStat(*stats, 0, 0, tr("Score"));
    best_ = addStat(*stats, 0, 1, tr("Best"));
    lines_ = addStat(*stats, 1, 0, tr("Lines"));
    level_ = addStat(*stats, 1, 1, tr("Level"));
    sidebarLayout->addLayout(stats);

    auto* nextCard = new QWidget;
    nextCard->setProperty("card", true);
    auto* nextLayout = new QVBoxLayout(nextCard);
    nextLayout->setContentsMargins(12, 8, 12, 8);
    nextLayout->setSpacing(0);
    nextLayout->addWidget(makeLabel(tr("Next piece"), "caption"));
    preview_ = new NextPreview(game_);
    nextLayout->addWidget(preview_);
    sidebarLayout->addWidget(nextCard);

    auto* buttons = new QHBoxLayout;
    buttons->setSpacing(8);
    pause_ = new QPushButton(tr("Pause"));
    auto* restart = new QPushButton(tr("Restart"));
    buttons->addWidget(pause_, 1);
    buttons->addWidget(restart, 1);
    sidebarLayout->addLayout(buttons);

    sidebarLayout->addSpacing(5);
    sidebarLayout->addWidget(makeLabel(tr("Controls"), "caption"));
    auto* controls = makeLabel(tr("A / D or ← / →   Move\n"
                                  "S or ↓   Down\n"
                                  "W or ↑   Rotate\n"
                                  "Space   Drop\n"
                                  "P   Pause     R   Restart\nQ   Quit"), "control");
    controls->setTextFormat(Qt::PlainText);
    sidebarLayout->addWidget(controls);
    auto* home = new QPushButton(tr("Menu   [Esc]"));
    sidebarLayout->addWidget(home);
    connect(home,&QPushButton::clicked,this,[this]{showMenu();});
    sidebarLayout->addStretch();

    auto* escape = new QShortcut(QKeySequence(Qt::Key_Escape),this);
    escape->setAutoRepeat(false);
    connect(escape,&QShortcut::activated,this,[this]{
        if (pages_->currentIndex()!=0) showMenu();
        else if (started_ && !game_.isGameOver()) play(false);
    });

    connect(pause_, &QPushButton::clicked, this, [this] { applyInput(Key::Pause); });
    connect(restart, &QPushButton::clicked, this, [this] { applyInput(Key::Restart); });

    addShortcut(Qt::Key_A, Key::Left, true);
    addShortcut(Qt::Key_Left, Key::Left, true);
    addShortcut(Qt::Key_D, Key::Right, true);
    addShortcut(Qt::Key_Right, Key::Right, true);
    addShortcut(Qt::Key_S, Key::Down, true);
    addShortcut(Qt::Key_Down, Key::Down, true);
    addShortcut(Qt::Key_W, Key::Rotate, true);
    addShortcut(Qt::Key_Up, Key::Rotate, true);
    addShortcut(Qt::Key_Space, Key::HardDrop);
    addShortcut(Qt::Key_P, Key::Pause);
    addShortcut(Qt::Key_R, Key::Restart);
    addShortcut(Qt::Key_Q, Key::Quit);

    connect(&dropTimer_, &QTimer::timeout, this, [this] {
        game_.tick();
        refresh();
    });
    showMenu();
}

void GameWindow::showMenu() {
    dropTimer_.stop();
    pages_->setCurrentIndex(0);
    record_->setText(tr("BEST SCORE    %1").arg(game_.getHighScore()));
    resume_->setVisible(started_ && !game_.isGameOver());
}

void GameWindow::play(bool newGame) {
    if (newGame) game_.handleInput(Key::Restart);
    else if (game_.isPaused()) game_.handleInput(Key::Pause);
    started_ = true;
    pages_->setCurrentIndex(1);
    refresh();
}

void GameWindow::addShortcut(int key, Key action, bool autoRepeat) {
    auto* shortcut = new QShortcut(QKeySequence(key), this);
    shortcut->setAutoRepeat(autoRepeat);
    connect(shortcut, &QShortcut::activated, this, [this, action] { applyInput(action); });
}

void GameWindow::applyInput(Key key) {
    if (pages_->currentIndex()!=1 && key!=Key::Quit) return;
    const bool changed = game_.handleInput(key);
    if (key == Key::Quit) {
        close();
        return;
    }

    if (changed) {
        if (key == Key::Restart || key == Key::Pause || key == Key::HardDrop) {
            dropTimer_.stop();
        }
        refresh();
    }
}

void GameWindow::refresh() {
    score_->setNum(game_.getScore());
    best_->setNum(game_.getHighScore());
    lines_->setNum(game_.getTotalLines());
    level_->setNum(game_.getLevel());

    pause_->setEnabled(!game_.isGameOver());
    pause_->setText(game_.isPaused() ? tr("Resume") : tr("Pause"));
    boardView_->update();
    preview_->update();

    if (game_.isPaused() || game_.isGameOver()) {
        dropTimer_.stop();
    } else if (!dropTimer_.isActive() || dropTimer_.interval() != game_.dropIntervalMs()) {
        dropTimer_.start(game_.dropIntervalMs());
    }
}
