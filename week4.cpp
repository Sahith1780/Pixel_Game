// PixelForge - Week 4
// Two levels loaded from text files, coins and a score, a game-state machine,
// and self-checking tests (run the program with --test).
#include <bits/stdc++.h>
#ifdef _WIN32
#include <conio.h>
#else
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>
#endif
using namespace std;

const int MAX_LIVES = 3;
const int TICK_MS = 150;
const int GRAVITY = 1;
const int JUMP_SPEED = -3;
const int MAX_FALL = 3;
const int HIT_COOLDOWN = 6;

const int COIN_POINTS = 10;
const int LEVEL_BONUS = 50;
const int TIME_BONUS_MAX = 50;

const int LEVEL_COUNT = 2;
const string LEVEL_FILES[LEVEL_COUNT] = {"level1.txt", "level2.txt"};
const string HIGH_SCORE_FILE = "highscore.txt";

enum class GameState { Menu, Playing, GameOver };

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

    bool move(int dx, int dy, int width, int height) {
        int newX = x + dx;
        int newY = y + dy;
        if (newX < 0 || newX >= width || newY < 0 || newY >= height) {
            return false;
        }
        x = newX;
        y = newY;
        return true;
    }
};

// Level file symbols:
//   .  empty space      #  solid platform     X  obstacle (costs a life)
//   C  coin             G  goal               @  player start
struct Game {
    vector<string> grid;
    int width;
    int height;
    Player player;
    int goalX;
    int goalY;
    int level;
    int score;
    int lives;
    int hitCooldown;
    int messageTimer;
    int ticks;
    bool won;
    string message;

    Game() : player(0, 0) {
        width = 0;
        height = 0;
        goalX = 0;
        goalY = 0;
        level = 0;
        score = 0;
        lives = MAX_LIVES;
        hitCooldown = 0;
        messageTimer = 0;
        ticks = 0;
        won = false;
        message = "";
    }
};

// Turns rows of text into a level. Returns false if the level is not valid.
bool parseLevel(const vector<string>& rows, Game& g) {
    if (rows.empty()) {
        return false;
    }
    int width = rows[0].size();
    int startCount = 0;
    int goalCount = 0;
    int startX = 0, startY = 0, goalX = 0, goalY = 0;

    for (size_t y = 0; y < rows.size(); y++) {
        if ((int)rows[y].size() != width) {
            return false;
        }
        for (int x = 0; x < width; x++) {
            char c = rows[y][x];
            if (string(".#XCG@").find(c) == string::npos) {
                return false;
            }
            if (c == '@') {
                startCount++;
                startX = x;
                startY = y;
            }
            if (c == 'G') {
                goalCount++;
                goalX = x;
                goalY = y;
            }
        }
    }
    if (startCount != 1 || goalCount != 1) {
        return false;
    }

    g.grid = rows;
    g.grid[startY][startX] = '.';
    g.width = width;
    g.height = rows.size();
    g.player = Player(startX, startY);
    g.goalX = goalX;
    g.goalY = goalY;
    g.hitCooldown = 0;
    g.messageTimer = 0;
    g.message = "";
    g.ticks = 0;
    return true;
}

bool loadLevel(const string& path, Game& g) {
    ifstream file(path);
    if (!file.is_open()) {
        return false;
    }
    vector<string> rows;
    string line;
    while (getline(file, line)) {
        // files saved on Windows end each line with \r, so remove it
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            rows.push_back(line);
        }
    }
    return parseLevel(rows, g);
}

bool isSolid(const Game& g, int x, int y) {
    if (x < 0 || x >= g.width || y < 0 || y >= g.height) {
        return false;
    }
    return g.grid[y][x] == '#' || g.grid[y][x] == 'X';
}

bool onGround(const Game& g) {
    return g.player.y == g.height - 1 || isSolid(g, g.player.x, g.player.y + 1);
}

// picking up a coin removes it from the grid, so it can only count once
void collectCoin(Game& g) {
    if (g.grid[g.player.y][g.player.x] == 'C') {
        g.grid[g.player.y][g.player.x] = '.';
        g.score += COIN_POINTS;
    }
}

bool atGoal(const Game& g) {
    return g.player.x == g.goalX && g.player.y == g.goalY;
}

// key is 'a', 'd', 'w', ' ' or 0 (no key)
void tick(Game& g, char key) {
    Player& p = g.player;
    g.ticks++;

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
    }

    // move one cell at a time so the player never skips through a platform
    int steps = abs(p.vy);
    int dir = (p.vy < 0) ? -1 : 1;
    for (int i = 0; i < steps; i++) {
        if (isSolid(g, p.x, p.y + dir)) {
            p.vy = 0;
            break;
        }
        if (!p.move(0, dir, g.width, g.height)) {
            p.vy = 0;
            break;
        }
        collectCoin(g);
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
        if (nx >= 0 && nx < g.width) {
            char tile = g.grid[p.y][nx];
            if (tile == 'X') {
                // blocked, and costs a life (the cooldown stops lives draining every tick)
                if (g.hitCooldown == 0) {
                    g.lives--;
                    g.hitCooldown = HIT_COOLDOWN;
                    g.message = "You hit an obstacle! You lost a life.";
                    g.messageTimer = 8;
                }
            }
            else if (tile != '#') {
                p.move(dx, 0, g.width, g.height);
                collectCoin(g);
            }
        }
    }
}

// bonus for finishing a level: fixed bonus + a time bonus that shrinks as ticks pass
int levelBonus(int ticks) {
    int timeBonus = TIME_BONUS_MAX - ticks / 4;
    if (timeBonus < 0) {
        timeBonus = 0;
    }
    return LEVEL_BONUS + timeBonus;
}

void finishLevel(Game& g) {
    g.score += levelBonus(g.ticks);
    g.level++;
    if (g.level >= LEVEL_COUNT) {
        g.won = true;
    }
}

bool beginGame(Game& g) {
    g.level = 0;
    g.score = 0;
    g.lives = MAX_LIVES;
    g.won = false;
    return loadLevel(LEVEL_FILES[0], g);
}

int loadHighScore() {
    ifstream file(HIGH_SCORE_FILE);
    int best = 0;
    if (file >> best) {
        return best;
    }
    return 0;
}

void saveHighScore(int best) {
    ofstream file(HIGH_SCORE_FILE);
    file << best << endl;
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
    string out = "";
    for (int y = 0; y < g.height; y++) {
        for (int x = 0; x < g.width; x++) {
            char c = g.grid[y][x];
            if (x == g.player.x && y == g.player.y) {
                c = '@';
            }
            out += c;
            out += ' ';
        }
        out += '\n';
    }
    out += string(g.width * 2 - 1, '=') + "\n\n";
    out += "Level " + to_string(g.level + 1) + "/" + to_string(LEVEL_COUNT);
    out += "   Score: " + to_string(g.score);
    out += "   Lives: " + to_string(g.lives) + "\n";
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

char waitForKey() {
    char key = 0;
    while (key == 0) {
        this_thread::sleep_for(chrono::milliseconds(50));
        key = readKey();
    }
    return key;
}

// ---------- tests (run with --test) ----------

int testsFailed = 0;

void report(bool ok, const string& name) {
    cout << (ok ? "PASS " : "FAIL ") << name << endl;
    if (!ok) {
        testsFailed++;
    }
}

Game makeGame(const vector<string>& rows) {
    Game g;
    parseLevel(rows, g);
    return g;
}

void testCollision() {
    Game g = makeGame({".....",
                       ".....",
                       ".....",
                       ".....",
                       "@.XG#"});
    tick(g, 'd');
    tick(g, 'd');
    bool hazardOk = g.lives == MAX_LIVES - 1 && g.player.x == 1;

    Game h = makeGame({".....",
                       ".....",
                       ".....",
                       ".....",
                       "@#..G"});
    tick(h, 'd');
    bool wallOk = h.lives == MAX_LIVES && h.player.x == 0;
    report(hazardOk && wallOk, "collision: obstacle costs a life, platform just blocks");
}

void testScore() {
    Game g = makeGame({".....",
                       ".....",
                       ".....",
                       ".....",
                       "@C..G"});
    tick(g, 'd');
    bool first = g.score == COIN_POINTS && g.grid[4][1] == '.';
    tick(g, 'a');
    tick(g, 'd');
    bool once = g.score == COIN_POINTS;
    bool bonus = levelBonus(0) == LEVEL_BONUS + TIME_BONUS_MAX && levelBonus(100000) == LEVEL_BONUS;
    report(first && once && bonus, "score: a coin counts exactly once, bonus never below the base");
}

void testGravityClamp() {
    Game g = makeGame({"@....",
                       ".....",
                       ".....",
                       ".....",
                       ".....",
                       ".....",
                       ".....",
                       "....G"});
    bool speedOk = true;
    for (int i = 0; i < 30; i++) {
        tick(g, 0);
        if (g.player.vy > MAX_FALL) {
            speedOk = false;
        }
    }
    bool floorOk = g.player.y == g.height - 1;

    Game h = makeGame({".....",
                       "@....",
                       ".....",
                       ".....",
                       "....G"});
    h.player.vy = -3;
    for (int i = 0; i < 5; i++) {
        tick(h, 0);
    }
    bool topOk = h.player.y >= 0 && h.player.y < h.height;
    report(speedOk && floorOk && topOk, "gravity: fall speed is capped and the player stays inside the grid");
}

void testLevelLoading() {
    Game g;
    bool good = parseLevel({"..G", "@C#", "..."}, g) && g.player.x == 0 && g.player.y == 1 &&
                g.goalX == 2 && g.goalY == 0 && g.grid[1][0] == '.';
    Game a, b, c;
    bool noGoal = !parseLevel({"...", "@.."}, a);
    bool ragged = !parseLevel({"..G", "@."}, b);
    bool badChar = !parseLevel({"..G", "@?."}, c);
    report(good && noGoal && ragged && badChar, "levels: valid text loads, broken text is rejected");
}

bool canWin(const Game& start) {
    set<tuple<int, int, int>> seen;
    queue<Game> todo;
    todo.push(start);
    seen.insert(make_tuple(start.player.x, start.player.y, start.player.vy));
    char keys[4] = {0, 'a', 'd', 'w'};
    while (!todo.empty()) {
        Game current = todo.front();
        todo.pop();
        for (int k = 0; k < 4; k++) {
            Game next = current;
            tick(next, keys[k]);
            if (atGoal(next)) {
                return true;
            }
            tuple<int, int, int> state = make_tuple(next.player.x, next.player.y, next.player.vy);
            if (!seen.count(state)) {
                seen.insert(state);
                todo.push(next);
            }
        }
    }
    return false;
}

void testLevelsWinnable() {
    bool ok = true;
    for (int i = 0; i < LEVEL_COUNT; i++) {
        Game g;
        if (!loadLevel(LEVEL_FILES[i], g) || !canWin(g)) {
            ok = false;
        }
    }
    report(ok, "levels: both level files load and the goal can be reached");
}

int runTests() {
    testCollision();
    testScore();
    testGravityClamp();
    testLevelLoading();
    testLevelsWinnable();
    cout << (testsFailed == 0 ? "All tests passed." : "Some tests failed.") << endl;
    return testsFailed == 0 ? 0 : 1;
}

// ---------- main game ----------

int main(int argc, char* argv[]) {
    if (argc > 1 && string(argv[1]) == "--test") {
        return runTests();
    }

    GameState state = GameState::Menu;
    Game game;
    int highScore = loadHighScore();
    bool running = true;

    while (running) {
        switch (state) {
            case GameState::Menu: {
                clearScreen();
                cout << "=== PIXEL GAME ===" << endl << endl;
                cout << "Climb the platforms, collect coins (C) and reach the goal (G)." << endl;
                cout << "Avoid the obstacles (X). You have " << MAX_LIVES << " lives." << endl << endl;
                cout << "High score: " << highScore << endl << endl;
                cout << "Press 1 to play, q to quit" << endl;
                char choice = 0;
                while (choice != '1' && choice != 'q') {
                    choice = waitForKey();
                }
                if (choice == 'q') {
                    running = false;
                }
                else if (beginGame(game)) {
                    state = GameState::Playing;
                }
                else {
                    cout << "Could not load " << LEVEL_FILES[0] << ". Keep the level files in the same folder as the game." << endl;
                    running = false;
                }
                break;
            }

            case GameState::Playing: {
                draw(game);

                if (atGoal(game)) {
                    finishLevel(game);
                    if (game.won) {
                        state = GameState::GameOver;
                    }
                    else if (loadLevel(LEVEL_FILES[game.level], game)) {
                        cout << "Level complete! Get ready for level " << game.level + 1 << "..." << endl;
                        this_thread::sleep_for(chrono::milliseconds(1500));
                    }
                    else {
                        cout << "Could not load " << LEVEL_FILES[game.level] << "." << endl;
                        running = false;
                    }
                    break;
                }
                if (game.lives <= 0) {
                    state = GameState::GameOver;
                    break;
                }

                this_thread::sleep_for(chrono::milliseconds(TICK_MS));
                char key = readKey();
                if (key == 'q') {
                    state = GameState::GameOver;
                    break;
                }
                tick(game, key);
                break;
            }

            case GameState::GameOver: {
                bool newRecord = false;
                if (game.score > highScore) {
                    highScore = game.score;
                    saveHighScore(highScore);
                    newRecord = true;
                }
                clearScreen();
                if (game.won) {
                    cout << "*** YOU WIN! You finished all " << LEVEL_COUNT << " levels! ***" << endl;
                }
                else {
                    cout << "*** GAME OVER ***" << endl;
                }
                cout << "Final score: " << game.score << endl;
                if (newRecord) {
                    cout << "New high score!" << endl;
                }
                else {
                    cout << "High score: " << highScore << endl;
                }
                cout << endl << "Play again? (y/n): " << flush;
                char answer = 0;
                while (answer != 'y' && answer != 'n' && answer != 'q') {
                    answer = waitForKey();
                }
                if (answer == 'y' && beginGame(game)) {
                    state = GameState::Playing;
                }
                else {
                    running = false;
                }
                break;
            }
        }
    }

    cout << endl;
#ifdef _WIN32
    system("pause");
#endif
    return 0;
}
