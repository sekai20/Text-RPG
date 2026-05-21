#pragma once
#include "Player.h"

class Warrior : public Player
{
public:
    Warrior(std::string name, int hp, int mp, int power, int defence);
    void attack(Monster* monster) override;
    void choice() override;
};