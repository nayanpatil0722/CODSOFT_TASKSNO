#include <array>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>

namespace {

constexpr int kBoardSize = 3;
constexpr char kPlayerX = 'X';
constexpr char kPlayerO = 'O';

using Board = std::array<std::array<char, kBoardSize>, kBoardSize>;

/// Trims leading and trailing whitespace from a string.
std::string trim(const std::string& text) {
    std::size_t start = 0;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }
    std::size_t end = text.size();
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(start, end - start);
}

/// Initializes a 3x3 board labeled with cell numbers '1' through '9'.
Board createBoard() {
    Board board{};
    char cell = '1';
    for (int row = 0; row < kBoardSize; ++row) {
        for (int col = 0; col < kBoardSize; ++col) {
            board[row][col] = cell++;
        }
    }
    return board;
}

/// Prints the current 3x3 board state to the console.
void displayBoard(const Board& board) {
    std::cout << '\n';
    for (int row = 0; row < kBoardSize; ++row) {
        std::cout << "  " << board[row][0] << " | " << board[row][1] << " | " << board[row][2] << '\n';
        if (row < kBoardSize - 1) {
            std::cout << " ---+---+---\n";
        }
    }
    std::cout << '\n';
}

/// Checks whether the specified cell number (1-9) is still unoccupied.
bool isCellAvailable(const Board& board, int position) {
    const int index = position - 1;
    const int row = index / kBoardSize;
    const int col = index % kBoardSize;
    return board[row][col] != kPlayerX && board[row][col] != kPlayerO;
}

/// Places the player's mark ('X' or 'O') at the chosen cell position (1-9).
void updateBoard(Board& board, int position, char player) {
    const int index = position - 1;
    const int row = index / kBoardSize;
    const int col = index % kBoardSize;
    board[row][col] = player;
}

/// Prompts the current player for a valid, unoccupied cell number (1-9).
/// Returns false if standard input reaches EOF.
bool readMove(const Board& board, char currentPlayer, int& position) {
    std::string line;
    while (true) {
        std::cout << "Player " << currentPlayer << ", enter your move (1-9): ";
        if (!std::getline(std::cin, line)) {
            return false;
        }

        const std::string trimmed = trim(line);
        std::istringstream iss(trimmed);
        int parsed = 0;
        char extra = '\0';
        if (!trimmed.empty() && (iss >> parsed) && !(iss >> extra)) {
            if (parsed < 1 || parsed > 9) {
                std::cout << "Invalid cell number. Please enter a number from 1 to 9.\n";
                continue;
            }
            if (!isCellAvailable(board, parsed)) {
                std::cout << "That cell is already taken. Choose another cell.\n";
                continue;
            }
            position = parsed;
            return true;
        }

        std::cout << "Invalid input. Please enter a single number from 1 to 9.\n";
    }
}

/// Returns true if the given player has three marks in a row, column, or diagonal.
bool checkWin(const Board& board, char player) {
    for (int i = 0; i < kBoardSize; ++i) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return true;
        }
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return true;
        }
    }

    const bool mainDiagonal =
        board[0][0] == player && board[1][1] == player && board[2][2] == player;
    const bool antiDiagonal =
        board[0][2] == player && board[1][1] == player && board[2][0] == player;
    return mainDiagonal || antiDiagonal;
}

/// Returns true if all cells on the board are filled with 'X' or 'O'.
bool checkDraw(const Board& board) {
    for (const auto& row : board) {
        for (char cell : row) {
            if (cell != kPlayerX && cell != kPlayerO) {
                return false;
            }
        }
    }
    return true;
}

/// Switches the active player between 'X' and 'O'.
char switchPlayer(char currentPlayer) {
    return currentPlayer == kPlayerX ? kPlayerO : kPlayerX;
}

/// Prompts the players whether they want to play another game.
bool askPlayAgain() {
    std::string line;
    while (true) {
        std::cout << "\nDo you want to play another game? (y/n): ";
        if (!std::getline(std::cin, line)) {
            return false;
        }

        std::string response = trim(line);
        for (char& ch : response) {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }

        if (response == "y" || response == "yes") {
            return true;
        }
        if (response == "n" || response == "no") {
            return false;
        }
        std::cout << "Please enter 'y' or 'n'.\n";
    }
}

/// Runs a complete two-player Tic-Tac-Toe match.
/// Returns false if the input stream reaches EOF.
bool playGame() {
    Board board = createBoard();
    char currentPlayer = kPlayerX;

    std::cout << "\nPlayer 1: X | Player 2: O\n";
    displayBoard(board);

    while (true) {
        int position = 0;
        if (!readMove(board, currentPlayer, position)) {
            std::cout << "\nInput stream closed. Exiting game.\n";
            return false;
        }

        updateBoard(board, position, currentPlayer);
        displayBoard(board);

        if (checkWin(board, currentPlayer)) {
            std::cout << "Result: Player " << currentPlayer << " wins!\n";
            return true;
        }

        if (checkDraw(board)) {
            std::cout << "Result: The game is a draw!\n";
            return true;
        }

        currentPlayer = switchPlayer(currentPlayer);
        std::cout << "Status: Game ongoing — Player " << currentPlayer << "'s turn.\n";
    }
}

}  // namespace

int main() {
    std::cout << "=== Tic-Tac-Toe Game (CodSoft Task 3) ===\n";

    do {
        if (!playGame()) {
            break;
        }
    } while (askPlayAgain());

    std::cout << "Thanks for playing Tic-Tac-Toe!\n";
    return 0;
}
