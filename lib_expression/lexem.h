#pragma once

// Copyright 2026 Danila Puzanov
#include <string>
#include <stdexcept>
#include "../lib_expression/functions.h"


enum TypeLexem { Constant, Variable, OpenBrecket, ClosedBrecket, Function,
                 Operator, UnOperator, BOS, EOS };


class Lexem {
    std::string _str;
    TypeLexem _type;

 public:
    Lexem(const Lexem&) = delete;
    Lexem& operator=(const Lexem&) = delete;

    virtual ~Lexem() = default;

    inline TypeLexem get_type() const noexcept;
    inline std::string get_str() const noexcept;

 protected:
    explicit Lexem(std::string str, TypeLexem type);
};

inline TypeLexem Lexem::get_type() const noexcept {
    return _type;
}

inline std::string Lexem::get_str() const noexcept {
    return _str;
}


class ConstantLexem : public Lexem {
    double _value;

 public:
    ConstantLexem(const ConstantLexem&) = delete;
    ConstantLexem& operator=(const ConstantLexem&) = delete;

    explicit ConstantLexem(std::string v);

    inline double get_value() const noexcept;
};

inline double ConstantLexem::get_value() const noexcept {
    return _value;
}


class VariableLexem : public Lexem {
    std::string _name;

 public:
    VariableLexem(const VariableLexem&) = delete;
    VariableLexem& operator=(const VariableLexem&) = delete;

    explicit VariableLexem(const std::string& n);

    inline std::string get_name() const noexcept;
};

inline std::string VariableLexem::get_name() const noexcept {
    return _name;
}


class OpenBrecketLexem : public Lexem {
 public:
    OpenBrecketLexem(const OpenBrecketLexem&) = delete;
    OpenBrecketLexem& operator=(const OpenBrecketLexem&) = delete;

    OpenBrecketLexem();
};


class ClosedBrecketLexem : public Lexem {
 public:
    ClosedBrecketLexem(const ClosedBrecketLexem&) = delete;
    ClosedBrecketLexem& operator=(const ClosedBrecketLexem&) = delete;

    ClosedBrecketLexem();
};


class FunctionLexem : public Lexem {
    double (*_func)(double);
    const size_t _priority = 3;

 public:
    using MathFunc = double (*)(double);

    FunctionLexem(const FunctionLexem&) = delete;
    FunctionLexem& operator=(const FunctionLexem&) = delete;

    explicit FunctionLexem(std::string name);

    inline inline MathFunc get_func() const noexcept;
};

inline FunctionLexem::MathFunc FunctionLexem::get_func() const noexcept {
    return _func;
}


class OperatorLexem : public Lexem {
    char _op;
    int _priority;

 public:
    OperatorLexem(const OperatorLexem&) = delete;
    OperatorLexem& operator=(const OperatorLexem&) = delete;

    explicit OperatorLexem(std::string op);

    inline char get_op() const noexcept;
    inline int get_priority() const noexcept;
};

inline char OperatorLexem::get_op() const noexcept {
    return _op;
}

inline int OperatorLexem::get_priority() const noexcept {
    return _priority;
}


class UnOperatorLexem : public Lexem {
    const int _priority = 3;

 public:
    UnOperatorLexem(const UnOperatorLexem&) = delete;
    UnOperatorLexem& operator=(const UnOperatorLexem&) = delete;

    explicit UnOperatorLexem(std::string op);

    inline char get_op() const noexcept;
    inline int get_priority() const noexcept;
};

inline char UnOperatorLexem::get_op() const noexcept {
    return '-';
}

inline int UnOperatorLexem::get_priority() const noexcept {
    return _priority;
}
