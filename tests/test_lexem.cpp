// Copyright 2026 Danila Puzanov
#include <gtest/gtest.h>
#include <cmath>
#include <stdexcept>
#include "../lib_expression/lexem.h"

TEST(ConstantLexemTest, ValidInitializationAndGetters) {
    ConstantLexem c("42.5");
    EXPECT_EQ(c.get_type(), Constant);
    EXPECT_EQ(c.get_str(), "42.5");
    EXPECT_DOUBLE_EQ(c.get_value(), 42.5);
}

TEST(ConstantLexemTest, NegativeAndScientificNotation) {
    ConstantLexem c("-1.5e2");
    EXPECT_DOUBLE_EQ(c.get_value(), -150.0);
}

TEST(ConstantLexemTest, InvalidStringThrows) {
    EXPECT_THROW(ConstantLexem("not_a_number"), std::invalid_argument);
    EXPECT_THROW(ConstantLexem("1e500"), std::out_of_range);
}

TEST(VariableLexemTest, InitializationAndGetters) {
    VariableLexem v("x_1");
    EXPECT_EQ(v.get_type(), Variable);
    EXPECT_EQ(v.get_str(), "x_1");
    EXPECT_EQ(v.get_name(), "x_1");
}

TEST(BracketLexemTest, OpenBracket) {
    OpenBrecketLexem ob;
    EXPECT_EQ(ob.get_type(), OpenBrecket);
    EXPECT_EQ(ob.get_str(), "(");
}

TEST(BracketLexemTest, ClosedBracket) {
    ClosedBrecketLexem cb;
    EXPECT_EQ(cb.get_type(), ClosedBrecket);
    EXPECT_EQ(cb.get_str(), ")");
}

TEST(FunctionLexemTest, AllValidFunctions) {
    const double test_val = 0.5;

    FunctionLexem f_sin("sin(");
    EXPECT_EQ(f_sin.get_type(), Function);
    EXPECT_EQ(f_sin.get_str(), "sin(");
    EXPECT_NE(f_sin.get_func(), nullptr);
    EXPECT_DOUBLE_EQ(f_sin.get_func()(test_val), MyFunctions::sin(test_val));

    FunctionLexem f_cos("cos(");
    EXPECT_EQ(f_cos.get_type(), Function);
    EXPECT_EQ(f_cos.get_str(), "cos(");
    EXPECT_DOUBLE_EQ(f_cos.get_func()(test_val), MyFunctions::cos(test_val));

    FunctionLexem f_tg("tg(");
    EXPECT_EQ(f_tg.get_type(), Function);
    EXPECT_EQ(f_tg.get_str(), "tg(");
    EXPECT_DOUBLE_EQ(f_tg.get_func()(test_val), MyFunctions::tg(test_val));

    FunctionLexem f_ctg("ctg(");
    EXPECT_EQ(f_ctg.get_type(), Function);
    EXPECT_EQ(f_ctg.get_str(), "ctg(");
    EXPECT_DOUBLE_EQ(f_ctg.get_func()(test_val), MyFunctions::ctg(test_val));
}

TEST(FunctionLexemTest, UnknownFunctionThrows) {
    EXPECT_THROW(FunctionLexem("tan("), std::invalid_argument);
    EXPECT_THROW(FunctionLexem("sin"), std::invalid_argument);
    EXPECT_THROW(FunctionLexem(""), std::invalid_argument);
}

TEST(OperatorLexemTest, AllValidOperators) {
    OperatorLexem op_plus("+");
    EXPECT_EQ(op_plus.get_type(), Operator);
    EXPECT_EQ(op_plus.get_str(), "+");
    EXPECT_EQ(op_plus.get_op(), '+');
    EXPECT_EQ(op_plus.get_priority(), 1);

    OperatorLexem op_minus("-");
    EXPECT_EQ(op_minus.get_type(), Operator);
    EXPECT_EQ(op_minus.get_str(), "-");
    EXPECT_EQ(op_minus.get_op(), '-');
    EXPECT_EQ(op_minus.get_priority(), 1);

    OperatorLexem op_mul("*");
    EXPECT_EQ(op_mul.get_type(), Operator);
    EXPECT_EQ(op_mul.get_str(), "*");
    EXPECT_EQ(op_mul.get_op(), '*');
    EXPECT_EQ(op_mul.get_priority(), 2);

    OperatorLexem op_div("/");
    EXPECT_EQ(op_div.get_type(), Operator);
    EXPECT_EQ(op_div.get_str(), "/");
    EXPECT_EQ(op_div.get_op(), '/');
    EXPECT_EQ(op_div.get_priority(), 2);

    OperatorLexem op_pow("^");
    EXPECT_EQ(op_pow.get_type(), Operator);
    EXPECT_EQ(op_pow.get_str(), "^");
    EXPECT_EQ(op_pow.get_op(), '^');
    EXPECT_EQ(op_pow.get_priority(), 3);
}

TEST(OperatorLexemTest, UnknownOperatorThrows) {
    EXPECT_THROW(OperatorLexem("%"), std::invalid_argument);
    EXPECT_THROW(OperatorLexem("**"), std::invalid_argument);
    EXPECT_THROW(OperatorLexem(""), std::invalid_argument);
}

TEST(UnOperatorLexemTest, ValidUnaryMinus) {
    UnOperatorLexem u_minus("-");
    EXPECT_EQ(u_minus.get_type(), UnOperator);
    EXPECT_EQ(u_minus.get_str(), "-");
    EXPECT_EQ(u_minus.get_op(), '-');
    EXPECT_EQ(u_minus.get_priority(), 3);
}

TEST(UnOperatorLexemTest, UnknownUnaryOperatorThrows) {
    EXPECT_THROW(UnOperatorLexem("+"), std::invalid_argument);
    EXPECT_THROW(UnOperatorLexem("--"), std::invalid_argument);
    EXPECT_THROW(UnOperatorLexem(""), std::invalid_argument);
}

TEST(LexemPolymorphismTest, VirtualDestructor) {
    Lexem* lex = new ConstantLexem("10");
    EXPECT_EQ(lex->get_type(), Constant);
    EXPECT_NO_THROW(delete lex);
}
