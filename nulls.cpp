#include <iostream>
#include <ctime>
#include <cstdlib>
#include <thread>
#include <chrono>

class TicTacToeApp {

private:
    // --- ДАНІ ---
    char board[3][3];
    char currentPlayer;

    // --- СЛУЖБОВІ МЕТОДИ (Приватні, бо потрібні тільки класу) ---

    void clearScreen() {
#ifdef _WIN32
        std::system("cls");
#else
        std::system("clear");
#endif
    }

    void pauseGame() {
        std::cout << "\nPress Enter to continue...";
        std::cin.ignore();
        std::cin.get();
    }

    void resetBoard() {
        char startBoard[3][3] = { {'1','2','3'}, {'4','5','6'}, {'7','8','9'} };
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                board[i][j] = startBoard[i][j];
            }
        }
        currentPlayer = 'X';
    }

    void drawBoard() {
        clearScreen();
        std::cout << "\n-------------\n";
        for (int i = 0; i < 3; i++) {
            std::cout << "| ";
            for (int j = 0; j < 3; j++) {
                std::cout << board[i][j] << " | ";
            }
            std::cout << "\n-------------\n";
        }
    }

    char checkWin() {
        for (int i = 0; i < 3; i++) {
            if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) return board[i][0];
            if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) return board[0][i];
        }
        if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) return board[0][0];
        if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) return board[1][1];
        return '/';
    }

    // --- ЛОГІКА БОТА ---
    int getSmartMove() {
        // 1. Атака
        for (int i = 1; i <= 9; i++) {
            int r = (i - 1) / 3; int c = (i - 1) % 3;
            if (board[r][c] != 'X' && board[r][c] != 'O') {
                char backup = board[r][c]; board[r][c] = 'O';
                if (checkWin() == 'O') { board[r][c] = backup; return i; }
                board[r][c] = backup;
            }
        }
        // 2. Захист
        for (int i = 1; i <= 9; i++) {
            int r = (i - 1) / 3; int c = (i - 1) % 3;
            if (board[r][c] != 'X' && board[r][c] != 'O') {
                char backup = board[r][c]; board[r][c] = 'X';
                if (checkWin() == 'X') { board[r][c] = backup; return i; }
                board[r][c] = backup;
            }
        }
        // 3. Центр
        if (board[1][1] != 'X' && board[1][1] != 'O') return 5;
        // 4. Рандом
        while (true) {
            int rnd = rand() % 9 + 1;
            int r = (rnd - 1) / 3; int c = (rnd - 1) % 3;
            if (board[r][c] != 'X' && board[r][c] != 'O') return rnd;
        }
    }

    // --- РЕЖИМИ ГРИ (Приватні, викликаються тільки з меню) ---

    void playPvP() {
        resetBoard();
        int choice, moves = 0;
        while (true) {
            drawBoard();
            std::cout << "Player " << currentPlayer << " choose to play: ";
            std::cin >> choice;
            if (choice < 1 || choice > 9) {
                std::cout << "Invalid choice! (1-9 only)" << std::endl;
                pauseGame(); continue;
            }
            int row = (choice - 1) / 3; int col = (choice - 1) % 3;
            if (board[row][col] != 'X' && board[row][col] != 'O') {
                board[row][col] = currentPlayer; moves++;
                char winner = checkWin();
                if (winner == 'X' || winner == 'O') {
                    drawBoard(); std::cout << "!!! Player " << winner << " WINS !!!" << std::endl;
                    pauseGame(); break;
                }
                if (moves == 9) {
                    drawBoard(); std::cout << "!!! DRAW !!!" << std::endl;
                    pauseGame(); break;
                }
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
            else { std::cout << "This icon already taken!" << std::endl; pauseGame(); }
        }
    }

    void playPvPC() {
        resetBoard();
        int choice, moves = 0;
        currentPlayer = 'X';
        while (true) {
            drawBoard();
            if (currentPlayer == 'X') {
                std::cout << "Your choice: "; std::cin >> choice;
                if (choice < 1 || choice > 9) {
                    std::cout << "Invalid choice! Try 1-9." << std::endl;
                    pauseGame(); continue;
                }
            }
            else {
                std::cout << "PC is thinking..." << std::endl;
                std::this_thread::sleep_for(std::chrono::seconds(1));
                choice = getSmartMove();
                std::cout << "PC chose: " << choice << std::endl;
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }
            int row = (choice - 1) / 3; int col = (choice - 1) % 3;
            if (board[row][col] != 'X' && board[row][col] != 'O') {
                board[row][col] = currentPlayer; moves++;
                char winner = checkWin();
                if (winner == 'X' || winner == 'O') {
                    drawBoard();
                    if (winner == 'X') std::cout << "!!! You won !!!" << std::endl;
                    else std::cout << "!!! PC WON !!!" << std::endl;
                    pauseGame(); break;
                }
                if (moves == 9) {
                    drawBoard(); std::cout << "!!! DRAW !!!" << std::endl;
                    pauseGame(); break;
                }
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
            else { std::cout << "Cannot take already taken icon!" << std::endl; pauseGame(); }
        }
    }

    // --- ОБРОБКА ПОМИЛОК (RAGE QUIT) ---
    void handleInvalidInput() {
        int randomMsg = rand() % 6;

        if (randomMsg == 0) std::cout << "Naa you're not going anywhere!" << std::endl;
        else if (randomMsg == 1) std::cout << "NAa, invalid choice" << std::endl;
        else if (randomMsg == 2) std::cout << "What represent heck are you doin'?" << std::endl;
        else if (randomMsg == 3) std::cout << "Just give up, do not do this again!!!!!" << std::endl;
        else if (randomMsg == 4) std::cout << "WATCH THE MENU AGAIN!!!" << std::endl;
        else if (randomMsg == 5) {
            clearScreen();
            std::cout << "You think you're funny, huh?" << std::endl;
            std::this_thread::sleep_for(std::chrono::seconds(2));

            clearScreen();
            std::cout << ">:D>:D>:D>:D>:D>:D>:D>:D>:D" << std::endl;
            std::this_thread::sleep_for(std::chrono::seconds(2));

            clearScreen();
            std::cout << "You wanna see something funny?" << std::endl;
            std::this_thread::sleep_for(std::chrono::seconds(2));

            clearScreen();
            std::this_thread::sleep_for(std::chrono::seconds(2));
            std::cout << "\nGO FOR A WALK AND TOUCH THE GRASS !!!" << std::endl;

            std::this_thread::sleep_for(std::chrono::seconds(4));
            exit(0);
        }

        if (randomMsg != 5) {
            std::cout << "\nPress Enter...";
            std::cin.ignore(); std::cin.get();
        }
    }

public:
    // --- КОНСТРУКТОР ---
    TicTacToeApp() {
        // Ініціалізуємо рандом при створенні програми
        srand(time(0));
    }

    // --- ГОЛОВНИЙ ПУБЛІЧНИЙ МЕТОД ---
    void run() {
        int op;
        do {
            clearScreen();
            std::cout << "==================================" << std::endl;
            std::cout << "Tic tac toe Hub" << std::endl;
            std::cout << "1 - PVP" << std::endl;
            std::cout << "2 - vs PC" << std::endl;
            std::cout << "0 - exit" << std::endl;
            std::cout << "Select option: ";
            std::cin >> op;
            std::cout << "==================================" << std::endl;

            switch (op) {
            case 1:
                playPvP();
                break;
            case 2:
                playPvPC();
                break;
            case 0:
                std::cout << "I always come back!" << std::endl;
                break;
            default:
                // Викликаємо наш спеціальний метод для обробки помилок
                handleInvalidInput();
                break;
            }
        } while (op != 0);
    }
};
int main() {

    TicTacToeApp game;

    game.run();

    return 0;
}
