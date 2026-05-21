#include "Mage.h"
#include "Monster.h"
#include <iostream>
#include <algorithm>

Mage::Mage(std::string name, int hp, int mp, int power, int defence)
    : Player(std::move(name), hp, mp + 30, power, defence) // MP +30
{
    job = "Mage";
}

void Mage::choice()
{
    std::cout << "*You became a Mage! (MP +30)\n";
    std::cout << "*Casts a fireball!\n";
}

// 마법사: (공격력 - 방어력) 1회
void Mage::attack(Monster* monster)
{
    if (!monster) return;
    int dmg = std::max(1, power - monster->getDefence());
    monster->setHp(monster->getHp() - dmg);
    std::cout << "[Mage] Fires fireball! -> " << dmg << " damage to " << monster->getName() << "!\n";
}