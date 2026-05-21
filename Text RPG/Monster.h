#pragma once
#include <string>

class Player;

class Monster
{
private:
    std::string name;
    int hp;
    int power;
    int defence;
    std::string dropItemName;
    int dropItemPrice;
    int expReward; // 처치 시 지급 경험치

public:
    Monster();
    Monster(std::string name, int hp, int power, int defence,
        std::string dropItemName, int dropItemPrice, int expReward = 30);

    const std::string& getName()         const;
    int getHp()                          const;
    int getPower()                       const;
    int getDefence()                     const;
    const std::string& getDropItemName() const;
    int getDropItemPrice()               const;
    int getExpReward()                   const;

    void setHp(int hp);
    void attack(Player* player);
};