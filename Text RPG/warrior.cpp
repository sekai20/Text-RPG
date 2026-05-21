#include "Warrior.h"
#include "Monster.h"
#include <iostream>
#include <algorithm>

Warrior::Warrior(std::string name, int hp, int mp, int power, int defence)
    : Player(std::move(name), hp, mp, power, defence + 30) // Defence +30
{
    job = "Warrior";
}

void Warrior::choice()
{
    std::cout << "*You became a Warrior! (Defence +30)\n";
    std::cout << "*Swings a sword!\n";
}

// 전사: (공격력 - 방어력) 1회
void Warrior::attack(Monster* monster)
{
    if (!monster) return;
    int dmg = std::max(1, power - monster->getDefence());
    monster->setHp(monster->getHp() - dmg);
    std::cout << "[Warrior] Swings sword! -> " << dmg << " damage to " << monster->getName() << "!\n";
}