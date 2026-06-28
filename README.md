
Markdown
# Console Tic-Tac-Toe Engine (C++)

A fully functional, console-based Tic-Tac-Toe game developed in C++ with a strict focus on Object-Oriented Programming (OOP) principles and low-level algorithmic logic. 

This project was built intentionally **without** using standard C++ container libraries (like `std::vector`) or ready-made algorithms (like `<algorithm>`). The goal was to demonstrate a deep understanding of memory management, raw array manipulation, and custom algorithm design.

## 🚀 Features

* **Strict OOP Architecture:** The entire game logic, UI rendering, and bot behavior are encapsulated within a single `TicTacToeApp` class. Only the `.run()` method is exposed publicly.
* **Two Game Modes:** * **PvP (Player vs Player):** Standard local multiplayer.
    * **PvE (Player vs PC):** Includes a custom-built "Smart Bot".
* **Smart Bot Logic:** The PC opponent doesn't just make random moves. It evaluates the board in real-time using the following priority queue:
    1.  **Attack:** Checks if it can win in the current turn.
    2.  **Defend:** Checks if the player is about to win and blocks them.
    3.  **Center Control:** Takes the center cell if available.
    4.  **Randomization:** Picks a random available cell if no immediate threats or winning moves exist.
* **Easter Eggs & Error Handling:** Includes a built-in custom handler (`handleInvalidInput()`) with randomized responses and thread-sleep delays for users who try to break the menu.

## 🛠️ Technical Details & Constraints

To showcase core Computer Science fundamentals, this project adheres to specific constraints:

1.  **Pure 2D Logic:** The game board is implemented as a strict 2D array (`char board[3][3]`). Matrix calculations and win-condition checks are performed directly in 2D space without flattening the data into a 1D array.
2.  **No `std::vector`:** All data structures are fixed-size primitive arrays to ensure minimal memory overhead.
3.  **Cross-Platform UI Clearing:** Uses preprocessor directives (`#ifdef _WIN32`) to ensure the console clears correctly on both Windows (`cls`) and Unix-based systems (`clear`).

## 💻 How to Run

You can compile this code using any standard C++ compiler (like GCC or MSVC). 

**Using G++ (Linux/macOS/Windows with MinGW):**
```bash
g++ main.cpp -o tictactoe
./tictactoe

Controls
Navigate the main menu using 1, 2, or 0.

During gameplay, input a number from 1 to 9 to place your mark on the corresponding grid cell.
