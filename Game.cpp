#include "Game.h"
#include <iostream>
#include <cmath>
using namespace std;

void Game::run() {
    while (running) {
        draw();
        if (isOver()) break;
        playerTurn();
        if (running) enemiesTurn();
    }
}

void Game::draw() {
    Entity *target;
    const int height = map.size();
    const int width = map[0].size();
    for (int y=0;y<height;y++) {
        for (int x=0;x<width;x++) {
            target = enemyAt(x,y);
            if (player.isAt(x,y))
                cout<<player.symbol;
            else if (target!=nullptr)
                cout<<target->symbol;
            else cout<<map[y][x];
        }
        cout<<endl;
    }
    cout<<player.name<<"'s health is: "<<player.hp<<endl;
    for (const Entity& e : enemies) {
        if (e.isAlive()) {
            cout<<e.name<<"'s health is: "<<e.hp<<endl;
        }
    }
}

bool Game::isOver() {
    if (!player.isAlive()) {
        cout<<"YOU DIED!"<<endl;
        return true;
    }
    if (!anyAlive()) {
        cout<<"YOU WON!"<<endl;
        return true;
    }
    return false;
}

void Game::playerTurn() {
    Entity* target;
    char cmd;
    int newX=player.x,newY=player.y;
    if (!(cin>>cmd)) {
        running = false;
        return;
    };
    switch (cmd) {
        case 'w': newY--; break;
        case 's': newY++; break;
        case 'd': newX++; break;
        case 'a': newX--; break;
        case 'q': running=false; return ;
    }
    target = enemyAt(newX,newY);
    if (target!=nullptr) {
        target->takeDamage(2);
    }
    else if (map[newY][newX]!='#') {
        player.x=newX;
        player.y=newY;
        if (map[newY][newX]=='+') {
            player.heal(5);
            map[newY][newX]='.';
        }
    }
}

void Game::enemiesTurn() {
    for (Entity& e : enemies) {
        if (e.isAlive()) {
            enemyTurn(e);
        }
    }
}

Entity* Game::enemyAt(int x, int y) {
    for (Entity& e : enemies) {
        if (e.isAt(x,y) && e.isAlive()) {
            return &e;
        }
    }
    return nullptr;
}

void Game::enemyTurn(Entity& e) {
    int dx = 0, dy = 0;
    int distX = player.x-e.x, distY = player.y-e.y;
    if (abs(distX)>abs(distY)) {
        if (distX<0)dx=-1;
        else dx=1;
    }
    else {
        if (distY<0)dy=-1;
        else dy=1;
    }

    int newX = e.x + dx, newY = e.y + dy;
    if (player.isAt(newX, newY)) player.takeDamage(1);
    else if (map[newY][newX] != '#' && enemyAt(newX, newY) == nullptr) {
        e.x = newX;
        e.y = newY;
    }
}

bool Game::anyAlive() const {
    for (const Entity& e : enemies) {
        if (e.isAlive()) return true;
    }
    return false;
}