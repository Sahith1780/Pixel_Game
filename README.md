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
