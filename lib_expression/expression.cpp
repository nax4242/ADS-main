// Copyright 2026 Danila Puzanov
#include <string>
#include "../lib_expression/expression.h"

Expression::Expression(const std::string& str_expr) : _str_expr(str_expr),
_lexems(parse(str_expr)), _polish_notation(to_polish_notation(_lexems)) {}


auto Expression::parse(const std::string& str_expr) const -> ListLexem {
    TypeLexem cur_lexem = BOS;
    std::string cur_str;

    for (char sym : str_expr) {
    }
}
