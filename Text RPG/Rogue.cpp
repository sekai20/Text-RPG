#include "Rogue.h"
#include "Monster.h"
#include <iostream>
#include <algorithm>

Rogue::Rogue(std::string name, int hp, int mp, int power, int defence)
    : Player(std::move(name), hp, mp, power + 30, defence) // Power +30
{
    job = "Rogue";
}

void Rogue::choice()
{
    std::cout << "*You became a Rogue! (Power +30)\n";
    std::cout << "*Throws a dagger!\n";
}

// 도적: (공격력 - 방어력) / 5  를  5회
void Rogue::attack(Monster* monster)
{
    if (!monster) return;
    int dmg = std::max(1, (power - monster->getDefence()) / 5); //최소 대미지 1
    for (int i = 0; i < 5; i++)
        monster->setHp(monster->getHp() - dmg);
    std::cout << "[Rogue] Stabs dagger! -> " << dmg << " damage to "
        << monster->getName() << "! (x5)\n";
}