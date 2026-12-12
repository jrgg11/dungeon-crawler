#include <iostream>
#include <string>
#include <vector>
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
    Entity goblin{"Goblin", 'g', 7, 1, 5};
    while(true){
        for (int y=0;y<height;y++) {
            for (int x=0;x<width;x++) {
                if (player.isAt(x,y))
                    cout<<player.symbol;
                else if (goblin.isAlive() && goblin.isAt(x,y))
                    cout<<goblin.symbol;
                else cout<<map[y][x];
            }
            cout<<endl;
        }
        cout<<player.name<<"'s health is: "<<player.hp<<endl;
        cout<<goblin.name<<"'s health is: "<<goblin.hp<<endl;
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
        if (goblin.isAlive() && goblin.isAt(newX,newY)) {
            goblin.takeDamage(2);
            if (goblin.isAlive()) player.takeDamage(1);
        }
        else if (map[newY][newX]!='#') {
            player.x=newX;
            player.y=newY;
        }
    }
    return 0;
}