#pragma once

#include <QDebug>
#include <deque>

#include "character.h"
#include "objects.h"

class Player : public Character {
public:
    Player(GameContext& context, Coordinate position, Direction dir)
        : Character(context, position, dir) {
        qInfo() << QString("Player spawned on %1 dir %2").
                   arg(QString::fromStdString(ToString(position))).
                   arg(QString::fromStdString(ToString(dir)));

        SetSprites(context.asset_loader.LoadWithDirection("characters", "robot"));
        SetWalkSprites(context.asset_loader.LoadAnimatedWithDirection("characters", "robot-walk", 4));
        AppendTrail(position);
    }

public:
    bool IsActive() const override { return true; }
    bool IsPlayer() const override { return true; }

    void AppendTrail(Coordinate pos) {
        if (!trail_.empty() && trail_.back() == pos) return;
        trail_.push_back(pos);
        if (trail_.size() > 4096) trail_.pop_front();
    }

    size_t TrailSize() const { return trail_.size(); }

    Coordinate GetTrailPrev(size_t index) const {
        if (index >= trail_.size()) return trail_.back();
        return trail_[index];
    }

    void GoCommand(Direction dir, Callback post_action = {}) {
        Coordinate next_pos = GetPosition() + Coordinate::FromDirection(dir);

        if (!CanPassWall(dir)) {
            GetContext().field.GetFloor(GetPosition().z_pos).GetWall(Coordinate2D(GetPosition()), dir)->Interact(*this, dir);
            return;
        }

        auto& objects = GetContext().object_map.Get(next_pos);

        // Проверка, можно ли войти в клетку
        bool blocked = false;
        for (auto* obj : objects) {
            if (obj && obj->IsVisible() && !obj->CanCover(*this, dir)) {
                blocked = true;
                break;
            }
        }

        if (blocked) {
            // Взаимодействие с блокирующими объектами (огонь, гидрант)
            for (auto* obj : objects) {
                if (obj && obj->IsVisible() && !obj->CanCover(*this, dir)) {
                    obj->Interact(*this, dir);
                }
            }
            return;  // не двигаемся
        }

        // Взаимодействие с неблокирующими объектами (ключи, жертвы)
        for (auto* obj : objects) {
            if (obj && obj->IsVisible()) {
                obj->Interact(*this, dir);
            }
        }

        DoTransition(dir, [this, post_action]() {
            AppendTrail(GetPosition());
            if (post_action) post_action();
        });
    }

private:
    std::deque<Coordinate> trail_{};
};
