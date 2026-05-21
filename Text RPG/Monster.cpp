#include "Monster.h"
#include "Player.h"
#include <iostream>
#include <algorithm> 

Monster::Monster()
    : name("Slime"), hp(30), power(20), defence(10),
    dropItemName("Slime Jelly"), dropItemPrice(30), expReward(30)
{
}
Monster::Monster(std::string name, int hp, int power, int defence,
    std::string dropItemName, int dropItemPrice, int expReward)
    : name(std::move(name)), hp(hp), power(power), defence(defence),
    dropItemName(std::move(dropItemName)), dropItemPrice(dropItemPrice),
    expReward(expReward)
{
}

const std::string& Monster::getName()         const { return name; }
int Monster::getHp()                          const { return hp; }
int Monster::getPower()                       const { return power; }
int Monster::getDefence()                     const { return defence; }
const std::string& Monster::getDropItemName() const { return dropItemName; }
int Monster::getDropItemPrice()               const { return dropItemPrice; }
int Monster::getExpReward()                   const { return expReward; }

void Monster::setHp(int hp) { this->hp = hp; }

void Monster::attack(Player* player)
{
    if (!player) return;
    int damage = std::max(1, power - player->getDefence());
    player->setHp(player->getHp() - damage);
    std::cout << name << " attacks! -> " << damage << " damage to " << player->getName() << "!\n";
}
