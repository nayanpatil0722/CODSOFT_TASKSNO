#include <iostream>
#include <limits>
#include <random>
#include <string>

namespace {

constexpr int kMinNumber = 1;
constexpr int kMaxNumber = 100;

/// Generates a uniformly distributed random integer in [minVal, maxVal].
int generateRandomNumber(int minVal, int maxVal) {
    std::random_device rd;
    std::mt19937 generator(rd());
    std::uniform_int_distribution<int> distribution(minVal, maxVal);
    return distribution(generator);
}

/// Reads an integer guess from standard input, handling non-numeric input safely.
/// Returns false on EOF so the program exits cleanly if input ends.
bool readGuess(int& guess) {
    while (true) {
        std::cout << "Enter your guess (" << kMinNumber << "-" << kMaxNumber << "): ";
        if (std::cin >> guess) {
            return true;
        }
        if (std::cin.eof()) {
            return false;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a whole number.\n";
    }
}

/// Prompts the user whether they want to play another round.
bool askPlayAgain() {
    std::string response;
    while (true) {
        std::cout << "Do you want to play again? (y/n): ";
        if (!(std::cin >> response)) {
            return false;
        }
        if (response == "y" || response == "Y" || response == "yes" || response == "YES") {
            return true;
        }
        if (response == "n" || response == "N" || response == "no" || response == "NO") {
            return false;
        }
        std::cout << "Please enter 'y' or 'n'.\n";
    }
}

/// Runs a single round of the number guessing game.
bool playRound() {
    const int target = generateRandomNumber(kMinNumber, kMaxNumber);
    int attempts = 0;

    std::cout << "\nI have generated a random number between "
              << kMinNumber << " and " << kMaxNumber << ".\n";

    while (true) {
        int guess = 0;
        if (!readGuess(guess)) {
            std::cout << "\nInput stream closed. Exiting game.\n";
            return false;
        }

        if (guess < kMinNumber || guess > kMaxNumber) {
            std::cout << "Please guess a number between "
                      << kMinNumber << " and " << kMaxNumber << ".\n";
            continue;
        }

        ++attempts;

        if (guess < target) {
            std::cout << "Too low! Try again.\n";
        } else if (guess > target) {
            std::cout << "Too high! Try again.\n";
        } else {
            std::cout << "Congratulations! You guessed the number " << target
                      << " in " << attempts << (attempts == 1 ? " attempt.\n" : " attempts.\n");
            return true;
        }
    }
}

}  // namespace

int main() {
    std::cout << "=== Number Guessing Game (CodSoft Task 1) ===\n";

    do {
        if (!playRound()) {
            break;
        }
    } while (askPlayAgain());

    std::cout << "Thanks for playing!\n";
    return 0;
}
