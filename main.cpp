#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

struct Entity {
    string name;
    char symbol;
    int x,y;
    int hp;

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
};

Entity* enemyAt(vector<Entity>& enemies, int x, int y) {
    for (Entity& e : enemies) {
        if (e.isAt(x,y) && e.isAlive()) {
            return &e;
        }
    }
    return nullptr;
}

void enemyTurn(Entity& e, Entity& player, vector<Entity>& enemies, const vector<string>& map) {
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
    else if (map[newY][newX] != '#' && enemyAt(enemies, newX, newY) == nullptr) {
        e.x = newX;
        e.y = newY;
    }
}

bool anyAlive(const vector<Entity>& enemies) {
    for (const Entity& e : enemies) {
        if (e.isAlive()) return true;
    }
    return false;
}

int main() {
    vector<string> map = {
        "##########",
        "#...#....#",
        "#...#....#",
        "#........#",
        "##########"
    };
    const int height = map.size();
    const int width = map[0].size();
    Entity player{"Hero", '@', 2,2, 20};
    vector<Entity> enemies = {
        {"Goblin", 'g', 7, 1, 5},
        {"Rat", 'r', 5, 3, 2},
        {"Orc", 'O', 8, 3, 8}
    };
    while(true){
        Entity *target;
        for (int y=0;y<height;y++) {
            for (int x=0;x<width;x++) {
                target = enemyAt(enemies,x,y);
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

        if (player.isAlive()) {
            cout<<"YOU DIED!"<<endl;
            return 0;
        }
        if (!anyAlive(enemies)) {
            cout<<"YOU WON!"<<endl;
            return 0;
        }

        char cmd;
        int newX=player.x,newY=player.y;
        if (!(cin>>cmd)) break;
        switch (cmd) {
            case 'w': newY--; break;
            case 's': newY++; break;
            case 'd': newX++; break;
            case 'a': newX--; break;
            case 'q': return 0;
        }
        target = enemyAt(enemies,newX,newY);
        if (target!=nullptr) {
            target->takeDamage(2);
        }
        else if (map[newY][newX]!='#') {
            player.x=newX;
            player.y=newY;
        }

        for (Entity& e : enemies) {
            if (e.isAlive()) {
                enemyTurn(e,player,enemies,map);
            }
        }
    }
    return 0;
}