// Copyright 2026 Danila Puzanov
#include <gtest/gtest.h>
#include <stdexcept>
#include "../lib_expression/lexem.h"

TEST(LexemTest, Constant) {
    ConstantLexem lex("3.14");
    EXPECT_EQ(lex.get_type(), Constant);
    EXPECT_EQ(lex.get_str(), "3.14");
    EXPECT_DOUBLE_EQ(lex.get_value(), 3.14);
}

TEST(LexemTest, ConstantInvalid) {
    EXPECT_THROW(ConstantLexem lex("abc"), std::invalid_argument);
}

TEST(LexemTest, Variable) {
    VariableLexem lex("x");
    EXPECT_EQ(lex.get_type(), Variable);
    EXPECT_EQ(lex.get_str(), "x");
    EXPECT_EQ(lex.get_name(), "x");
}

TEST(LexemTest, Brackets) {
    OpenBrecketLexem open;
    ClosedBrecketLexem closed;
    EXPECT_EQ(open.get_type(), OpenBrecket);
    EXPECT_EQ(open.get_str(), "(");
    EXPECT_EQ(closed.get_type(), ClosedBrecket);
    EXPECT_EQ(closed.get_str(), ")");
}

TEST(LexemTest, Functions) {
    FunctionLexem f_sin("sin(");
    FunctionLexem f_cos("cos(");
    FunctionLexem f_tg("tg(");
    FunctionLexem f_ctg("ctg(");
    FunctionLexem f_abs("abs(");

    EXPECT_EQ(f_sin.get_type(), Function);
    EXPECT_EQ(f_sin.get_str(), "sin(");
    EXPECT_TRUE(f_sin.get_func() == &MyFunctions::sin);
    EXPECT_TRUE(f_cos.get_func() == &MyFunctions::cos);
    EXPECT_TRUE(f_tg.get_func() == &MyFunctions::tg);
    EXPECT_TRUE(f_ctg.get_func() == &MyFunctions::ctg);
    EXPECT_TRUE(f_abs.get_func() == &MyFunctions::abs);
}

TEST(LexemTest, FunctionUnknown) {
    EXPECT_THROW(FunctionLexem lex("foo("), std::invalid_argument);
    EXPECT_THROW(FunctionLexem lex("Sin("), std::invalid_argument);
}

TEST(LexemTest, OperatorsAndPriorities) {
    OperatorLexem plus("+");
    OperatorLexem minus("-");
    OperatorLexem mul("*");
    OperatorLexem div("/");
    OperatorLexem pow("^");

    EXPECT_EQ(plus.get_type(), Operator);
    EXPECT_EQ(plus.get_op(), '+');
    EXPECT_EQ(plus.get_priority(), 1);
    EXPECT_EQ(minus.get_op(), '-');
    EXPECT_EQ(minus.get_priority(), 1);
    EXPECT_EQ(mul.get_op(), '*');
    EXPECT_EQ(mul.get_priority(), 2);
    EXPECT_EQ(div.get_op(), '/');
    EXPECT_EQ(div.get_priority(), 2);
    EXPECT_EQ(pow.get_op(), '^');
    EXPECT_EQ(pow.get_priority(), 3);
}

TEST(LexemTest, OperatorUnknown) {
    EXPECT_THROW(OperatorLexem lex("%"), std::invalid_argument);
}

TEST(LexemTest, UnaryOperator) {
    UnOperatorLexem lex("-");
    EXPECT_EQ(lex.get_type(), UnOperator);
    EXPECT_EQ(lex.get_op(), '-');
    EXPECT_EQ(lex.get_priority(), 3);
}

TEST(LexemTest, UnaryOperatorUnknown) {
    EXPECT_THROW(UnOperatorLexem lex("+"), std::invalid_argument);
}
