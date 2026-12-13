// Copyright 2026 Danila Puzanov
#include <cmath>
#include <memory>
#include <stdexcept>
#include <string>
#include "../lib_expression/expression.h"
#include "../lib_stack_on_list/stack_on_list.h"

bool Expression::is_digit(char c) const {
    return c >= '0' && c <= '9';
}

bool Expression::is_letter(char c) const {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool Expression::ends_operand(TypeLexem type) const {
    return type == Constant || type == Variable || type == ClosedBrecket;
}

void Expression::throw_error(const std::string& expr, size_t pos,
    const std::string& msg) const {
    std::string prefix = "Input expression: ";
    throw std::invalid_argument(
        prefix + expr + "\n" + std::string(prefix.size() + pos - 1, ' ') +
        "^\nError in function 'Expression::parse()' at " +
        std::to_string(pos) + " symbol: " + msg);
}

void Expression::check_order(const std::string& expr, size_t pos,
    TypeLexem prev, TypeLexem next) const {
    if (ends_operand(prev)) {
        if (next != Operator && next != ClosedBrecket) {
            throw_error(expr, pos, "operator or ')' expected here");
        }
    } else {
        if (next == Operator || next == ClosedBrecket) {
            throw_error(expr, pos, "operand expected here "
                "(number, variable, '(', function or unary minus)");
        }
    }
}


int Expression::get_priority(const std::shared_ptr<Lexem>& lex) const {
    if (lex->get_type() == Operator) {
        return std::static_pointer_cast<OperatorLexem>(lex)->get_priority();
    }
    if (lex->get_type() == UnOperator) {
        return std::static_pointer_cast<UnOperatorLexem>(lex)->get_priority();
    }
    return 0;
}

Expression::Expression(const std::string& str_expr) : _str_expr(str_expr),
_lexems(parse(str_expr)), _polish_notation(to_polish_notation(_lexems)) {
}


auto Expression::parse(const std::string& str_expr) const -> ListLexem {
    ListLexem result;
    TypeLexem prev = BOS;
    int brackets = 0;
    size_t i = 0;
    const size_t n = str_expr.size();

    while (i < n) {
        char c = str_expr[i];
        size_t start = i;
        std::shared_ptr<Lexem> lex;

        if (is_digit(c)) {
            bool has_dot = false;
            while (i < n && (is_digit(str_expr[i]) || str_expr[i] == '.')) {
                if (str_expr[i] == '.') {
                    if (has_dot) {
                        throw_error(str_expr, i + 1,
                            "more than one decimal point in number");
                    }
                    has_dot = true;
                }
                i++;
            }
            if (str_expr[i - 1] == '.') {
                throw_error(str_expr, i, "digit expected after decimal point");
            }
            lex = std::make_shared<ConstantLexem>(
                str_expr.substr(start, i - start));
        } else if (is_letter(c)) {
            while (i < n && is_letter(str_expr[i])) {
                i++;
            }
            std::string word = str_expr.substr(start, i - start);

            if (i < n && str_expr[i] == '(') {
                i++;
                if (word != "sin" && word != "cos" && word != "tg" &&
                    word != "ctg" && word != "abs") {
                    throw_error(str_expr, start + 1,
                        "unknown function '" + word + "'");
                }
                lex = std::make_shared<FunctionLexem>(word + "(");
            } else {
                if (word.size() != 1) {
                    throw_error(str_expr, start + 1, "invalid name '" + word +
                        "': variable must be one letter");
                }
                lex = std::make_shared<VariableLexem>(word);
            }
        } else {
            i++;
            if (c == '(') {
                lex = std::make_shared<OpenBrecketLexem>();
            } else if (c == ')') {
                lex = std::make_shared<ClosedBrecketLexem>();
            } else if (c == '+' || c == '*' || c == '/' || c == '^') {
                lex = std::make_shared<OperatorLexem>(std::string(1, c));
            } else if (c == '-') {
                if (ends_operand(prev)) {
                    lex = std::make_shared<OperatorLexem>("-");
                } else {
                    lex = std::make_shared<UnOperatorLexem>("-");
                }
            } else {
                throw_error(str_expr, start + 1,
                    std::string("invalid symbol '") + c + "'");
            }
        }

        TypeLexem type = lex->get_type();
        if (type == OpenBrecket || type == Function) {
            brackets++;
        } else if (type == ClosedBrecket) {
            if (brackets == 0) {
                throw_error(str_expr, start + 1, "unexpected ')'");
            }
            brackets--;
        }

        check_order(str_expr, start + 1, prev, type);
        result.push_back(lex);
        prev = type;
    }

    if (!ends_operand(prev)) {
        throw_error(str_expr, n + 1, "unexpected end of expression");
    }
    if (brackets > 0) {
        throw_error(str_expr, n + 1, "missing ')'");
    }

    return result;
}


auto Expression::to_polish_notation(const ListLexem& lexems) -> ListLexem {
    ListLexem result;
    TStackOnList<std::shared_ptr<Lexem>> stack(lexems.size());

    for (const auto& lex : lexems) {
        switch (lex->get_type()) {
        case Constant:
        case Variable:
            result.push_back(lex);
            break;
        case OpenBrecket:
        case Function:
        case UnOperator:
            stack.push(lex);
            break;
        case ClosedBrecket: {
            while (stack.top()->get_type() != OpenBrecket &&
                stack.top()->get_type() != Function) {
                result.push_back(stack.pop());
            }
            std::shared_ptr<Lexem> open = stack.pop();
            if (open->get_type() == Function) {
                result.push_back(open);
            }
            break;
        }
        case Operator: {
            int priority = get_priority(lex);
            bool left_assoc =
                std::static_pointer_cast<OperatorLexem>(lex)->get_op() !=
                '^';

            while (!stack.is_empty()) {
                int top_priority = get_priority(stack.top());
                if (top_priority > priority ||
                    (top_priority == priority && left_assoc)) {
                    result.push_back(stack.pop());
                } else {
                    break;
                }
            }
            stack.push(lex);
            break;
        }
        default:
            break;
        }
    }

    while (!stack.is_empty()) {
        result.push_back(stack.pop());
    }

    return result;
}


double Expression::calculate(const VectorVariables& vars) const {
    TStackOnList<double> stack(_polish_notation.size());

    for (const auto& lex : _polish_notation) {
        switch (lex->get_type()) {
        case Constant:
            stack.push(std::static_pointer_cast<ConstantLexem>(lex)
                ->get_value());
            break;
        case Variable: {
            std::string name =
                std::static_pointer_cast<VariableLexem>(lex)->get_name();
            bool found = false;

            for (const auto& var : vars) {
                if (var.first == name) {
                    stack.push(var.second);
                    found = true;
                    break;
                }
            }
            if (!found) {
                throw std::invalid_argument(
                    "Variable '" + name + "' has no value");
            }
            break;
        }
        case Function: {
            double arg = stack.pop();
            stack.push(
                std::static_pointer_cast<FunctionLexem>(lex)->get_func()(
                    arg));
            break;
        }
        case UnOperator:
            stack.push(-stack.pop());
            break;
        case Operator: {
            double right = stack.pop();
            double left = stack.pop();
            char op =
                std::static_pointer_cast<OperatorLexem>(lex)->get_op();

            switch (op) {
            case '+':
                stack.push(left + right);
                break;
            case '-':
                stack.push(left - right);
                break;
            case '*':
                stack.push(left * right);
                break;
            case '/':
                if (right == 0) {
                    throw std::domain_error("Division by zero");
                }
                stack.push(left / right);
                break;
            case '^': {
                double result = std::pow(left, right);
                if (std::isnan(result) || std::isinf(result)) {
                    throw std::domain_error("Invalid power operation");
                }
                stack.push(result);
                break;
            }
            default:
                break;
            }
            break;
        }
        default:
            break;
        }
    }

    double result = stack.pop();
    if (!std::isfinite(result)) {
        throw std::domain_error("Result is not a finite number");
    }

    return result;
}


const std::string& Expression::get_str() const noexcept {
    return _str_expr;
}


Vector<std::string> Expression::get_variable_names() const {
    Vector<std::string> names;

    for (const auto& lex : _lexems) {
        if (lex->get_type() != Variable) {
            continue;
        }

        std::string name =
            std::static_pointer_cast<VariableLexem>(lex)->get_name();
        bool exists = false;

        for (const auto& added : names) {
            if (added == name) {
                exists = true;
                break;
            }
        }
        if (!exists) {
            names.push_back(name);
        }
    }

    return names;
}
