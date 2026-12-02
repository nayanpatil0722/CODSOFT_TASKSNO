#include <cctype>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

namespace {

enum class Operation {
    Add,
    Subtract,
    Multiply,
    Divide,
};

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

/// Reads a finite floating-point number from standard input.
/// Returns false on EOF so the program exits cleanly when input ends.
bool readNumber(const std::string& prompt, double& value) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return false;
        }

        const std::string trimmed = trim(line);
        std::istringstream iss(trimmed);
        double parsed = 0.0;
        char extra = '\0';
        if (!trimmed.empty() && (iss >> parsed) && !(iss >> extra) && std::isfinite(parsed)) {
            value = parsed;
            return true;
        }

        std::cout << "Invalid input. Please enter a valid number.\n";
    }
}

/// Reads the arithmetic operation chosen by the user (+, -, *, / or 1-4).
/// Returns false on EOF.
bool readOperation(Operation& operation) {
    std::cout << "\nChoose an operation:\n"
              << "  1. Addition (+)\n"
              << "  2. Subtraction (-)\n"
              << "  3. Multiplication (*)\n"
              << "  4. Division (/)\n";

    std::string line;
    while (true) {
        std::cout << "Enter operation (+, -, *, / or 1-4): ";
        if (!std::getline(std::cin, line)) {
            return false;
        }

        const std::string choice = trim(line);
        if (choice == "+" || choice == "1") {
            operation = Operation::Add;
            return true;
        }
        if (choice == "-" || choice == "2") {
            operation = Operation::Subtract;
            return true;
        }
        if (choice == "*" || choice == "x" || choice == "X" || choice == "3") {
            operation = Operation::Multiply;
            return true;
        }
        if (choice == "/" || choice == "4") {
            operation = Operation::Divide;
            return true;
        }

        std::cout << "Invalid operation. Please choose +, -, *, / or 1-4.\n";
    }
}

/// Returns the display symbol for a given arithmetic operation.
char operationSymbol(Operation operation) {
    switch (operation) {
        case Operation::Add:
            return '+';
        case Operation::Subtract:
            return '-';
        case Operation::Multiply:
            return '*';
        case Operation::Divide:
            return '/';
    }
    return '?';
}

/// Performs the selected arithmetic operation.
/// Returns false if division by zero is attempted.
bool calculate(double lhs, double rhs, Operation operation, double& result) {
    switch (operation) {
        case Operation::Add:
            result = lhs + rhs;
            return true;
        case Operation::Subtract:
            result = lhs - rhs;
            return true;
        case Operation::Multiply:
            result = lhs * rhs;
            return true;
        case Operation::Divide:
            if (rhs == 0.0) {
                return false;
            }
            result = lhs / rhs;
            return true;
    }
    return false;
}

/// Prompts the user whether they want to perform another calculation.
bool askContinue() {
    std::string line;
    while (true) {
        std::cout << "\nDo you want to perform another calculation? (y/n): ";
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

/// Runs one interactive calculation cycle.
/// Returns false if the input stream reaches EOF.
bool runCalculation() {
    double first = 0.0;
    double second = 0.0;
    Operation operation = Operation::Add;

    std::cout << '\n';
    if (!readNumber("Enter first number: ", first)) {
        std::cout << "\nInput stream closed. Exiting calculator.\n";
        return false;
    }
    if (!readNumber("Enter second number: ", second)) {
        std::cout << "\nInput stream closed. Exiting calculator.\n";
        return false;
    }
    if (!readOperation(operation)) {
        std::cout << "\nInput stream closed. Exiting calculator.\n";
        return false;
    }

    double result = 0.0;
    if (!calculate(first, second, operation, result)) {
        std::cout << "Error: Division by zero is not allowed.\n";
        return true;
    }

    // Avoid displaying negative zero (e.g., -0 * 5 = -0).
    if (result == 0.0) {
        result = 0.0;
    }

    std::cout << "Result: " << first << ' ' << operationSymbol(operation) << ' ' << second
              << " = " << result << '\n';
    return true;
}

}  // namespace

int main() {
    std::cout << "=== Simple Calculator (CodSoft Task 2) ===\n";

    do {
        if (!runCalculation()) {
            break;
        }
    } while (askContinue());

    std::cout << "Thanks for using the Simple Calculator!\n";
    return 0;
}
