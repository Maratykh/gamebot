#pragma once

#include <optional>

#include "context.h"
#include <QDebug>

class Character;

class Object {
public:
    Object(GameContext& context, Coordinate position)
        : context_{context}
        , position_{position}
        , prev_position_{position}   {
        PlaceToMap(position_);
    }

    ~Object() {
        if (position_.x_pos >= 0) {
            RemoveFromMap(position_);
        }
    }

public:
    virtual void Interact(Character&, Direction) {}
    virtual bool IsVictim() const {
        return false;
    }
    virtual bool IsExitZone() const {
        return false;
    }

    virtual bool CanCover(const Character&, Direction) const {
        return !IsVisible();
    }

    virtual void Draw(DrawContext&) const {
        if (!IsVisible()) return;

        if (position_.x_pos < 0 || position_.y_pos < 0 || position_.z_pos < 0) {
            qWarning() << "Attempted to draw object with invalid position";
            return;
        }

        qWarning() << "Draw() not implemented for object";
    }


    Coordinate GetPosition() const {
        return position_;
    }

    virtual void SetPosition(Coordinate position) {
        if (target_position_.has_value()) {
            RemoveFromMap(target_position_.value());
            target_position_.reset();
        }
        // Удаляем объект из СТАРОЙ клетки, а не из новой.
        RemoveFromMap(position_);
        prev_position_ = position_;
        position_ = position;
        PlaceToMap(position_);
    }

    virtual CoordinateF GetExactPos() const {
        return CoordinateF(position_);
    }

    Coordinate GetPrevPosition() const {
        return prev_position_;
    }

    void SetTargetPosition(Coordinate position) {
        if (target_position_.has_value()) {
            RemoveFromMap(target_position_.value());
        }

        target_position_ = position;
        PlaceToMap(target_position_.value());
    }

    void Disappear() {
        if (!visibility_) return;

        qDebug() << "[Disappear] Object at" << position_.x_pos << position_.y_pos << position_.z_pos << "is disappearing";

        if (position_.x_pos >= 0 && position_.y_pos >= 0 && position_.z_pos >= 0) {
            RemoveFromMap(position_);
        }

        if (target_position_) {
            RemoveFromMap(*target_position_);
            target_position_.reset();
        }

        visibility_ = false;
    }

    bool IsVisible() const {
        return visibility_;
    }

    GameContext& GetContext() const {
        return context_;
    }

private:
    void RemoveFromMap(Coordinate position) {
        context_.object_map.Remove(position, this);
    }

    void PlaceToMap(Coordinate position) {
        context_.object_map.Place(position, this);
    }

private:
    GameContext& context_;
    Coordinate position_;
    Coordinate prev_position_{};
    std::optional<Coordinate> target_position_;
    bool visibility_ = true;
};
