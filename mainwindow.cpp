#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "level_loader.h"
#include "utility/darkeners.h"
#include <QMessageBox>
#include <QPainter>
#include <QCoreApplication>
#include <QDir>
#include <QUrl>

MainWindow::MainWindow(Game& game, Controller& controller, QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , game_(game)
    , controller_(controller)
    , timer_for_40ms_(new QTimer(this))
{
    ui->setupUi(this);
    controller_.SetRedrawCallback([this]() { this->repaint(); });
    connect(timer_for_40ms_, &QTimer::timeout, this, &MainWindow::on_timerTimeout);
    timer_for_40ms_->start(40);
    active_screen_ = std::make_unique<MenuScreen>();
    setFocusPolicy(Qt::StrongFocus);
    InitMusic();
}

MainWindow::~MainWindow() {
    delete ui;
    delete timer_for_40ms_;
}

void MainWindow::SaveBestTime(int seconds) {
    QFile file("best_time.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << seconds;
        file.close();
    }
}

int MainWindow::LoadBestTime() {
    QFile file("best_time.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        int best = in.readLine().toInt();
        file.close();
        return best;
    }
    return 999999;
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
    if (event->isAutoRepeat()) return;

    if (current_screen_ != ScreenType::GAME) {
        if (active_screen_) {
            active_screen_->OnKeyPress(event->key());
            ScreenType next = active_screen_->GetNextScreen();
            if (next != current_screen_) {
                current_screen_ = next;
                if (current_screen_ == ScreenType::GAME) StartGame();
                else if (current_screen_ == ScreenType::MENU) ReturnToMenu();
            }
        }
        return;
    }

    switch (event->key()) {
    case Qt::Key_Right: controller_.OnMoveKey(Direction::kRight); break;
    case Qt::Key_Left:  controller_.OnMoveKey(Direction::kLeft); break;
    case Qt::Key_Up:    controller_.OnMoveKey(Direction::kUp); break;
    case Qt::Key_Down:  controller_.OnMoveKey(Direction::kDown); break;
    case Qt::Key_Escape:
        current_screen_ = ScreenType::PAUSE;
        active_screen_ = std::make_unique<PauseScreen>();
        break;
    default: QWidget::keyPressEvent(event);
    }
}

void MainWindow::keyReleaseEvent(QKeyEvent* event) {
    if (event->isAutoRepeat()) return;
    if (current_screen_ != ScreenType::GAME) return;

    switch (event->key()) {
    case Qt::Key_Right: controller_.OnReleaseMoveKey(Direction::kRight); break;
    case Qt::Key_Left:  controller_.OnReleaseMoveKey(Direction::kLeft); break;
    case Qt::Key_Up:    controller_.OnReleaseMoveKey(Direction::kUp); break;
    case Qt::Key_Down:  controller_.OnReleaseMoveKey(Direction::kDown); break;
    default: QWidget::keyPressEvent(event);
    }
}

void MainWindow::paintEvent(QPaintEvent*) {
    QPainter q_painter(this);
    Painter painter(q_painter);

    if (current_screen_ != ScreenType::GAME) {
        if (!active_screen_) active_screen_ = std::make_unique<MenuScreen>();
        DrawContext ctx{ painter, RadialDarkener(CoordinateF(0,0), 0) };
        active_screen_->Draw(ctx, width(), height());
        return;
    }

    CoordinateF player_pos = game_.GetPlayer().GetExactPos();
    FlashlightDarkener flash_darkener(player_pos, 10, game_.GetPlayer().GetDirection(), 5);
    DrawContext draw_context{ painter, flash_darkener };

    painter.PreparePaint(player_pos, game_.GetField().GetRect(), {width(), height()});
    game_.DrawFrame(draw_context);

    q_painter.resetTransform();

    int offset = 10;
    for (const auto& item : game_.GetInventory().GetItems()) {
        if (item && item->AsKey()) {
            q_painter.drawPixmap(offset, 10, 48, 48, item->AsKey()->GetAsset().pixmap);
            offset += 52;
        }
    }

    int wx = width() - 60, wy = 10, ws = 48;
    q_painter.setPen(QPen(QColor(80,80,80),2));
    q_painter.setBrush(QColor(0,0,0,120));
    q_painter.drawRoundedRect(wx, wy, ws, ws, 8, 8);

    bool has_water = game_.GetInventory().FindItem([](auto& i){ return i->IsWater(); });
    if (has_water) {
        QPixmap drop(":/sprites/drop.png");
        if (!drop.isNull()) q_painter.drawPixmap(wx+4, wy+4, ws-8, ws-8, drop);
        else {
            q_painter.setBrush(QColor(40,140,255));
            q_painter.drawEllipse(wx+10, wy+6, 28, 36);
        }
    } else {
        q_painter.setBrush(QColor(80,80,80,150));
        q_painter.drawEllipse(wx+14, wy+10, 20, 28);
    }

    int rescued = game_.GetRescuedVictims();
    int total = game_.GetInitialVictims();
    int fires = game_.GetRemainingFires();
    int elapsed = game_timer_.isValid() ? game_timer_.elapsed()/1000 : 0;
    int remaining = std::max(0, 300 - elapsed);
    int best_time = LoadBestTime();

    q_painter.setPen(QPen(QColor(255,255,255), 2));
    q_painter.setBrush(QColor(0,0,0,200));
    q_painter.drawRoundedRect(width() - 150, 70, 140, 80, 10, 10);

    q_painter.setFont(QFont("Arial", 16, QFont::Bold));
    if(remaining < 60) q_painter.setPen(QColor(255,50,50));
    else if(remaining < 120) q_painter.setPen(QColor(255,200,50));
    else q_painter.setPen(QColor(100,255,100));
    q_painter.drawText(width() - 140, 95, QString("Time: %1 s").arg(remaining));

    q_painter.setFont(QFont("Arial", 13));
    q_painter.setPen(QPen(QColor(200,200,100), 1));
    if(best_time < 999999) {
        int best_min = best_time / 60;
        int best_sec = best_time % 60;
        q_painter.drawText(width() - 140, 125, QString("Best: %1:%2")
                                                   .arg(best_min).arg(best_sec,2,10,QChar('0')));
    } else {
        q_painter.drawText(width() - 140, 125, "Best: --:--");
    }

    setWindowTitle(QString("Robot | Saved: %1/%2 | Fires: %3").arg(rescued).arg(total).arg(fires));

    if (game_.IsMissionComplete() && !mission_complete_shown_) {
        mission_complete_shown_ = true;
        int elapsed_final = game_timer_.elapsed()/1000;
        int best = LoadBestTime();
        if (elapsed_final < best) {
            SaveBestTime(elapsed_final);
        }
        if (!victory_music_started_) {
            victory_music_started_ = true;
            PlayMusicTrack("victory.mp3");
        }
        current_screen_ = ScreenType::VICTORY;
        active_screen_ = std::make_unique<VictoryScreen>(elapsed_final, rescued*100);
    }

    if (elapsed >= 300 && !game_.IsMissionComplete() && current_screen_ == ScreenType::GAME) {
        current_screen_ = ScreenType::DEFEAT_TIME;
        active_screen_ = std::make_unique<DefeatTimeScreen>();
    }
}

void MainWindow::on_timerTimeout() {
    if (current_screen_ == ScreenType::GAME) {
        controller_.Tick();
        CheckGameEnd();
    } else if (active_screen_) {
        active_screen_->Update(40);
    }
    repaint();
}

void MainWindow::StartGame() {
    game_.Reset(game_.GetField().GetRect());
    LevelLoader loader;
    loader.LoadFromFile(game_, ":/resources/levels/main_level.json");
    mission_complete_shown_ = false;
    victory_music_started_ = false;
    PlayMusicTrack("music.mp3");
    game_timer_.start();
    repaint();
}

void MainWindow::ReturnToMenu() {
    active_screen_ = std::make_unique<MenuScreen>();
    mission_complete_shown_ = false;
    victory_music_started_ = false;
    PlayMusicTrack("music.mp3");
}

void MainWindow::CheckGameEnd() {
    if (game_.IsMissionComplete() && current_screen_ == ScreenType::GAME && !mission_complete_shown_) {
        mission_complete_shown_ = true;
        int elapsed = game_timer_.elapsed()/1000;
        int best = LoadBestTime();
        if (elapsed < best) {
            SaveBestTime(elapsed);
        }
        if (!victory_music_started_) {
            victory_music_started_ = true;
            PlayMusicTrack("victory.mp3");
        }
        current_screen_ = ScreenType::VICTORY;
        active_screen_ = std::make_unique<VictoryScreen>(elapsed, game_.GetRescuedVictims()*100);
    }
}

void MainWindow::InitMusic() {
    if (music_player_) return;

    music_player_ = new QMediaPlayer(this);
    music_output_ = new QAudioOutput(this);
    music_player_->setAudioOutput(music_output_);
    music_output_->setVolume(0.4);

    PlayMusicTrack("music.mp3");
}

QString MainWindow::FindMusicFile(const QString& file_name) const {
    const QString app_dir = QDir::cleanPath(QCoreApplication::applicationDirPath());
    const QString cwd = QDir::cleanPath(QDir::currentPath());

    QStringList candidates;
    QSet<QString> dedup;
    auto addCandidate = [&](const QString& path) {
        const QString clean = QDir::cleanPath(path);
        if (!dedup.contains(clean)) {
            dedup.insert(clean);
            candidates << clean;
        }
    };

    addCandidate(app_dir + "/music/" + file_name);
    addCandidate(cwd + "/music/" + file_name);

    auto addParentCandidates = [&](const QString& start_dir) {
        QDir d(start_dir);
        for (int i = 0; i < 8; ++i) {
            addCandidate(d.filePath("music/" + file_name));
            if (!d.cdUp()) {
                break;
            }
        }
    };
    addParentCandidates(app_dir);
    addParentCandidates(cwd);

    for (const auto& c : candidates) {
        if (QFile::exists(c)) {
            return c;
        }
    }

    qWarning() << "Music file not found for" << file_name;
    return {};
}

void MainWindow::PlayMusicTrack(const QString& file_name) {
    if (!music_player_) return;
    const QString selected = FindMusicFile(file_name);
    if (selected.isEmpty()) return;

    music_player_->setSource(QUrl::fromLocalFile(selected));
    music_player_->setLoops(QMediaPlayer::Infinite);
    music_player_->play();
}
