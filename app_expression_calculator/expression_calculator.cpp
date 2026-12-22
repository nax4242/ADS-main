// Copyright 2026 Danila Puzanov
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include "../lib_expression/expression.h"

using VectorVariables = Vector<std::pair<std::string, double>>;
using ExpressionPtr = std::unique_ptr<Expression>;

void print_state(const ExpressionPtr& expr, const VectorVariables& vars) {
    std::cout << "\nCurrent expression:\n";

    if (!expr) {
        std::cout << "not set\n";
        return;
    }

    std::cout << expr->get_str() << "\n\nVariables and values:\n";

    Vector<std::string> names = expr->get_variable_names();
    if (names.is_empty()) {
        std::cout << "no variables\n";
        return;
    }

    bool first = true;
    for (const auto& name : names) {
        if (!first) {
            std::cout << ", ";
        }
        first = false;

        std::cout << name << " = ";

        bool found = false;
        for (const auto& var : vars) {
            if (var.first == name) {
                std::cout << var.second;
                found = true;
                break;
            }
        }
        if (!found) {
            std::cout << "?";
        }
    }
    std::cout << "\n";
}

void create_expression(ExpressionPtr& expr, VectorVariables& vars) {
    std::cout << "Enter expression: ";

    std::string str;
    std::getline(std::cin, str);

    try {
        expr = std::make_unique<Expression>(str);
        vars = VectorVariables();
    } catch (const std::exception& e) {
        std::cout << e.what() << "\n";
    }
}

void set_variables(const ExpressionPtr& expr, VectorVariables& vars) {
    if (!expr) {
        std::cout << "Set an expression first\n";
        return;
    }

    Vector<std::string> names = expr->get_variable_names();
    if (names.is_empty()) {
        std::cout << "The expression has no variables\n";
        return;
    }

    VectorVariables new_vars;

    for (const auto& name : names) {
        double value = 0.0;
        bool correct = false;

        while (!correct) {
            std::cout << name << " = ";

            std::string line;
            if (!std::getline(std::cin, line)) {
                return;
            }

            try {
                size_t pos = 0;
                value = std::stod(line, &pos);
                correct = (pos == line.size());
            } catch (const std::exception&) {
                correct = false;
            }

            if (!correct) {
                std::cout << "Error: enter a number\n";
            }
        }

        new_vars.push_back(std::make_pair(name, value));
    }

    vars = new_vars;
}

void calculate_expression(const ExpressionPtr& expr,
    const VectorVariables& vars) {
    if (!expr) {
        std::cout << "Set an expression first\n";
        return;
    }

    try {
        std::cout << "Result: " << expr->calculate(vars) << "\n";
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}

int main() {
    std::cout.precision(10);

    ExpressionPtr expr;
    VectorVariables vars;
    std::string line;

    while (true) {
        print_state(expr, vars);

        std::cout << "\nMenu:\n"
            << "1. Create new expression\n"
            << "2. Set variables\n"
            << "3. Calculate expression value\n"
            << "0. Exit\n\n"
            << "Your choice: ";

        if (!std::getline(std::cin, line)) {
            break;
        }

        char choice = (line.size() == 1) ? line[0] : ' ';

        system("cls");

        switch (choice) {
        case '1':
            create_expression(expr, vars);
            break;
        case '2':
            set_variables(expr, vars);
            break;
        case '3':
            calculate_expression(expr, vars);
            break;
        case '0':
            return 0;
        default:
            std::cout << "Invalid menu item\n";
            break;
        }
    }

    return 0;
}
