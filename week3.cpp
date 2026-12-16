#include <bits/stdc++.h>
#ifdef _WIN32
#include <conio.h>
#else
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>
#endif
using namespace std;

const int SIZE = 10;
const int MAX_LIVES = 3;

const int TICK_MS = 150;
const int GRAVITY = 1;
const int JUMP_SPEED = -3;
const int MAX_FALL = 3;
const int HIT_COOLDOWN = 6;

class Player {
public:
    int x;
    int y;
    int vy;

    Player(int startX, int startY) {
        x = startX;
        y = startY;
        vy = 0;
    }

    bool move(int dx, int dy) {
        int newX = x + dx;
        int newY = y + dy;
        if (newX < 0 || newX >= SIZE || newY < 0 || newY >= SIZE) {
            return false;
        }
        x = newX;
        y = newY;
        return true;
    }
};

struct Obstacle {
    int x;
    int y;
    char symbol;
};

struct Platform {
    int row;
    int startX;
    int endX;
};

struct Game {
    Player player;
    vector<Platform> platforms;
    vector<Obstacle> obstacles;
    int goalX;
    int goalY;
    int moves;
    int lives;
    int hitCooldown;
    int messageTimer;
    string message;

    Game() : player(0, SIZE - 1) {
        goalX = SIZE - 1;
        goalY = 0;
        moves = 0;
        lives = MAX_LIVES;
        hitCooldown = 0;
        messageTimer = 0;
        message = "";

        Platform p1 = {7, 1, 4};
        Platform p2 = {4, 4, 7};
        Platform p3 = {1, 6, 9};
        platforms.push_back(p1);
        platforms.push_back(p2);
        platforms.push_back(p3);
    }
};

bool onPlatform(const vector<Platform>& platforms, int x, int y) {
    for (size_t i = 0; i < platforms.size(); i++) {
        if (platforms[i].row == y && x >= platforms[i].startX && x <= platforms[i].endX) {
            return true;
        }
    }
    return false;
}

bool hitObstacle(const vector<Obstacle>& obstacles, int x, int y) {
    for (size_t i = 0; i < obstacles.size(); i++) {
        if (obstacles[i].x == x && obstacles[i].y == y) {
            return true;
        }
    }
    return false;
}

bool isSolid(const Game& g, int x, int y) {
    return onPlatform(g.platforms, x, y) || hitObstacle(g.obstacles, x, y);
}

bool onGround(const Game& g) {
    return g.player.y == SIZE - 1 || isSolid(g, g.player.x, g.player.y + 1);
}

void tick(Game& g, char key) {
    Player& p = g.player;

    if (g.hitCooldown > 0) {
        g.hitCooldown--;
    }
    if (g.messageTimer > 0) {
        g.messageTimer--;
        if (g.messageTimer == 0) {
            g.message = "";
        }
    }

    if ((key == 'w' || key == ' ') && onGround(g)) {
        p.vy = JUMP_SPEED;
        g.moves++;
    }

    int steps = abs(p.vy);
    int dir = (p.vy < 0) ? -1 : 1;
    for (int i = 0; i < steps; i++) {
        if (isSolid(g, p.x, p.y + dir)) {
            p.vy = 0;
            break;
        }
        if (!p.move(0, dir)) {
            p.vy = 0;
            break;
        }
    }

    p.vy = p.vy + GRAVITY;
    if (p.vy > MAX_FALL) {
        p.vy = MAX_FALL;
    }

    int dx = 0;
    if (key == 'a') {
        dx = -1;
    }
    else if (key == 'd') {
        dx = 1;
    }
    if (dx != 0) {
        int nx = p.x + dx;
        if (nx >= 0 && nx < SIZE && !onPlatform(g.platforms, nx, p.y)) {
            if (hitObstacle(g.obstacles, nx, p.y)) {
                if (g.hitCooldown == 0) {
                    g.lives--;
                    g.hitCooldown = HIT_COOLDOWN;
                    g.message = "You hit an obstacle! You lost a life.";
                    g.messageTimer = 8;
                }
            }
            else {
                p.move(dx, 0);
                g.moves++;
            }
        }
    }
}

bool canReachGoal(const Game& startGame) {
    bool seen[SIZE][SIZE][7] = {};
    queue<Game> todo;
    todo.push(startGame);
    seen[startGame.player.x][startGame.player.y][startGame.player.vy + 3] = true;

    char keys[4] = {0, 'a', 'd', 'w'};
    while (!todo.empty()) {
        Game current = todo.front();
        todo.pop();
        for (int k = 0; k < 4; k++) {
            Game next = current;
            tick(next, keys[k]);
            if (next.player.x == next.goalX && next.player.y == next.goalY) {
                return true;
            }
            if (!seen[next.player.x][next.player.y][next.player.vy + 3]) {
                seen[next.player.x][next.player.y][next.player.vy + 3] = true;
                todo.push(next);
            }
        }
    }
    return false;
}

void placeObstacles(Game& g) {
    vector<int> spotX;
    vector<int> spotY;
    for (int y = 1; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            if (onPlatform(g.platforms, x, y)) {
                continue;
            }
            bool ground = (y == SIZE - 1) || onPlatform(g.platforms, x, y + 1);
            if (!ground) {
                continue;
            }
            if (abs(x - g.player.x) <= 1 && abs(y - g.player.y) <= 1) {
                continue;
            }
            if (abs(x - g.goalX) <= 1 && abs(y - g.goalY) <= 1) {
                continue;
            }
            spotX.push_back(x);
            spotY.push_back(y);
        }
    }

    for (int attempt = 0; attempt < 200; attempt++) {
        g.obstacles.clear();
        vector<int> freeX = spotX;
        vector<int> freeY = spotY;
        int count = 5 + rand() % 4;
        if (count > (int)freeX.size()) {
            count = freeX.size();
        }
        for (int i = 0; i < count; i++) {
            int pick = rand() % freeX.size();
            Obstacle o;
            o.x = freeX[pick];
            o.y = freeY[pick];
            o.symbol = '#';
            g.obstacles.push_back(o);
            freeX.erase(freeX.begin() + pick);
            freeY.erase(freeY.begin() + pick);
        }
        if (canReachGoal(g)) {
            return;
        }
    }
    g.obstacles.clear();
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void draw(const Game& g) {
    clearScreen();

    vector<vector<char>> grid(SIZE, vector<char>(SIZE, '.'));
    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            if (onPlatform(g.platforms, x, y)) {
                grid[y][x] = '=';
            }
        }
    }
    grid[g.goalY][g.goalX] = 'G';
    for (size_t i = 0; i < g.obstacles.size(); i++) {
        grid[g.obstacles[i].y][g.obstacles[i].x] = g.obstacles[i].symbol;
    }
    grid[g.player.y][g.player.x] = '@';

    string out = "";
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            out += grid[i][j];
            out += ' ';
        }
        out += '\n';
    }
    out += string(SIZE * 2 - 1, '=') + "\n\n";
    out += "Moves: " + to_string(g.moves) + "   Lives: " + to_string(g.lives) + "\n";
    out += "a/d = move, w or space = jump, q = quit\n";
    if (g.message != "") {
        out += g.message + "\n";
    }
    cout << out << flush;
}

#ifdef _WIN32
char readKey() {
    char key = 0;
    while (_kbhit()) {
        key = _getch();
    }
    return tolower(key);
}
#else
void restoreTerminal();
termios savedSettings;
bool terminalReady = false;

void restoreTerminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &savedSettings);
}

char readKey() {
    if (!terminalReady) {
        tcgetattr(STDIN_FILENO, &savedSettings);
        termios raw = savedSettings;
        raw.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
        atexit(restoreTerminal);
        terminalReady = true;
    }
    char key = 0;
    while (true) {
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(STDIN_FILENO, &fds);
        timeval wait = {0, 0};
        if (select(STDIN_FILENO + 1, &fds, NULL, NULL, &wait) <= 0) {
            break;
        }
        char c;
        if (read(STDIN_FILENO, &c, 1) <= 0) {
            return 'q';
        }
        key = c;
    }
    return tolower(key);
}
#endif

int main() {
    srand(time(0));

    Game game;
    placeObstacles(game);

    while (true) {
        draw(game);

        if (game.player.x == game.goalX && game.player.y == game.goalY) {
            cout << "You reached the goal! You win!" << endl;
            cout << "Total moves: " << game.moves << endl;
            break;
        }
        if (game.lives <= 0) {
            cout << "GAME OVER - you lost all your lives!" << endl;
            break;
        }

        this_thread::sleep_for(chrono::milliseconds(TICK_MS));
        char key = readKey();
        if (key == 'q') {
            cout << "Game over" << endl;
            break;
        }

        tick(game, key);
    }

#ifdef _WIN32
    system("pause");
#endif
    return 0;
}
