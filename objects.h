#pragma once

#include <QDebug>

#include "context.h"
#include "inventory.h"
#include "object.h"
#include "character.h"

class Stairs : public Object {
public:
    Stairs(GameContext& context, Coordinate position, Direction dir, bool down)
        : Object(context, position), dir_{dir}, down_{down} {
        SetSprites(context.asset_loader.LoadWithDirection("objects", down ? "dstair" : "stair"));
    }

    bool CanCover(const Character&, Direction) const override { return true; }
    bool IsExitZone() const override { return true; }

    void Interact(Character& character, Direction /*dir*/) override {
        const int target_level = character.GetPosition().z_pos + (down_ ? -1 : 1);
        if (!character.GetContext().field.HasFloor(target_level)) {
            if (character.IsPlayer()) qInfo() << "Mission complete! Stairs are the exit.";
            return;
        }
        Coordinate current = character.GetPosition();
        character.SetPosition({current.x_pos, current.y_pos, target_level});
    }

    void Draw(DrawContext& context) const override {
        if (!sprites_.has_value()) return;
        Asset asset = sprites_.value().Get(dir_);
        double darkness = context.darkener.GetDarkness(CoordinateF(GetPosition()));
        context.painter.DrawObject(asset, CoordinateF(GetPosition()), darkness);
    }

protected:
    void SetSprites(const AssetInDirections& sprites) { sprites_ = sprites; }

private:
    Direction dir_;
    bool down_ = false;
    std::optional<AssetInDirections> sprites_;
};

class Key : public Object {
public:
    Key(GameContext& context, Coordinate position, const std::string& name, QColor color)
        : Object(context, position), name_{name}, color_(color) {
        sprite_ = context.asset_loader.LoadSprite("objects", "key");
        sprite_.ChangeColor(color);
    }

    bool CanCover(const Character&, Direction) const override {
        return true;  // можно проходить сквозь ключ
    }

    void Interact(Character& character, Direction) override {
        if (!character.IsPlayer()) return;
        if (!IsVisible()) return;

        auto inv_key = std::make_shared<InventoryKey>(GetContext(), name_, color_);
        GetContext().inventory.Store(inv_key);
        Disappear();
    }

    void Draw(DrawContext& context) const override {
        if (!IsVisible()) return;
        double darkness = context.darkener.GetDarkness(CoordinateF(GetPosition()));
        context.painter.DrawObject(sprite_, CoordinateF(GetPosition()), darkness);
    }

private:
    std::string name_;
    QColor color_;
    Asset sprite_;
};

class Fire : public Object {
public:
    Fire(GameContext& context, Coordinate position) : Object(context, position), frame_(0), last_update_(0) {
        sprites_ = context.asset_loader.LoadAnimatedObject("objects", "fire/", 4);
    }

    bool CanCover(const Character&, Direction) const override {
        return false;  // через огонь НЕЛЬЗЯ проходить
    }

    void Interact(Character& character, Direction) override {
        if (!character.IsPlayer()) return;
        if (!IsVisible()) return;

        auto water = GetContext().inventory.FindItem([](auto item) { return item->IsWater(); });
        if (water) {
            GetContext().inventory.Remove(water);
            Disappear();
        }
    }

    void Draw(DrawContext& context) const override {
        if (!IsVisible()) return;

        int now = GetContext().timer.Now();
        if (now - last_update_ > 150) {
            const_cast<Fire*>(this)->frame_ = (frame_ + 1) % 4;
            const_cast<Fire*>(this)->last_update_ = now;
        }

        const Asset& sprite = sprites_.GetFrame(frame_);
        double darkness = context.darkener.GetDarkness(CoordinateF(GetPosition()));
        context.painter.DrawObject(sprite, CoordinateF(GetPosition()), darkness);
    }

private:
    AnimatedAsset sprites_;
    int frame_ = 0;
    mutable int last_update_ = 0;
};

class Hydrant : public Object {
public:
    Hydrant(GameContext& context, Coordinate position) : Object(context, position) {
        sprite_ = context.asset_loader.LoadSprite("objects", "hydrant");
    }

    bool CanCover(const Character&, Direction) const override {
        return false;  // через гидрант НЕЛЬЗЯ проходить
    }

    void Interact(Character& character, Direction) override {
        if (!character.IsPlayer()) return;
        if (!IsVisible()) return;

        bool has = GetContext().inventory.FindItem([](auto item) { return item->IsWater(); });
        if (!has) {
            auto water = std::make_shared<InventoryWater>(GetContext());
            GetContext().inventory.Store(water);
        }
    }

    void Draw(DrawContext& context) const override {
        if (!IsVisible()) return;
        double darkness = context.darkener.GetDarkness(CoordinateF(GetPosition()));
        context.painter.DrawObject(sprite_, CoordinateF(GetPosition()), darkness);
    }

private:
    Asset sprite_;
};
