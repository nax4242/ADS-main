// Copyright 2026 Danila Puzanov
#include <string>
#include <utility>
#include "../lib_expression/lexem.h"

Lexem::Lexem(std::string str, TypeLexem type) :
    _str(std::move(str)), _type(type) {
}


ConstantLexem::ConstantLexem(std::string v) :
    Lexem(v, Constant), _value(std::stod(v)) {
}


VariableLexem::VariableLexem(const std::string& n) :
    Lexem(n, Variable), _name(n) {
}


OpenBrecketLexem::OpenBrecketLexem() :
    Lexem("(", OpenBrecket) {
}


ClosedBrecketLexem::ClosedBrecketLexem() :
    Lexem(")", ClosedBrecket) {
}


FunctionLexem::FunctionLexem(std::string name) : Lexem(name, Function) {
    if (name == "sin(") {
        _func = &MyFunctions::sin;
    } else if (name == "cos(") {
        _func = &MyFunctions::cos;
    } else if (name == "tg(") {
        _func = &MyFunctions::tg;
    } else if (name == "ctg(") {
        _func = &MyFunctions::ctg;
    } else if (name == "abs(") {
        _func = &MyFunctions::abs;
    } else {
        throw std::invalid_argument("Unknown function: " + name);
    }
}


OperatorLexem::OperatorLexem(std::string op) : Lexem(op, Operator) {
    if (op == "+") {
        _op = '+';
        _priority = 1;
    } else if (op == "-") {
        _op = '-';
        _priority = 1;
    } else if (op == "*") {
        _op = '*';
        _priority = 2;
    } else if (op == "/") {
        _op = '/';
        _priority = 2;
    } else if (op == "^") {
        _op = '^';
        _priority = 3;
    } else {
        throw std::invalid_argument("Unknown operator: " + op);
    }
}


UnOperatorLexem::UnOperatorLexem(std::string op) : Lexem(op, UnOperator) {
    if (op != "-") {
        throw std::invalid_argument("Unknown unary operator: " + op);
    }
}
