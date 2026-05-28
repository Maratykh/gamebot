#pragma once

#include <memory>
#include <algorithm>

#include "utility/random.h"
#include "utility/assets.h"
#include "utility/timer.h"

#include "context.h"
#include "field.h"
#include "player.h"
#include "inventory.h"
#include "object.h"
#include "objects.h"
#include "characters.h"

class Game {
public:
    Game() {}
    Game(int w, int h) : field_(w, h) {}
    Game(AssetLoader asset_loader, int w, int h) : asset_loader_(asset_loader), field_(w, h) {}

    GameContext& GetContext() { return context_; }
    Inventory& GetInventory() { return inventory_; }

    Floor& AddFloor(int level) {
        field_.AddFloor(level);
        return field_.GetFloor(level);
    }

    void SetPlayer(std::shared_ptr<Player> player) { player_ = player; }
    Field& GetField() { return field_; }
    Player& GetPlayer() { return *player_; }

    int GetRemainingVictims() const { return CountVisibleObjectsOfType<Victim>(); }
    int GetRemainingFires() const { return CountVisibleObjectsOfType<Fire>(); }
    int GetInitialVictims() const { return initial_victims_; }
    int GetInitialFires() const { return initial_fires_; }
    int GetRescuedVictims() const { return std::max(0, initial_victims_ - GetRemainingVictims()); }
    bool IsMissionComplete() const { return GetRemainingVictims() == 0 && GetRemainingFires() == 0; }

    void CaptureMissionState() {
        initial_victims_ = GetRemainingVictims();
        initial_fires_ = GetRemainingFires();
    }

    Floor& GetCurrentFloor() {
        Coordinate current = player_->GetPosition();
        return field_.GetFloor(current.z_pos);
    }

    void DrawFrame(DrawContext& context) {
        int level = player_->GetPosition().z_pos;
        Floor& floor = field_.GetFloor(level);
        floor.DrawFloor(context);

        for (int j = 0; j <= field_.GetHeight(); ++j) {
            floor.DrawHWalls(context, j);
        }

        for (int i = 0; i <= field_.GetWidth(); ++i) {
            for (int j = 0; j <= field_.GetHeight(); ++j) {
                Coordinate current_pos{i, j, level};
                floor.DrawVWall(context, current_pos);
                const auto& objects = object_map_.Get(current_pos);

                for (const auto& obj : objects) {
                    if (!obj || !obj->IsVisible()) continue;
                    const auto pos = obj->GetPosition();
                    if (pos.x_pos < 0 || pos.y_pos < 0 || pos.z_pos < 0) continue;
                    // Объект может временно присутствовать и в target-клетке во время transition.
                    // Рисуем только в его фактической текущей позиции, чтобы не было "двоения".
                    if (!(pos == current_pos)) continue;
                    obj->Draw(context);
                }
            }
        }
    }

    void AddObject(const std::shared_ptr<Object> object) {
        if (!object) return;
        objects_.push_back(object);
    }

    void Reset(Size size) {
        // Полный сброс состояния игры перед новой загрузкой уровня.
        object_map_ = ObjectMap<Object>();   // очистить карту объектов
        objects_.clear();                    // удалить все объекты
        player_.reset();                     // забыть игрока (будет создан заново)
        inventory_ = Inventory{};            // очистить инвентарь
        field_ = Field(size.width, size.height); // новое поле нужного размера
        initial_victims_ = 0;
        initial_fires_ = 0;
    }

    void UpdateVictims() {
        for (auto& obj : objects_) {
            if (!obj || !obj->IsVisible()) continue;
            auto* victim = dynamic_cast<Victim*>(obj.get());
            if (victim) victim->UpdateFollow();
        }
    }

private:
    template<class T>
    int CountVisibleObjectsOfType() const {
        int count = 0;
        for (const auto& object : objects_) {
            if (!object || !object->IsVisible()) continue;
            if (dynamic_cast<T*>(object.get()) != nullptr) ++count;
        }
        return count;
    }

    ObjectMap<Object> object_map_;
    AssetLoader asset_loader_{};
    Field field_;
    RandomGen random_;
    Timer timer_;
    Inventory inventory_;
    GameContext context_{.object_map = object_map_, .field = field_, .random = random_, .asset_loader = asset_loader_, .timer = timer_, .inventory = inventory_};
    std::shared_ptr<Player> player_ = nullptr;
    std::vector<std::shared_ptr<Object>> objects_{};
    int initial_victims_ = 0;
    int initial_fires_ = 0;
};
