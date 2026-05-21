#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <vector>
#include <ctime>
#include "Player.h"
#include "Warrior.h"
#include "Mage.h"
#include "Rogue.h"
#include "Archer.h"
#include "Monster.h"
#include "AlchemyWorkshop.h"

using namespace std;

static const int INVENTORY_MAX = 10;

// ── 포인터 심화 ───────────────────────────────────────────
void setPotion(int count, int* p_HPPotion, int* p_MPPotion)
{
    *p_HPPotion = count;
    *p_MPPotion = count;
}

// ── 인벤토리 ─────────────────────────────────────────────
struct Item {
    std::string name;
    int price;
    int count;
    void PrintInfo() const {
        std::cout << name << " x" << count << " (" << price << "G)";
    }
};
vector<Item> inventory;

bool addToInventory(std::vector<Item>& inv, const Item& item) {
    int totalCount = 0;
    for (const auto& s : inv) totalCount += s.count;
    if (totalCount >= INVENTORY_MAX) return false;
    for (auto& s : inv) {
        if (s.name == item.name) { s.count++; return true; }
    }
    inv.push_back({ item.name, item.price, 1 });
    return true;
}

void printInventory(const std::vector<Item>& inv) {
    int totalCount = 0;
    for (const auto& s : inv) totalCount += s.count;
    std::cout << "[ Inventory (" << totalCount << "/10) ]\n";
    if (inv.empty()) { std::cout << "  (empty)\n"; return; }
    int idx = 1;
    for (const auto& s : inv) { std::cout << idx++ << ". "; s.PrintInfo(); std::cout << "\n"; }
}

// ── 전투 시스템 ───────────────────────────────────────────
void battle(Player* player, Monster& monster, std::vector<Item>& inventory)
{
    if (!player) return;

    cout << "\n===== Battle Start =====\n";
    cout << player->getName() << " (" << player->getJob() << ") vs " << monster.getName() << "\n\n";

    while (player->getHp() > 0 && monster.getHp() > 0)
    {
        // ── 플레이어 턴 ──────────────────────────
        cout << "--- Player Turn ---\n";
        int monsterHpBefore = monster.getHp();
        player->attack(&monster); // 공격 문구 + 데미지 적용은 각 직업 attack() 안에서

        if (monster.getHp() <= 0) {
            cout << monster.getName() << " HP: " << monsterHpBefore
                << " -> " << monster.getHp() << " (Dead)\n";
            break;
        }
        else {
            cout << monster.getName() << " HP: " << monsterHpBefore
                << " -> " << monster.getHp() << "\n";
        }

        cout << "\n";

        // ── 몬스터 턴 ────────────────────────────
        cout << "--- Monster Turn ---\n";
        int playerHpBefore = player->getHp();
        monster.attack(player);
        // dmgToPlayer: Monster::attack() 내부에서 이미 출력

        if (player->getHp() <= 0) {
            cout << player->getName() << " HP: " << playerHpBefore
                << " -> " << player->getHp() << " (Dead)\n";
            break;
        }
        else {
            cout << player->getName() << " HP: " << playerHpBefore
                << " -> " << player->getHp() << "\n";
        }

        cout << "------------------------\n";
    }

    // ── 전투 결과 ─────────────────────────────
    if (player->getHp() > 0 && monster.getHp() <= 0)
    {
        cout << "------------------------\n";
        cout << "    Victory! You win!\n";
        cout << "------------------------\n";

        // ── 아이템 드롭 ──────────────────────────
        Item drop;
        drop.name = monster.getDropItemName();
        drop.price = monster.getDropItemPrice();
        drop.count = 1;

        if (addToInventory(inventory, drop)) {
            cout << " Got: " << drop.name << "\n";
        }
        else {
            cout << " Drop: " << drop.name << "\n";
            cout << " Inventory full! Could not add item.\n";
        }

        // ── 경험치 획득 & 레벨업 처리 ────────────
        int reward = monster.getExpReward();
        int prevLevel = player->getLevel();
        int levelUps = player->gainExp(reward); // 레벨업 횟수 반환

        cout << "\n -> +" << reward << " EXP!"
            << " (EXP: " << player->getExp() << " / " << player->getMaxExp() << ")\n";

        if (levelUps > 0)
        {
            cout << "... Level up condition met\n";
            cout << " -> Level Up! Lv." << prevLevel
                << " -> Lv." << player->getLevel() << "\n";
            cout << " -> HP +" << (10 * levelUps)
                << ", MP +" << (5 * levelUps)
                << ", Attack +" << (5 * levelUps) << "\n";
            cout << " -> HP fully restored! ("
                << player->getHp() << " / " << player->getMaxHp() << ")\n";
            cout << " -> MP fully restored! ("
                << player->getMp() << " / " << player->getMaxMp() << ")\n";
        }
    }
    else if (player->getHp() <= 0)
    {
        cout << "\nDefeat... You have been slain by " << monster.getName() << "...\n";
    }

    cout << "===== Battle End =====\n\n";
}

// ── 던전 입장 ─────────────────────────────────────────────
void enterDungeon(Player* player, std::vector<Item>& inventory)
{
    int roll = rand() % 2;

    if (roll == 0) {
        cout << "\n[Dungeon] A Slime appears!\n";
        Monster slime;                                              // 슬라임: expReward=30
        battle(player, slime, inventory);
    }
    else {
        cout << "\n[Dungeon] A Goblin appears!\n";
        Monster goblin("Goblin", 30, 30, 15, "Herb", 40, 55);      // 고블린: expReward=55
        battle(player, goblin, inventory);
    }
}

// ── main ──────────────────────────────────────────────────
int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    

    Player* player = nullptr;

    std::cout << "==========================================\n";
    std::cout << "       [Dungeon Escape Text RPG]          \n";
    std::cout << "==========================================\n";

    const int SIZE = 4;
    int stat[SIZE] = { 0 };
    string Name;

    // 이름 입력
    cout << "Enter your hero's name: ";
    cin >> Name;

    // HP / MP
    while (true) {
        cout << "Enter HP and MP: ";
        cin >> stat[0] >> stat[1];
        if (cin.fail()) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter numbers.\n"; continue;
        }
        if (stat[0] > 50 && stat[1] > 50) break;
        if (stat[0] <= 50) cout << "HP is too low (HP: " << stat[0] << ")\n";
        if (stat[1] <= 50) cout << "MP is too low (MP: " << stat[1] << ")\n";
        cout << "try again.\n";
    }

    // Power / Defence
    while (true) {
        cout << "Enter Power and Defence: ";
        cin >> stat[2] >> stat[3];
        if (cin.fail()) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter numbers.\n"; continue;
        }
        if (stat[2] > 50 && stat[3] > 50) break;
        if (stat[2] <= 50) cout << "Power is too low (Power: " << stat[2] << ")\n";
        if (stat[3] <= 50) cout << "Defence is too low (Defence: " << stat[3] << ")\n";
        cout << "try again.\n";
    }

    // 직업 선택
    while (player == nullptr) {
        std::cout << "\nChoose job:\n";
        std::cout << "1) Warrior\n2) Mage\n3) Rogue\n4) Archer\n> ";
        int choice = 0;
        std::cin >> choice;
        if (cin.fail()) {
            cin.clear(); cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n"; continue;
        }
        switch (choice) {
        case 1: player = new Warrior(Name, stat[0], stat[1], stat[2], stat[3]); break;
        case 2: player = new Mage(Name, stat[0], stat[1], stat[2], stat[3]); break;
        case 3: player = new Rogue(Name, stat[0], stat[1], stat[2], stat[3]); break;
        case 4: player = new Archer(Name, stat[0], stat[1], stat[2], stat[3]); break;
        default: std::cout << "Invalid choice.\n"; break;
        }
    }

    player->choice();
    player->printPlayerStatus();

    // 초기 포션
    cout << "* You received 5 HP UP Potions and 5 MP UP Potions.\n";
    int HPPotion = 0;
    int MPPotion = 0;
    setPotion(5, &HPPotion, &MPPotion);

    // 캐릭터 업그레이드
    bool isGameStart = true;
    while (isGameStart) {
        cout << "============================================\n";
        cout << "< Character Upgrade >\n";
        cout << "1. HP UP    2. MP UP    3. Power x2\n";
        cout << "4. Defence x2  5. Show Stats  0. Start Game\n";
        cout << "============================================\n";
        cout << "Choose: ";

        int choice; cin >> choice;

        switch (choice) {
        case 1:
            if (HPPotion > 0) {
                player->setHp(player->getHp() + 20);
                player->setMaxHp(player->getMaxHp() + 20);
                HPPotion--;
                cout << "* HP increased by 20. (HP Potion: " << HPPotion << " left)\n";
            }
            else cout << "* Not enough HP Potions.\n";
            break;
        case 2:
            if (MPPotion > 0) {
                player->setMp(player->getMp() + 20);
                player->setMaxMp(player->getMaxMp() + 20);
                MPPotion--;
                cout << "* MP increased by 20. (MP Potion: " << MPPotion    << " left)\n";
            }
            else cout << "* Not enough MP Potions.\n";
            break;
        case 3: player->setPower(player->getPower() * 2);       cout << "* Power x2\n";   break;
        case 4: player->setDefence(player->getDefence() * 2);   cout << "* Defence x2\n"; break;
        case 5: player->printPlayerStatus(); break;
        case 0: cout << "Starting the game!\n"; isGameStart = false; break;
        default: cout << "* Invalid choice.\n"; break;
        }
    }

    AlchemyWorkshop workshop;
    
   
    // 메인 메뉴
    bool running = true;
    while (running) {
        std::cout << "\n=== Main Menu ===\n";
        std::cout << "1. Enter Dungeon\n";
        std::cout << "2. Check Inventory\n";
        std::cout << "3. Alchemy Workshop\n";
        std::cout << "0. Quit\n\n";
        std::cout << "Choose: ";

        int menu; std::cin >> menu;
        if (std::cin.fail()) {
            std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter numbers.\n"; continue;
        }

        switch (menu) {
        case 1:
            enterDungeon(player, inventory);
            if (player->getHp() <= 0) { cout << "Game Over.\n"; running = false; }
            break;
        case 2: printInventory(inventory); break;
        case 3: workshop.RunMenu(); break;
        case 0: cout << "Goodbye!\n"; running = false; break;
        default: std::cout << "Invalid choice.\n"; break;
        }
    }

    delete player;
    player = nullptr;
    return 0;
}