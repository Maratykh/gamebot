#include "screen.h"
#include "utility/painter.h"
#include <QApplication>

MenuScreen::MenuScreen() {
    bg_.load(":/resources/sprites/menu_bg.png");
}

void MenuScreen::Draw(DrawContext& context, int width, int height) const {
    QPainter& p = context.painter.GetPainter();

    if(!bg_.isNull()) {
        p.drawPixmap(0, 0, width, height, bg_);
    } else {
        p.fillRect(0, 0, width, height, QColor(20,25,45));
    }

    QFont titleFont("Arial", 44, QFont::Bold);
    p.setFont(titleFont);
    p.setPen(QPen(QColor(255,200,80), 2));
    QString title = "ROBOT RESCUER";
    QFontMetrics fmTitle(titleFont);
    int titleWidth = fmTitle.horizontalAdvance(title);
    int titleX = (width - titleWidth) / 2;
    int titleY = height / 3;
    p.drawText(titleX, titleY, title);

    p.setFont(QFont("Arial", 20));
    p.setPen(QPen(QColor(200,200,200)));
    QString subtitle = "Save victims and extinguish fires";
    QFontMetrics fmSub(subtitle);
    int subWidth = fmSub.horizontalAdvance(subtitle);
    p.drawText((width - subWidth) / 2 - 80, titleY + 50, subtitle);

    int btn_w = 240;
    int btn_h = 55;
    int btn_x = width/2 - btn_w/2;
    int startY = titleY + 120;

    if(selected_option_ == 0) {
        p.fillRect(btn_x, startY, btn_w, btn_h, QColor(255,200,80,100));
        p.setPen(QPen(QColor(255,220,120), 3));
    } else {
        p.setPen(QPen(QColor(255,255,255,180), 2));
    }
    p.setFont(QFont("Arial", 24, selected_option_ == 0 ? QFont::Bold : QFont::Normal));
    p.drawText(width/2 - 50, startY + 38, "START");

    int exitY = startY + 80;
    if(selected_option_ == 1) {
        p.fillRect(btn_x, exitY, btn_w, btn_h, QColor(255,100,80,100));
        p.setPen(QPen(QColor(255,140,120), 3));
    } else {
        p.setPen(QPen(QColor(255,255,255,180), 2));
    }
    p.drawText(width/2 - 45, exitY + 38, "EXIT");

    p.setFont(QFont("Arial", 13));
    p.setPen(QPen(QColor(200,200,200,150)));
    p.drawText(width/2 - 150, height - 40, "UP/DOWN - SELECT    ENTER - CONFIRM");
}
void MenuScreen::OnKeyPress(int key) {
    if(key == Qt::Key_Up) selected_option_ = 0;
    else if(key == Qt::Key_Down) selected_option_ = 1;
    else if(key == Qt::Key_Return || key == Qt::Key_Enter) {
        if(selected_option_ == 0) next_screen_ = ScreenType::GAME;
        else QApplication::quit();
    }
}

ScreenType MenuScreen::GetNextScreen() const { return next_screen_; }

VictoryScreen::VictoryScreen(int time, int score) : time_taken_(time), score_(score) {
    bg_.load(":/resources/sprites/menu_bg.png");
}

void VictoryScreen::Draw(DrawContext& context, int width, int height) const {
    QPainter& p = context.painter.GetPainter();

    if(!bg_.isNull()) {
        p.drawPixmap(0, 0, width, height, bg_);
    } else {
        p.fillRect(0, 0, width, height, QColor(30,40,25));
    }

    p.setFont(QFont("Arial", 52, QFont::Bold));
    p.setPen(QPen(QColor(255,220,80), 3));
    p.drawText(width/2 - 120, 120, "VICTORY!");

    p.setFont(QFont("Arial", 24));
    p.setPen(QPen(QColor(180,255,180)));
    p.drawText(width/2 - 110, 190, "MISSION COMPLETE");

    p.setFont(QFont("Arial", 20));
    p.setPen(QPen(QColor(220,220,255)));
    int minutes = time_taken_ / 60;
    int seconds = time_taken_ % 60;
    p.drawText(80, 280, QString("TIME: %1:%2").arg(minutes).arg(seconds,2,10,QChar('0')));
    p.drawText(80, 330, QString("SCORE: %1").arg(score_));
    p.drawText(80, 380, "ALL VICTIMS RESCUED");
    p.drawText(80, 430, "ALL FIRES EXTINGUISHED");

    p.setFont(QFont("Arial", 14));
    p.setPen(QPen(QColor(180,180,150)));
    p.drawText(width/2 - 140, height - 50, "PRESS ENTER TO CONTINUE");
}

void VictoryScreen::OnKeyPress(int key) {
    if(key == Qt::Key_Return || key == Qt::Key_Enter || key == Qt::Key_Escape) {
        next_screen_ = ScreenType::MENU;
    }
}

ScreenType VictoryScreen::GetNextScreen() const { return next_screen_; }

DefeatTimeScreen::DefeatTimeScreen() {
    bg_.load(":/resources/sprites/menu_bg.png");
}

void DefeatTimeScreen::Draw(DrawContext& context, int width, int height) const {
    QPainter& p = context.painter.GetPainter();

    if(!bg_.isNull()) {
        p.drawPixmap(0, 0, width, height, bg_);
    } else {
        p.fillRect(0, 0, width, height, QColor(45,25,25));
    }

    p.setFont(QFont("Arial", 48, QFont::Bold));
    p.setPen(QPen(QColor(255,100,80), 3));
    p.drawText(width/2 - 110, 120, "TIME OUT!");

    p.setFont(QFont("Arial", 24));
    p.setPen(QPen(QColor(255,160,100)));
    p.drawText(width/2 - 100, 190, "MISSION FAILED");

    p.setFont(QFont("Arial", 20));
    p.setPen(QPen(QColor(255,180,180)));
    p.drawText(80, 280, "YOU RAN OUT OF TIME");
    p.drawText(80, 330, "NOT ALL VICTIMS WERE RESCUED");
    p.drawText(80, 380, "NOT ALL FIRES WERE EXTINGUISHED");

    p.setFont(QFont("Arial", 14));
    p.setPen(QPen(QColor(180,150,150)));
    p.drawText(width/2 - 210, height - 50, "ENTER - TRY AGAIN    ESC - MENU");
}

void DefeatTimeScreen::OnKeyPress(int key) {
    if(key == Qt::Key_Return || key == Qt::Key_Enter) next_screen_ = ScreenType::GAME;
    else if(key == Qt::Key_Escape) next_screen_ = ScreenType::MENU;
}

ScreenType DefeatTimeScreen::GetNextScreen() const { return next_screen_; }

void PauseScreen::Draw(DrawContext& context, int width, int height) const {
    QPainter& p = context.painter.GetPainter();

    p.fillRect(0, 0, width, height, QColor(0,0,0,200));

    int ww = 380, wh = 200;
    int wx = (width - ww)/2, wy = (height - wh)/2;

    p.fillRect(wx, wy, ww, wh, QColor(30,35,55,240));
    p.setPen(QPen(QColor(255,200,80), 3));
    p.drawRect(wx, wy, ww, wh);

    p.setFont(QFont("Arial", 36, QFont::Bold));
    p.setPen(QPen(QColor(255,200,80)));
    p.drawText(wx + 120, wy + 60, "PAUSE");

    p.setFont(QFont("Arial", 20));
    if(selected_option_ == 0) {
        p.fillRect(wx + 50, wy + 90, 280, 40, QColor(255,200,80,80));
        p.setPen(QPen(QColor(255,220,120), 2));
    } else {
        p.setPen(QPen(QColor(220,220,220), 2));
    }
    p.drawText(wx + 125, wy + 118, "CONTINUE");

    if(selected_option_ == 1) {
        p.fillRect(wx + 50, wy + 140, 280, 40, QColor(255,100,80,80));
        p.setPen(QPen(QColor(255,140,120), 2));
    } else {
        p.setPen(QPen(QColor(220,220,220), 2));
    }
    p.drawText(wx + 140, wy + 168, "MENU");
}

void PauseScreen::OnKeyPress(int key) {
    if(key == Qt::Key_Up) selected_option_ = 0;
    else if(key == Qt::Key_Down) selected_option_ = 1;
    else if(key == Qt::Key_Return || key == Qt::Key_Enter) {
        if(selected_option_ == 0) next_screen_ = ScreenType::GAME;
        else next_screen_ = ScreenType::MENU;
    } else if(key == Qt::Key_Escape) next_screen_ = ScreenType::GAME;
}

ScreenType PauseScreen::GetNextScreen() const { return next_screen_; }
