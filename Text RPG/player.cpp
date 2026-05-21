#include "Player.h"
#include <iostream>
#include <algorithm>

Player::Player(std::string name, const int stat[])
    : name(std::move(name)),
    job("Unknown"),
    level(1),
    hp(stat[0]), maxHp(stat[0]),
    mp(stat[1]), maxMp(stat[1]),
    power(stat[2]),
    defence(stat[3]),
    exp(0),
    maxExp(100)
{
}

Player::Player(std::string name, int hp, int mp, int power, int defence)
    : name(std::move(name)),
    job("Unknown"),
    level(1),
    hp(hp), maxHp(hp),
    mp(mp), maxMp(mp),
    power(power),
    defence(defence),
    exp(0),
    maxExp(100)
{
}

const std::string& Player::getName()    const { return name; }
const std::string& Player::getJob()     const { return job; }
int Player::getLevel()   const { return level; }
int Player::getHp()      const { return hp; }
int Player::getMaxHp()   const { return maxHp; }
int Player::getMp()      const { return mp; }
int Player::getMaxMp()   const { return maxMp; }
int Player::getPower()   const { return power; }
int Player::getDefence() const { return defence; }
int Player::getExp()     const { return exp; }
int Player::getMaxExp()  const { return maxExp; }

void Player::setName(const std::string& n) { name = n; }
void Player::setJob(const std::string& j) { job = j; }
void Player::setLevel(int v) { level = v; }
void Player::setHp(int v) { hp = v; }
void Player::setMaxHp(int v) { maxHp = v; }
void Player::setMp(int v) { mp = v; }
void Player::setMaxMp(int v) { maxMp = v; }
void Player::setPower(int v) { power = v; }
void Player::setDefence(int v) { defence = v; }

// 경험치 획득 & 레벨업
int Player::gainExp(int amount)
{
    exp += amount;
    int levelsGained = 0;

    while (exp >= maxExp) // 레벨업 조건
    {
        exp -= maxExp;
        level++;
        maxHp += 10;
        maxMp += 5;
        power += 5;
        

        // 레벨업 시 HP/MP 완전 회복
        hp = maxHp;
        mp = maxMp;

        levelsGained++;
    }
    return levelsGained;
}

void Player::printPlayerStatus() const
{
    std::cout << "===== Player Status =====\n";
    std::cout << "Name   : " << name << "\n";
    std::cout << "Job    : " << job << "\n";
    std::cout << "Level  : " << level << "\n";
    std::cout << "HP     : " << hp << " / " << maxHp << "\n";
    std::cout << "MP     : " << mp << " / " << maxMp << "\n";
    std::cout << "Power  : " << power << "\n";
    std::cout << "Defence: " << defence << "\n";
    std::cout << "EXP    : " << exp << " / " << maxExp << "\n";
    std::cout << "=========================\n";
} 