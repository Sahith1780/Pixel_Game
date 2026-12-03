#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

void draw(vector<vector<char>>grid, int moves){
    system("cls"); 
    for(int i=0;i< grid.size(); i++) {
        for (int j= 0; j < grid[i].size(); j++) {
            cout << grid[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
    cout << "Moves: " << moves << endl;
}

int main() {
    int size = 10;

    // 10x10 grid 
    vector<vector<char>> grid(size, vector<char>(size, '.'));

    // player starts 
    int x = 0;
    int y = size - 1;

    // goal is top right
    int goalX = size - 1;
    int goalY = 0;
    grid[goalY][goalX] = 'G';

    int moves =0;
    char key;

    while (true) {
        grid[y][x] = '@';
        draw(grid, moves);
        grid[y][x] = '.';

        // checking 
        if (x == goalX && y == goalY) {
            cout << "You reached the goal! You win!" << endl;
            cout << "Total moves: " << moves << endl;
            break;
        }

        cout << "Enter w/a/s/d to move (q to quit): ";
        cin >> key;

        if (key == 'q') {
            cout << "Game over" << endl;
            break;
        }

        // new position 
        int newX = x;
        int newY = y;

        if (key == 'w') {
            newY = y - 1;   // up
        }
        else if (key == 's') {
            newY = y + 1;   // down
        }
        else if (key == 'a') {
            newX = x - 1;   // left
        }
        else if (key == 'd') {
            newX = x + 1;   // right
        }

        // boundary checking 
        if (newX >= 0 && newX < size && newY >= 0 && newY < size) {
            if (newX != x || newY !=y){
                x = newX;
                y = newY;
                moves++;
            }
        }
    }
        

    system("pause");
    return 0;
}
