#pragma once
#include <string>

class Monster; // 전방 선언

class Player
{
protected:
    std::string name;
    std::string job;
    int level;
    int hp;
    int maxHp;
    int mp;
    int maxMp;
    int power;
    int defence;
    int exp;
    int maxExp;

public:
    Player(std::string name, const int stat[]);
    Player(std::string name, int hp, int mp, int power, int defence);

    // getter
    const std::string& getName()    const;
    const std::string& getJob()     const;
    int getLevel()   const;
    int getHp()      const;
    int getMaxHp()   const;
    int getMp()      const;
    int getMaxMp()   const;
    int getPower()   const;
    int getDefence() const;
    int getExp()     const;
    int getMaxExp()  const;

    // setter
    void setName(const std::string& name);
    void setJob(const std::string& job);
    void setLevel(int level);
    void setHp(int hp);
    void setMaxHp(int maxHp);
    void setMp(int mp);
    void setMaxMp(int maxMp);
    void setPower(int power);
    void setDefence(int defence);

    // 경험치 획득 + 레벨업 처리 (반환값: 레벨업 횟수)
    int gainExp(int amount);

    // 상태 출력
    void printPlayerStatus() const;

    // 순수 가상함수: Monster* 받는 형태로 변경
    virtual void attack(Monster* monster) = 0;
    virtual void choice() = 0;

    virtual ~Player() {}
};