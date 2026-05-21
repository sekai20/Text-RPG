#include <iostream>
#include <string>

#include "Warrior.h"
#include "Mage.h"
#include "Rogue.h"
#include "Archer.h"

int main()
{
    std::string name;
    int stat[4]; // hp, mp, power, defence

    std::cout << "Enter name: ";
    std::getline(std::cin, name);

    std::cout << "Enter stats (hp mp power defence): ";
    std::cin >> stat[0] >> stat[1] >> stat[2] >> stat[3];

    std::cout << "\nChoose job:\n";
    std::cout << "1) Warrior\n2) Mage\n3) Rogue\n4) Archer\n> ";

    int choice = 0;
    std::cin >> choice;

    Player* player = nullptr; // 요구사항

    switch (choice)
    {
    case 1:
        player = new Warrior(name, stat[0], stat[1], stat[2], stat[3]);
        break;
    case 2:
        player = new Mage(name, stat[0], stat[1], stat[2], stat[3]);
        break;
    case 3:
        player = new Rogue(name, stat[0], stat[1], stat[2], stat[3]);
        break;
    case 4:
        player = new Archer(name, stat[0], stat[1], stat[2], stat[3]);
        break;
    default:
        std::cout << "Invalid choice.\n";
        break;
    }

    if (player)
    {
        std::cout << "\n";
        player->printPlayerStatus();
        player->attack();
    }

    delete player;  // 요구사항: 프로그램 종료 전 delete
    player = nullptr;

    return 0;
}