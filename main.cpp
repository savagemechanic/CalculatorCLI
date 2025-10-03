#include <iostream>
#include <sstream>
#include <string>
#include <iomanip>

// ---------------- Calculator ----------------
class Calculator {
public:
    double add(double a, double b) { return a + b; }
    double subtract(double a, double b) { return a - b; }
    double multiply(double a, double b) { return a * b; }
    double divide(double a, double b) {
        if (b == 0) {
            throw std::runtime_error("Division by zero!");
        }
        return a / b;
    }
};

// ---------------- Beautifier ----------------
class Beautifier {
public:
    static void banner(const std::string &title) {
        std::string border(title.size() + 6, '*');
        std::cout << "\n" << border << "\n"
                  << "** " << title << " **\n"
                  << border << "\n\n";
    }

    static void line() {
        std::cout << std::string(40, '-') << "\n";
    }
};

// ---------------- Interactive Mode ----------------
class InteractiveMode {
    Calculator calc;
    bool running = false;

public:
    void toggle() {
        running = !running;
        if (running) {
            Beautifier::banner("Interactive Calculator Mode");
            loop();
        } else {
            std::cout << "Exiting interactive mode.\n";
        }
    }

private:
    void loop() {
        std::string cmd;
        while (running) {
            std::cout << "Enter operation (add/sub/mul/div/quit): ";
            std::getline(std::cin, cmd);
            if (cmd == "quit") {
                running = false;
                break;
            }

            double a, b;
            std::cout << "Enter two numbers: ";
            std::cin >> a >> b;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            try {
                if (cmd == "add")
                    std::cout << "Result: " << calc.add(a, b) << "\n";
                else if (cmd == "sub")
                    std::cout << "Result: " << calc.subtract(a, b) << "\n";
                else if (cmd == "mul")
                    std::cout << "Result: " << calc.multiply(a, b) << "\n";
                else if (cmd == "div")
                    std::cout << "Result: " << calc.divide(a, b) << "\n";
                else
                    std::cout << "Unknown operation.\n";
            } catch (std::exception &e) {
                std::cout << "Error: " << e.what() << "\n";
            }

            Beautifier::line();
        }
    }
};

// ---------------- CLI ----------------
class CLI {
    Calculator calc;
    InteractiveMode interactive;

public:
    void run() {
        Beautifier::banner("CLI Calculator");
        std::string input;
        while (true) {
            std::cout << "cli> ";
            if (!std::getline(std::cin, input)) break;

            if (input == "exit" || input == "quit") {
                std::cout << "Goodbye!\n";
                break;
            } else if (input == "interactive") {
                interactive.toggle();
                continue;
            }

            std::istringstream iss(input);
            std::string cmd;
            double a, b;
            iss >> cmd >> a >> b;

            try {
                if (cmd == "add")
                    std::cout << "Result: " << calc.add(a, b) << "\n";
                else if (cmd == "subtract")
                    std::cout << "Result: " << calc.subtract(a, b) << "\n";
                else if (cmd == "multiply")
                    std::cout << "Result: " << calc.multiply(a, b) << "\n";
                else if (cmd == "divide")
                    std::cout << "Result: " << calc.divide(a, b) << "\n";
                else
                    std::cout << "Unknown command.\n";
            } catch (std::exception &e) {
                std::cout << "Error: " << e.what() << "\n";
            }

            Beautifier::line();
        }
    }
};

// ---------------- main ----------------
int main() {
    CLI cli;
    cli.run();
    return 0;
}
