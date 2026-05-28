#pragma once

#include "context.h"
#include <QPainter>
#include <QFont>
#include <QPixmap>

enum class ScreenType { MENU, GAME, VICTORY, DEFEAT_TIME, PAUSE };

class BaseScreen {
public:
    virtual ~BaseScreen() = default;
    virtual void Draw(DrawContext& context, int width, int height) const = 0;
    virtual void OnKeyPress(int key) = 0;
    virtual ScreenType GetNextScreen() const = 0;
    virtual void Update(int) {}
};

class MenuScreen : public BaseScreen {
public:
    MenuScreen();
    void Draw(DrawContext& context, int width, int height) const override;
    void OnKeyPress(int key) override;
    ScreenType GetNextScreen() const override;
private:
    int selected_option_ = 0;
    mutable ScreenType next_screen_ = ScreenType::MENU;
    QPixmap bg_;
};

class VictoryScreen : public BaseScreen {
public:
    VictoryScreen(int time, int score);
    void Draw(DrawContext& context, int width, int height) const override;
    void OnKeyPress(int key) override;
    ScreenType GetNextScreen() const override;
private:
    int time_taken_, score_;
    mutable ScreenType next_screen_ = ScreenType::VICTORY;
    QPixmap bg_;
};

class DefeatTimeScreen : public BaseScreen {
public:
    DefeatTimeScreen();
    void Draw(DrawContext& context, int width, int height) const override;
    void OnKeyPress(int key) override;
    ScreenType GetNextScreen() const override;
private:
    mutable ScreenType next_screen_ = ScreenType::DEFEAT_TIME;
    QPixmap bg_;
};

class PauseScreen : public BaseScreen {
public:
    void Draw(DrawContext& context, int width, int height) const override;
    void OnKeyPress(int key) override;
    ScreenType GetNextScreen() const override;
private:
    int selected_option_ = 0;
    mutable ScreenType next_screen_ = ScreenType::PAUSE;
};
