Pixel Game

This is my Week 1 project for the SkillMe internship. It is a small game that runs in the terminal, written in C++.

You play as the @ symbol at the bottom-left of a 10x10 grid. Reach the G in the top-right corner to win.

Controls--

Press w to move up, a to move left, s to move down and d to move right. Press Enter after each key. Press q to quit.

Rules--

You can't walk off the grid. If you try to move past an edge, nothing happens and it doesn't count as a move. The game counts your moves and shows the total when you win.

How to run--

Compile it with this command: g++ -std=c++17 "Pixel Game.cpp" -o "Pixel Game.exe"

Then open Pixel Game.exe. On Mac or Linux, change cls to clear in the code.

What I learned--

I learned how to build a 2D grid with vectors, move a character using x and y coordinates, and stop it at the edges.

Testing and known issues--

I tried a bunch of inputs to see what breaks. Walking into an edge does nothing and doesn't count as a move. Numbers and symbols are ignored, and typing a few letters at once just counts one move per letter.

Things that don't work yet: capital letters are ignored, so you need lowercase w, a, s and d. If the input suddenly ends (like pressing Ctrl+Z), the game keeps repeating the last move forever. Also, clearing the screen and pausing only work on Windows.

One bug I'm happy I fixed: my first .exe crashed on other computers with a missing DLL error. Compiling with -static solved it.

week 2


Pixel Game

This is my project for the SkillMe internship: a small game that runs in the terminal, written in C++. I'm building it week by week.

How to play

You are the @ symbol at the bottom-left of a 10x10 grid. Reach the G in the top-right corner to win. Press w to move up, a for left, s for down and d for right, then press Enter. Press q to quit.

Rules

You can't walk off the grid. If you try, nothing happens and it doesn't count as a move. There are 5 to 8 obstacles (#) placed randomly every time you start. They never land on you, on the goal, or on each other. You start with 3 lives. If you walk into an obstacle, you lose a life and the move is blocked, so you stay where you are. Lose all 3 lives and the game is over. The game counts your moves and shows the total when you win.

How the code works

The Player class holds the position and handles movement, and it stops at the edges. The Obstacle struct stores each obstacle's position and symbol. A vector keeps the list of obstacles, and one draw function shows the player, obstacles and goal together.

How to run it

Compile it with this command: g++ -std=c++17 week2.cpp -o week2.exe

Then open week2.exe. On Mac or Linux, change cls to clear in the code.

Things that don't work yet

Capital letters are ignored, so you need lowercase w, a, s and d. Clearing the screen and pausing at the end only work on Windows.

A bug I'm happy I fixed

My first .exe crashed on other computers with a missing DLL error. Compiling with -static solved it.

A small game that runs in the terminal, written in C++ for my SkillMe internship. I'm building it week by week. This version adds gravity, jumping and platforms.

WEEEK 3

You are the @ at the bottom-left of a 10x10 grid. Climb the three platforms (=) and reach the G in the top-right corner to win.
It runs in real time, so there's no Enter. Press a or d to move, w or space to jump, and q to quit.

Rules

You can't walk off the grid or through platforms. You can only jump while standing on something, so there's no double jump.
There are 5 to 8 random obstacles (#). Running into one from the side costs a life, and you can land on top of one safely.
You get a short break after a hit, so you can't lose all your lives at once.
You start with 3 lives, and the game is over when they run out.
The game checks every layout and re-rolls it until the goal can be reached.

Physics settings

The game updates every 150 ms, about 6.7 times a second. That is fast enough to feel alive and slow enough to follow in a terminal.
Gravity is 1 cell per tick, so falling speeds up smoothly. A jump has speed -3, which is 6 cells high and about a second long, enough to clear the 3-row gaps between platforms.
The fastest fall is 3 cells per tick, and the player moves one cell at a time, so it can never skip through a platform.

How to run it

Compile it with: g++ -std=c++17 -static week3.cpp -o week3.exe
Then open week3.exe. The -static option makes the .exe work on computers without a compiler.

Code

Player holds the position and vertical speed, Obstacle and Platform are small structs, and a Game struct holds everything. One tick function updates the game each tick.

Known issues

The real-time keys use conio.h, so they are made for Windows. The screen is cleared every tick, so it can flicker a little.

A bug I fixed

My first .exe crashed on other computers with a missing DLL error. Compiling with -static solved it.

Next up: levels from text files, coins and a score in Week 4.


Week 4
Pixel Game

A small platformer that runs in the terminal, written in C++ for my SkillMe internship. I built it over four weeks: a moving character, obstacles and lives, gravity and jumping, and now levels, coins and a score.

How to play

Press 1 on the menu to start. You are the @ at the bottom-left. Climb the platforms (#), collect the coins (C) and reach the goal (G) to finish the level. There are two levels, and the game ends with a win screen and your final score.
It runs in real time, so there is no Enter key. Press a or d to move, w or the space bar to jump, and q to quit.

Rules

You can't walk through platforms, and you can only jump while standing on something, so there is no double jump.
The X tiles are obstacles. Running into one from the side costs a life, and you can land on top of one safely. After a hit you get a short break so you can't lose all your lives at once.
You start with 3 lives, and they carry over to level 2. Lose all 3 and the game is over.

Scoring

Each coin is worth 10 points, and it disappears when you pick it up, so it only counts once. Finishing a level gives 50 points plus a time bonus of up to 50 that shrinks the longer you take. The game remembers your best score in a file called highscore.txt.

How to run it

You need a C++ compiler (g++). Keep level1.txt and level2.txt in the same folder as the game.
Compile it with: g++ -std=c++17 -static week4.cpp -o week4.exe
Then open week4.exe. Windows players can also download the ready-made app from the Releases section, extract it, and double-click PixelGame.exe.

How to run the tests

Run: week4.exe --test
It prints PASS or FAIL for five checks: collisions, scoring, the gravity limit, level loading, and that both levels can be completed. Run it from the folder that holds the level files, or the last test can't find them.

Making your own level

Levels are plain text files, one character per tile. Use . for empty space, # for a platform, X for an obstacle, C for a coin, @ for the start and G for the goal. Every row must be the same length, and there must be exactly one @ and one G. If a level file is broken, the game refuses to load it.

How the code works

The Player class holds the position and speed. A Game struct holds the level, the score and the lives. A tick function updates the game every 150 ms, and a GameState enum (Menu, Playing, GameOver) controls the screens. Gravity is 1 cell per tick, a jump is 6 cells high, and the player moves one cell at a time so it can never skip through a platform.

Known issues

The real-time keys use conio.h, so they are made for Windows. The screen is cleared every tick, so it can flicker a little.

A bug I fixed

My first .exe crashed on other computers with a missing DLL error. Compiling with -static solved it.

Keep the blank lines so GitHub shows each part as its own short paragraph. The screenshots or demo video of both levels that the task asks for go in your LinkedIn post, and you can also upload them to the repo. I wrote the line about flickering and Windows keys from how the code is built, not from your computer, so change it if what you see is different.
