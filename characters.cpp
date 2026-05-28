#include "characters.h"

#include "player.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace {

int ManhattanDistance(const Coordinate& a, const Coordinate& b) {
    return std::abs(a.x_pos - b.x_pos) + std::abs(a.y_pos - b.y_pos);
}

}  // namespace

Victim::Victim(GameContext& context, Coordinate position, Direction dir)
    : Character(context, position, dir) {
    SetSprites(context.asset_loader.LoadWithDirection("characters", "victim"));
}

void Victim::Interact(Character& character, Direction) {
    if (!character.IsPlayer()) {
        return;
    }

    auto* leader = dynamic_cast<Player*>(&character);
    if (!leader) {
        return;
    }

    CancelMovement();
    phase_ = Phase::FOLLOW;
    leader_player_ = leader;
}

void Victim::UpdateFollow() {
    if (NowComing()) {
        return;
    }
    if (phase_ != Phase::FOLLOW || !leader_player_) {
        return;
    }
    if (TryEvacuateOnExitZone()) {
        return;
    }

    const Coordinate my_pos = GetPosition();
    const Coordinate leader_pos = leader_player_->GetPosition();

    if (my_pos.z_pos != leader_pos.z_pos) {
        return;
    }

    // Уже рядом с игроком — не наезжаем на него.
    if (ManhattanDistance(my_pos, leader_pos) <= 1) {
        return;
    }

    std::array<Direction, 4> dirs{
        Direction::kUp,
        Direction::kDown,
        Direction::kLeft,
        Direction::kRight,
    };

    std::sort(dirs.begin(), dirs.end(), [&](Direction a, Direction b) {
        const Coordinate next_a = my_pos + Coordinate::FromDirection(a);
        const Coordinate next_b = my_pos + Coordinate::FromDirection(b);
        return ManhattanDistance(next_a, leader_pos) < ManhattanDistance(next_b, leader_pos);
    });

    for (Direction dir : dirs) {
        if (!CanPassWall(dir) || !CanGo(dir)) {
            continue;
        }
        SetDirection(dir);
        DoTransition(dir);
        return;
    }
}

bool Victim::TryEvacuateOnExitZone() {
    for (auto* object : GetContext().object_map.Get(GetPosition())) {
        if (object && object != this && object->IsExitZone()) {
            Disappear();
            return true;
        }
    }
    return false;
}
