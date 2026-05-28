#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "controller.h"
#include "game.h"
#include "screen.h"

#include <QMainWindow>
#include <QKeyEvent>
#include <QPaintEvent>
#include <QTimer>
#include <QElapsedTimer>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QFile>
#include <QTextStream>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(Game& game, Controller& controller, QWidget* parent = nullptr);
    ~MainWindow();

    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void paintEvent(QPaintEvent* event) override;

private slots:
    void on_timerTimeout();

private:
    void StartGame();
    void ReturnToMenu();
    void CheckGameEnd();
    void SaveBestTime(int seconds);
    int LoadBestTime();

    Ui::MainWindow* ui;
    Game& game_;
    Controller& controller_;
    QTimer* timer_for_40ms_;
    bool mission_complete_shown_ = false;

    ScreenType current_screen_ = ScreenType::MENU;
    std::unique_ptr<BaseScreen> active_screen_;
    QElapsedTimer game_timer_;

    QMediaPlayer* music_player_ = nullptr;
    QAudioOutput* music_output_ = nullptr;
    void InitMusic();
    QString FindMusicFile(const QString& file_name) const;
    void PlayMusicTrack(const QString& file_name);
    bool victory_music_started_ = false;
};

#endif
