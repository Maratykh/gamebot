#pragma once

#include <QDebug>
#include <optional>

#include "context.h"
#include "inventory.h"
#include "utility/random.h"
#include "utility/darkener.h"

#include "field.h"
#include "character.h"

class FloorTile : public Tile {
public:
    using Tile::Tile;
    FloorTile(GameContext& context, const std::string& asset_name) {      
        Asset asset = context.asset_loader.LoadTile("floors", asset_name);        
        int right_angels = context.random.GetRandomElem<int>({0, 1, 2, 3});
        asset.Rotate(right_angels);		
        SetAsset(asset);
    }
};

class EmptyTile : public Tile {
public:
    using Tile::Tile;
};

class Door : public Wall {
public:
    Door(GameContext& context,
         std::optional<std::string> key,
         std::optional<QColor> color = std::nullopt)
        : key_(key), color_(color) {

        Asset asset = context.asset_loader.LoadTile("walls", "wall-white");
        if (color) {
            asset.ChangeColor(*color);
        } else {
            asset.ChangeColor(QColor(100, 100, 100));
        }
        SetAsset(asset);
    }

public:
    void Draw(DrawContext& context, Coordinate pos, Orientation dir) const override {
        if (is_opened_) return;
        
        double darkness = context.darkener.GetDarkness(CoordinateF(pos));
        double opacity = 1.0 - darkness;
        if (opacity <= 0.0) return;
        
        QColor door_color = color_ ? *color_ : QColor(100, 100, 100, 200);       
        QColor edge_color = QColor(50, 50, 100, 128);
        
        const int tile_size = 64;
        int x = pos.x_pos * tile_size;
        int y = pos.y_pos * tile_size;

        context.painter.SetOpacity(opacity);

        if (dir == Orientation::kHorizontal) {
            context.painter.DrawDoorRect(x, y - tile_size/4, tile_size, tile_size/2, 
                                        door_color, edge_color, 2);
        } else {
            context.painter.DrawDoorRect(x - tile_size/4, y, tile_size/2, tile_size, 
                                        door_color, edge_color, 2);
        }
        context.painter.SetOpacity(1.0);
    }
    
    void Interact(Character& character, Direction) override {
        if (character.IsPlayer() && character.IsActive()) {         
            auto* key_item = character.GetContext().inventory.FindItem(
                [this](const auto& item) {
                    auto as_key = item ? item->AsKey() : nullptr;
                    return as_key && as_key->GetName() == *key_;
                });

            if (key_item) {
                qDebug() << "Opening door with key:" << QString::fromStdString(*key_);
                is_opened_ = true;
            } else {
                qDebug() << "Door requires key:" << QString::fromStdString(*key_);
            }
        }
    }

    bool CanPass(const Character& character, Direction) const override {
        if (is_opened_) return true;
        // Жертвы всегда проходят через двери (игрок открыл или откроет позже)
        if (character.IsVictim()) return true;

        if (key_ && character.IsPlayer()) {
            return character.GetContext().inventory.FindItem(
                [this](const auto& item) {
                    auto as_key = item->AsKey();
                    return as_key && as_key->GetName() == *key_;
                });
        }

        return false;
    }

private:
    bool is_opened_ = false;
    std::optional<std::string> key_;
    std::optional<QColor> color_;
};

class EmptyWall : public Wall {
public:
    using Wall::Wall;

public:
    void Draw(DrawContext&, Coordinate, Orientation) const override {}
    bool CanPass(const Character&, Direction) const override {
        return true;
    }
};

class EdgeWall : public Wall {
public:
    using Wall::Wall;
    EdgeWall(GameContext& context) {
        Asset asset = context.asset_loader.LoadTile("walls", "wall-white");
        SetAsset(asset);	
    }

public:
    bool CanPass(const Character&, Direction) const override {
        return false;
    }
};