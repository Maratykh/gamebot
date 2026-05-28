#pragma once

#include <QDebug>

#include "utility/geometry.h"
#include "game.h"

class Controller {
public:
    Controller(Game& game) : game_{game} {}

    void OnMoveKey(Direction dir) {
        Player& player = game_.GetPlayer();
        if (player.NowComing()) return;

        Direction current_dir = player.GetDirection();
        if (current_dir == dir) {
            MovePlayer(dir);
        } else {
            player.SetDirection(dir);
        }
    }

    void OnReleaseMoveKey(Direction) {}

    void SetRedrawCallback(const std::function<void()>& callback) { callback_ = callback; }

    void Tick() {
        game_.GetContext().timer.UpdateTime(clock_.GetElapsedTime());
        game_.UpdateVictims();
        callback_();
    }

private:
    void MovePlayer(Direction dir) {
        Player& player = game_.GetPlayer();
        player.GoCommand(dir);   // без колбэка – после шага не продолжает автоматически
    }

    Game& game_;
    Clock clock_;
    std::function<void()> callback_;
};