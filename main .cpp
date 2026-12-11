#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// ANSI colors (X = blue, O = pink)
const string BLUE = "\033[1;96m";
const string PINK = "\033[1;95m";
const string WHITE = "\033[1;97m";
const string RESET = "\033[0m";

const string NAMES[5] = { "Mohamed", "Qassem", "Ahd", "Haidy", "Omar" };
char board[9];

// ---------- helpers ----------

int readNumber(int low, int high) {
    int n;
    while (true) {
        cin >> n;
        if (cin.fail()) {          // Input validation 1: user typed letters
            cin.clear();
            cin.ignore(1000, '\n');
        }
        else if (n >= low && n <= high) {
            cin.ignore(1000, '\n');
            return n;
        }
        else {
            cin.ignore(1000, '\n');
        }
        cout << "Please enter a number from " << low << " to " << high << ": ";
    }
}

string coloredMark(char c) {
    if (c == 'X') return BLUE + "X" + RESET;
    if (c == 'O') return PINK + "O" + RESET;
    return string(1, c);
}

string coloredName(const string& name, char mark) {
    return (mark == 'X' ? BLUE : PINK) + name + RESET;
}

void resetBoard() {
    for (int i = 0; i < 9; i++) board[i] = '1' + i;   // shows 1..9
}

void printBoard() {
    cout << "\n";
    for (int r = 0; r < 3; r++) {
        cout << "     " << coloredMark(board[r * 3]) << " " << WHITE << "|" << RESET << " "
            << coloredMark(board[r * 3 + 1]) << " " << WHITE << "|" << RESET << " "
            << coloredMark(board[r * 3 + 2]) << "\n";
        if (r < 2) cout << "    " << WHITE << "---+---+---" << RESET << "\n";
    }
    cout << "\n";
}

char checkWinner() {
    int wins[8][3] = { {0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6} };
    for (int i = 0; i < 8; i++) {
        char a = board[wins[i][0]], b = board[wins[i][1]], c = board[wins[i][2]];
        if (a == b && b == c) return a;
    }
    for (int i = 0; i < 9; i++)
        if (board[i] != 'X' && board[i] != 'O') return ' ';
    return 'D';
}

bool isFree(int i) { return board[i] != 'X' && board[i] != 'O'; }

// ---------- computer player ----------

int findWinningMove(char mark) {
    for (int i = 0; i < 9; i++) {
        if (isFree(i)) {          // Nested if inside for loop
            char old = board[i];
            board[i] = mark;
            bool win = (checkWinner() == mark);
            board[i] = old;
            if (win) return i;
        }
    }
    return -1;
}

int computerMove(char me, char opponent) {
    int m = findWinningMove(me);          // 1) win if possible
    if (m != -1) return m;
    m = findWinningMove(opponent);        // 2) block the opponent
    if (m != -1) return m;
    if (isFree(4)) return 4;              // 3) take the center
    int corners[4] = { 0, 2, 6, 8 };      // 4) then a corner
    for (int i = 0; i < 4; i++)
        if (isFree(corners[i])) return corners[i];
    for (int i = 0; i < 9; i++)           // 5) anything left
        if (isFree(i)) return i;
    return -1;
}

// ---------- menus ----------

void showNames(int takenIndex) {
    for (int i = 0; i < 5; i++) {
        if (i == takenIndex) continue;
        cout << "  " << (i + 1) << "- " << NAMES[i] << "\n";
    }
}

int chooseName(const string& who, int takenIndex) {
    cout << "\n" << who << ", choose your name:\n";
    showNames(takenIndex);
    cout << "Your choice: ";
    while (true) {
        int n = readNumber(1, 5) - 1;
        if (n != takenIndex) return n;
        cout << "That name is already taken. Choose another: ";
    }
}

void showInstructions() {
    cout << WHITE << "\n--- HOW TO PLAY ---\n" << RESET
        << "1. The board has 9 squares numbered from 1 to 9.\n"
        << "2. Players take turns placing X and O.\n"
        << "3. First player to get 3 marks in a row, column, or diagonal wins!\n";
}

// ---------- one full game ----------

char playGame(const string& nameX, const string& nameO, bool oIsComputer) {
    resetBoard();
    char turn = 'X';
    char result = ' ';

    while (result == ' ') {
        printBoard();
        string current = (turn == 'X') ? nameX : nameO;
        cout << "Turn: " << coloredName(current, turn) << " (" << coloredMark(turn) << ")\n";

        int move;
        if (turn == 'O' && oIsComputer) {
            move = computerMove('O', 'X');
            cout << "Computer plays square " << (move + 1) << "\n";
        }
        else {
            cout << "Choose a square (1-9): ";
            while (true) {
                move = readNumber(1, 9) - 1;
                if (isFree(move)) break;   // Input validation 2: square already taken
                cout << "That square is taken. Choose another (1-9): ";
            }
        }

        board[move] = turn;
        result = checkWinner();
        if (result == ' ') turn = (turn == 'X') ? 'O' : 'X';
    }

    printBoard();
    if (result == 'D') {
        cout << WHITE << "========== DRAW ==========" << RESET << "\n";
    }
    else {
        string winnerName = (result == 'X') ? nameX : nameO;
        cout << (result == 'X' ? BLUE : PINK)
            << "========== " << result << " WIN ==========" << RESET << "\n";
        cout << "Winner: " << coloredName(winnerName, result) << "\n";
    }
    return result;
}

// ---------- main ----------

int main() {
    srand((unsigned)time(0));
    cout << WHITE << "=========================\n"
        << "     THE TEAM GAME\n"
        << "=========================" << RESET << "\n";

    int mode = 0;
    do {
        cout << "\n1- Two players\n2- Play with the computer\n3- How to play\n4- Exit\nYour choice: ";
        mode = readNumber(1, 4);

        switch (mode) {
        case 1:
        case 2: {
            string nameX, nameO;
            bool vsComputer = (mode == 2);
            int scoreX = 0, scoreO = 0, draws = 0;

            if (!vsComputer) {
                int p1 = chooseName("Player 1 (X)", -1);
                int p2 = chooseName("Player 2 (O)", p1);
                nameX = NAMES[p1];
                nameO = NAMES[p2];
            }
            else {
                int p1 = chooseName("Player (X)", -1);
                nameX = NAMES[p1];
                nameO = "Computer";
            }

            char again = 'y';
            while (again == 'y' || again == 'Y') {
                char res = playGame(nameX, nameO, vsComputer);
                if (res == 'X') scoreX++;
                else if (res == 'O') scoreO++;
                else draws++;

                cout << "\nScore -> " << nameX << ": " << scoreX
                    << " | " << nameO << ": " << scoreO
                    << " | Draws: " << draws << "\n";

                cout << "Play Again? (y = same players, n = back to menu): ";
                cin >> again;
                cin.ignore(1000, '\n');
            }
            break;
        }
        case 3:
            showInstructions();
            break;
        case 4:
            cout << "\nGoodbye!\n";
            break;
        default:
            cout << "Invalid choice!\n";
            break;
        }
    } while (mode != 4);

    return 0;
}
