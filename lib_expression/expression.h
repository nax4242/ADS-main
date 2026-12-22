#pragma once

// Copyright 2026 Danila Puzanov
#include <memory>
#include <string>
#include "../lib_singly_linked_list/singly_linked_list.h"
#include "../lib_expression/lexem.h"
#include "../lib_matrix/vector.h"

class Expression {
    using ListLexem = SinglyLinkedList<std::shared_ptr<Lexem>>;
    using VectorVariables = Vector<std::pair<std::string, double>>;

    std::string _str_expr;
    ListLexem _lexems;
    ListLexem _polish_notation;
    VectorVariables _vars;

    Expression(const Expression&) = default;

 public:
    explicit Expression(const std::string& str_expr);

    double calculate(const VectorVariables& vars) const;

    const std::string& get_str() const noexcept;
    Vector<std::string> get_variable_names() const;

 private:
    ListLexem parse(const std::string& str_expr) const;
    ListLexem to_polish_notation(const ListLexem& lexems);

    int get_priority(const std::shared_ptr<Lexem>& lex) const;

    bool is_digit(char c) const;
    bool is_letter(char c) const;
    bool ends_operand(TypeLexem type) const;
    void throw_error(const std::string& expr, size_t pos,
        const std::string& msg) const;
    void check_order(const std::string& expr, size_t pos,
        TypeLexem prev, TypeLexem next) const;
};
