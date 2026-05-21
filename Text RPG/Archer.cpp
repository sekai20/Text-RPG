#include "Archer.h"
#include "Monster.h"
#include <iostream>
#include <algorithm>

Archer::Archer(std::string name, int hp, int mp, int power, int defence)
    : Player(std::move(name), hp + 30, mp, power, defence) // HP +30
{
    job = "Archer";
}

void Archer::choice()
{
    std::cout << "*You became an Archer! (HP +30)\n";
    std::cout << "*Shoots an arrow!\n";
}

// 궁수: (공격력 - 방어력) / 3  을  3회
void Archer::attack(Monster* monster)
{
    if (!monster) return;
    int dmg = std::max(1, (power - monster->getDefence()) / 3); //최소 대미지 1
    for (int i = 0; i < 3; i++)
        monster->setHp(monster->getHp() - dmg);
    std::cout << "[Archer] Shoots arrow! -> " << dmg << " damage to "
        << monster->getName() << "! (x3)\n";
}