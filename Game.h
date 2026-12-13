#pragma once
#include <string>
#include <vector>
#include "Entity.h"

class Game {
public:
    void run();

private:
    std::vector<std::string> map = {
        "##########",
        "#+..#....#",
        "#...#....#",
        "#........#",
        "##########"
    };
    Entity player{"Hero", '@', 2,2, 20};
    std::vector<Entity> enemies = {
        {"Goblin", 'g', 7, 1, 5},
        {"Rat", 'r', 5, 3, 2},
        {"Orc", 'O', 8, 3, 8}
    };
    bool running = true;

    void draw();
    bool isOver();
    void playerTurn();
    void enemiesTurn();
    Entity* enemyAt(int x, int y);
    void enemyTurn(Entity& e);
    bool anyAlive() const;
};