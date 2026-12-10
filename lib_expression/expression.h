#pragma once

// Copyright 2026 Danila Puzanov
#include <string>
#include "../lib_singly_linked_list/singly_linked_list.h"
#include "../lib_expression/lexem.h"
#include "../lib_matrix/vector.h"

class Expression {
    using ListLexem = SinglyLinkedList<Lexem>;
    using VectorVariables = Vector<std::pair<std::string, double>>;

    std::string _str_expr;
    ListLexem _lexems;
    ListLexem _polish_notation;
    VectorVariables _vars;

    Expression(const Expression&) = default;

 public:
    explicit Expression(const std::string& str_expr);

    double calculate(const VectorVariables& vars) const;

 private:
     ListLexem parse(const std::string& str_expr) const;
     ListLexem to_polish_notation(const ListLexem& lexems);
};
