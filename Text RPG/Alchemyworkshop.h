#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>    

//  PotionRecipe  :  이름 + 재료 2개 보유

struct Ingredient {
    std::string name;
    int count;
};

struct PotionRecipe {
    std::string potionName;
    Ingredient ing[2];   // 재료개수 2개

    void Print() const {
        std::cout << "[ " << potionName << " ]\n"
            << "   - " << ing[0].name << " x" << ing[0].count << "\n"
            << "   - " << ing[1].name << " x" << ing[1].count << "\n";
    }
};


// 레시피 관리

class AlchemyWorkshop {
private:
    std::vector<PotionRecipe> recipes;


    static bool containsIgnoreCase(const std::string& haystack,
        const std::string& needle) {
        std::string h = haystack, n = needle;
        std::transform(h.begin(), h.end(), h.begin(), ::tolower);
        std::transform(n.begin(), n.end(), n.begin(), ::tolower);
        return h.find(n) != std::string::npos;
    }

public:
    AlchemyWorkshop() {
        // ── 포션 레시피 
        recipes.push_back({ "HP Potion", {Ingredient{"Herb",1},        Ingredient{"Clear Water",1}} });
        recipes.push_back({ "MP Potion", {Ingredient{"Slime Jelly",1}, Ingredient{"Clear Water",1}} });
    }

    // 1. 전체 레시피 출력
    void ShowAllRecipes() const {
        std::cout << "\n=== All Recipes ===\n";
        if (recipes.empty()) {
            std::cout << "No recipes available.\n";
            return;
        }
        for (const auto& r : recipes) r.Print();
    }

    // 2. 포션 이름으로 검색
    void SearchByName(const std::string& name) const {
        std::cout << "\n=== Search by Name: \"" << name << "\" ===\n";
        bool found = false;
        for (const auto& r : recipes) {
            if (containsIgnoreCase(r.potionName, name)) {
                r.Print();
                found = true;
            }
        }
        if (!found)
            std::cout << "No recipes found.\n";
    }

    // 3. 재료로 검색
    void SearchByIngredient(const std::string& ingredient) const {
        std::cout << "\n=== Search by Ingredient: \"" << ingredient << "\" ===\n";
        int count = 0;
        for (const auto& r : recipes) {
            bool hasIng = containsIgnoreCase(r.ing[0].name, ingredient)
                || containsIgnoreCase(r.ing[1].name, ingredient);
            if (hasIng) {
                r.Print();
                ++count;
            }
        }
        if (count == 0)
            std::cout << "No recipes found.\n";
        else
            std::cout << "Total " << count << " recipe(s) found.\n";
    }

    // 메뉴 루프
    void RunMenu() {
        while (true) {
            std::cout << "\n=== Alchemy Workshop ===\n";
            std::cout << "1. Show All Recipes\n";
            std::cout << "2. Search by Potion Name\n";
            std::cout << "3. Search by Ingredient\n";
            std::cout << "0. Back\n";
            std::cout << "Choose: ";

            int choice;
            std::cin >> choice;

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input.\n";
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            switch (choice) {
            case 1:
                ShowAllRecipes();
                break;

            case 2: {
                std::cout << "Enter potion name to search: ";
                std::string name;
                std::getline(std::cin, name);
                SearchByName(name);
                break;
            }

            case 3: {
                std::cout << "Enter ingredient to search: ";
                std::string ing;
                std::getline(std::cin, ing);
                SearchByIngredient(ing);
                break;
            }

            case 0:
                return;

            default:
                std::cout << "Invalid choice.\n";
                break;
            }
        }
    }
};