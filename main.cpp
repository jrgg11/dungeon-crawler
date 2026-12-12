#include <iostream>
#include <string>
#include <vector>
using namespace std;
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
    int playerX=2 , playerY=2;
    while(true){
        for (int y=0;y<height;y++) {
            for (int x=0;x<width;x++) {
                if (x==playerX && y==playerY)
                    cout<<'@';
                else cout<<map[y][x];
            }
            cout<<endl;
        }
        char cmd;
        int newX=playerX,newY=playerY;
        if (!(cin>>cmd)) break;
        switch (cmd) {
            case 'w': newY--; break;
            case 's': newY++; break;
            case 'd': newX++; break;
            case 'a': newX--; break;
            case 'q': return 0;
        }
        if (map[newY][newX]!='#') {
            playerX=newX;
            playerY=newY;
        }
    }
    return 0;
}