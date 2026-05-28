#pragma once

#include "character.h"

class Player;

enum Phase {
    BROWNIAN,
    FOLLOW,
};

class Victim : public Character {
public:
    Victim(GameContext& context, Coordinate position, Direction dir);
    void Interact(Character& character, Direction) override;

    bool IsVictim() const override { return true; }
    bool CanCover(const Character&, Direction) const override { return true; }

    int GetStepDuration() const override { return 110; }

    void UpdateFollow();
    bool TryEvacuateOnExitZone();

private:
    Phase phase_ = Phase::BROWNIAN;
    Player* leader_player_ = nullptr;
};
