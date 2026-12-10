#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

const int SIZE = 10;     // grid is SIZE x SIZE
const int MAX_LIVES = 3;

// The player: holds position and knows how to move
class Player {
public:
    int x;
    int y;

    Player(int startX, int startY) {
        x = startX;
        y = startY;
    }

    // moves by (dx, dy) if the new spot is inside the grid
    // returns true if the player really moved
    bool move(int dx, int dy) {
        int newX = x + dx;
        int newY = y + dy;
        if (newX < 0 || newX >= SIZE || newY < 0 || newY >= SIZE) {
            return false;   // edge of the grid, blocked
        }
        x = newX;
        y = newY;
        return true;
    }
};

// An obstacle: just a position and a symbol
struct Obstacle {
    int x;
    int y;
    char symbol;
};

// checks if any obstacle is at (x, y)
bool hitObstacle(const vector<Obstacle>& obstacles, int x, int y) {
    for (size_t i = 0; i < obstacles.size(); i++) {
        if (obstacles[i].x == x && obstacles[i].y == y) {
            return true;
        }
    }
    return false;
}

// places 5 to 8 obstacles randomly
// never on the player, the goal, or another obstacle
// also keeps the squares next to the player and goal free so nobody gets trapped
void placeObstacles(vector<Obstacle>& obstacles, const Player& player, int goalX, int goalY) {
    int count = 5 + rand() % 4;   // 5, 6, 7 or 8
    int placed = 0;

    while (placed < count) {
        int ox = rand() % SIZE;
        int oy = rand() % SIZE;

        // too close to the player start
        if (abs(ox - player.x) <= 1 && abs(oy - player.y) <= 1) {
            continue;
        }
        // too close to the goal
        if (abs(ox - goalX) <= 1 && abs(oy - goalY) <= 1) {
            continue;
        }
        // already an obstacle here
        if (hitObstacle(obstacles, ox, oy)) {
            continue;
        }

        Obstacle o;
        o.x = ox;
        o.y = oy;
        o.symbol = '#';
        obstacles.push_back(o);
        placed++;
    }
}

// draws the player, obstacles and goal together
void draw(const Player& player, const vector<Obstacle>& obstacles, int goalX, int goalY, int moves, int lives) {
    system("cls");   // use "clear" on Mac/Linux

    vector<vector<char>> grid(SIZE, vector<char>(SIZE, '.'));
    grid[goalY][goalX] = 'G';
    for (size_t i = 0; i < obstacles.size(); i++) {
        grid[obstacles[i].y][obstacles[i].x] = obstacles[i].symbol;
    }
    grid[player.y][player.x] = '@';

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cout << grid[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
    cout << "Moves: " << moves << "   Lives: " << lives << endl;
}

int main() {
    srand(time(0));   // different obstacles every game

    Player player(0, SIZE - 1);      // start bottom left
    int goalX = SIZE - 1;            // goal top right
    int goalY = 0;

    vector<Obstacle> obstacles;
    placeObstacles(obstacles, player, goalX, goalY);

    int moves = 0;
    int lives = MAX_LIVES;
    string message = "";
    char key;

    while (true) {
        draw(player, obstacles, goalX, goalY, moves, lives);
        if (message != "") {
            cout << message << endl;
            message = "";
        }

        // win check (same as week 1)
        if (player.x == goalX && player.y == goalY) {
            cout << "You reached the goal! You win!" << endl;
            cout << "Total moves: " << moves << endl;
            break;
        }

        // lose check
        if (lives <= 0) {
            cout << "GAME OVER - you lost all your lives!" << endl;
            break;
        }

        cout << "Enter w/a/s/d to move (q to quit): ";
        if (!(cin >> key)) {
            break;   // input ended
        }
        if (key == 'q') {
            cout << "Game over" << endl;
            break;
        }

        int dx = 0;
        int dy = 0;
        if (key == 'w') {
            dy = -1;
        }
        else if (key == 's') {
            dy = 1;
        }
        else if (key == 'a') {
            dx = -1;
        }
        else if (key == 'd') {
            dx = 1;
        }
        else {
            message = "Use w, a, s or d.";
            continue;
        }

        // collision: moving into an obstacle costs a life and the move is blocked
        if (hitObstacle(obstacles, player.x + dx, player.y + dy)) {
            lives--;
            message = "You hit an obstacle! You lost a life.";
        }
        else if (player.move(dx, dy)) {
            moves++;
        }
    }

    system("pause");
    return 0;
}
