#pragma once
#include <string>
#include <vector>
#include "Entity.h"

class Game {
public:
    Game();
    void run();

private:
    std::vector<std::string> map;
    Entity player{"Hero", '@', 2,2, 20};
    std::vector<Entity> enemies;
    int level=0;

    void loadLevel(int n);

    bool running = true;

    void draw();
    bool isOver();
    void playerTurn();
    void enemiesTurn();
    Entity* enemyAt(int x, int y);
    void enemyTurn(Entity& e);
    bool anyAlive() const;
};