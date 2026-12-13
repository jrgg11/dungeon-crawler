#pragma once
#include <string>

struct Entity {
    std::string name;
    char symbol;
    int x,y;
    int hp, maxHp;

    Entity(std::string n, char s, int startX, int startY, int health) : name(n), symbol(s), x(startX), y(startY), hp(health), maxHp(health) {

    }

    bool isAt(int px, int py) const {
        return px==x && py==y;
    }

    bool isAlive() const {
        return hp>0;
    }

    void takeDamage(int damage) {
        if (hp-damage>0) hp-=damage;
        else hp=0;
    }

    void heal(int amount) {
        if (hp+amount>maxHp) hp=maxHp;
        else hp+=amount;
    }
};