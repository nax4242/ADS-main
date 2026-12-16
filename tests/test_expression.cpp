// Copyright 2026 Danila Puzanov
#include <gtest/gtest.h>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>
#include "../lib_expression/expression.h"

using VectorVariables = Vector<std::pair<std::string, double>>;

TEST(ExpressionTest, ValidExpressions) {
    EXPECT_NO_THROW(Expression("2+3"));
    EXPECT_NO_THROW(Expression("-x"));
    EXPECT_NO_THROW(Expression("(x)"));
    EXPECT_NO_THROW(Expression("2.5*(a+b)/c"));
    EXPECT_NO_THROW(Expression("cos(-x)^2"));
    EXPECT_NO_THROW(Expression("x*sin(y+7)+y*(-abs(x-17)+23)"));
}

TEST(ExpressionTest, InvalidNumbers) {
    EXPECT_THROW(Expression("3.14.3"), std::invalid_argument);
    EXPECT_THROW(Expression("3."), std::invalid_argument);
    EXPECT_THROW(Expression(".5"), std::invalid_argument);
}

TEST(ExpressionTest, InvalidNames) {
    EXPECT_THROW(Expression("Sin(x)"), std::invalid_argument);
    EXPECT_THROW(Expression("foo(x)"), std::invalid_argument);
    EXPECT_THROW(Expression("xy"), std::invalid_argument);
    EXPECT_THROW(Expression("x4"), std::invalid_argument);
    EXPECT_THROW(Expression("x_1"), std::invalid_argument);
}

TEST(ExpressionTest, InvalidSymbols) {
    EXPECT_THROW(Expression("x&y"), std::invalid_argument);
    EXPECT_THROW(Expression("x$1"), std::invalid_argument);
}

TEST(ExpressionTest, SpacesAndTabsNotAllowed) {
    EXPECT_THROW(Expression("x + y"), std::invalid_argument);
    EXPECT_THROW(Expression(" x"), std::invalid_argument);
    EXPECT_THROW(Expression("x\t+y"), std::invalid_argument);
}

TEST(ExpressionTest, InvalidOrder) {
    EXPECT_THROW(Expression(""), std::invalid_argument);
    EXPECT_THROW(Expression("x++y"), std::invalid_argument);
    EXPECT_THROW(Expression("x*+y"), std::invalid_argument);
    EXPECT_THROW(Expression("*x"), std::invalid_argument);
    EXPECT_THROW(Expression("x+"), std::invalid_argument);
    EXPECT_THROW(Expression("2x"), std::invalid_argument);
}

TEST(ExpressionTest, InvalidBrackets) {
    EXPECT_THROW(Expression("(x+1"), std::invalid_argument);
    EXPECT_THROW(Expression("x+1)"), std::invalid_argument);
    EXPECT_THROW(Expression("()"), std::invalid_argument);
    EXPECT_THROW(Expression("sin()"), std::invalid_argument);
    EXPECT_THROW(Expression(")x("), std::invalid_argument);
    EXPECT_THROW(Expression("2(3)"), std::invalid_argument);
}

TEST(ExpressionTest, ErrorMessageHasPosition) {
    try {
        Expression expr("x+y*(x^2-16*)x");
        FAIL() << "exception expected";
    } catch (const std::invalid_argument& err) {
        EXPECT_NE(std::string(err.what()).find("at 13 symbol"),
            std::string::npos);
    }
}

TEST(ExpressionTest, CalculateArithmetic) {
    VectorVariables none;

    EXPECT_DOUBLE_EQ(Expression("2+3").calculate(none), 5.0);
    EXPECT_DOUBLE_EQ(Expression("2+3*4").calculate(none), 14.0);
    EXPECT_DOUBLE_EQ(Expression("(2+3)*4").calculate(none), 20.0);
    EXPECT_DOUBLE_EQ(Expression("10/4").calculate(none), 2.5);
    EXPECT_DOUBLE_EQ(Expression("2^3").calculate(none), 8.0);
    EXPECT_DOUBLE_EQ(Expression("3.5*2").calculate(none), 7.0);
}

TEST(ExpressionTest, CalculateAssociativity) {
    VectorVariables none;

    EXPECT_DOUBLE_EQ(Expression("10-3-2").calculate(none), 5.0);
    EXPECT_DOUBLE_EQ(Expression("100/10/5").calculate(none), 2.0);
    EXPECT_DOUBLE_EQ(Expression("2^3^2").calculate(none), 512.0);
}

TEST(ExpressionTest, CalculateUnaryMinus) {
    VectorVariables none;
    VectorVariables vars = { { "x", 3.0 }, { "y", 1.0 } };

    EXPECT_DOUBLE_EQ(Expression("-5").calculate(none), -5.0);
    EXPECT_DOUBLE_EQ(Expression("-x").calculate(vars), -3.0);
    EXPECT_DOUBLE_EQ(Expression("2*-3").calculate(none), -6.0);
    EXPECT_DOUBLE_EQ(Expression("-2^2").calculate(none), -4.0);
    EXPECT_DOUBLE_EQ(Expression("2^-1").calculate(none), 0.5);
    EXPECT_DOUBLE_EQ(Expression("--3").calculate(none), 3.0);
    EXPECT_DOUBLE_EQ(Expression("x-(-y)").calculate(vars), 4.0);
}

TEST(ExpressionTest, CalculateVariables) {
    VectorVariables vars = { { "x", 1.0 }, { "y", 3.0 } };

    EXPECT_DOUBLE_EQ(Expression("x+y*2").calculate(vars), 7.0);
}

TEST(ExpressionTest, CalculateSameExpressionDifferentValues) {
    Expression expr("x*2");
    VectorVariables first = { { "x", 1.0 }, { "y", 0.0 } };
    VectorVariables second = { { "x", 5.0 }, { "y", 0.0 } };

    EXPECT_DOUBLE_EQ(expr.calculate(first), 2.0);
    EXPECT_DOUBLE_EQ(expr.calculate(second), 10.0);
}

TEST(ExpressionTest, CalculateUnknownVariable) {
    VectorVariables vars = { { "x", 1.0 }, { "y", 3.0 } };

    EXPECT_THROW(Expression("x+z").calculate(vars), std::invalid_argument);
}

TEST(ExpressionTest, CalculateFunctions) {
    VectorVariables none;
    VectorVariables vars = { { "x", 1.3 }, { "y", 0.0 } };

    EXPECT_NEAR(Expression("sin(0)").calculate(none), 0.0, 1e-9);
    EXPECT_NEAR(Expression("cos(0)").calculate(none), 1.0, 1e-9);
    EXPECT_NEAR(Expression("tg(0)").calculate(none), 0.0, 1e-9);
    EXPECT_DOUBLE_EQ(Expression("abs(-3)").calculate(none), 3.0);
    EXPECT_DOUBLE_EQ(Expression("abs(2-5)").calculate(none), 3.0);
    EXPECT_NEAR(Expression("sin(x)^2+cos(x)^2").calculate(vars), 1.0, 1e-9);
    EXPECT_NEAR(Expression("-sin(x)").calculate(vars), -std::sin(1.3), 1e-9);
    EXPECT_NEAR(Expression("2^cos(y)").calculate(vars), 2.0, 1e-9);
}

TEST(ExpressionTest, CalculateExampleFromTask) {
    VectorVariables vars = { { "x", 2.0 }, { "y", 3.0 } };

    EXPECT_NEAR(Expression("x*sin(y+7)+y*(-abs(x-17)+23)").calculate(vars),
        2 * std::sin(10) + 24, 1e-9);
}

TEST(ExpressionTest, CalculateErrors) {
    VectorVariables none;
    VectorVariables vars = { { "x", std::acos(-1.0) / 2 }, { "y", 0.0 } };

    EXPECT_THROW(Expression("1/0").calculate(none), std::domain_error);
    EXPECT_THROW(Expression("tg(x)").calculate(vars), std::domain_error);
    EXPECT_THROW(Expression("(-8)^0.5").calculate(none), std::domain_error);
    EXPECT_THROW(Expression("10^1000").calculate(none), std::domain_error);
}

TEST(ExpressionTest, ValidStructures) {
    EXPECT_NO_THROW(Expression("5"));
    EXPECT_NO_THROW(Expression("x"));
    EXPECT_NO_THROW(Expression("3.14"));
    EXPECT_NO_THROW(Expression("123456.789"));
    EXPECT_NO_THROW(Expression("A+B"));
    EXPECT_NO_THROW(Expression("((x))"));
    EXPECT_NO_THROW(Expression("(((1+2)))"));
    EXPECT_NO_THROW(Expression("1+2-3*4/5^6"));
    EXPECT_NO_THROW(Expression("2*(3)"));
    EXPECT_NO_THROW(Expression("sin(cos(x))"));
    EXPECT_NO_THROW(Expression("abs(abs(x))"));
    EXPECT_NO_THROW(Expression("(sin(x))"));
    EXPECT_NO_THROW(Expression("sin(x)*cos(x)"));
    EXPECT_NO_THROW(Expression("sin(x)^2"));
    EXPECT_NO_THROW(Expression("2^sin(x)"));
}

TEST(ExpressionTest, ValidUnaryMinus) {
    EXPECT_NO_THROW(Expression("-(x)"));
    EXPECT_NO_THROW(Expression("(-x)"));
    EXPECT_NO_THROW(Expression("-(-x)"));
    EXPECT_NO_THROW(Expression("2--3"));
    EXPECT_NO_THROW(Expression("x*-y"));
    EXPECT_NO_THROW(Expression("2^-x"));
    EXPECT_NO_THROW(Expression("-sin(x)"));
    EXPECT_NO_THROW(Expression("sin(-x)"));
    EXPECT_NO_THROW(Expression("abs(-abs(-x))"));
}

TEST(ExpressionTest, InvalidNumbersMore) {
    EXPECT_THROW(Expression("1..2"), std::invalid_argument);
    EXPECT_THROW(Expression("1.2.3"), std::invalid_argument);
    EXPECT_THROW(Expression("5.+2"), std::invalid_argument);
    EXPECT_THROW(Expression("-.5"), std::invalid_argument);
    EXPECT_THROW(Expression("2 3"), std::invalid_argument);
}

TEST(ExpressionTest, InvalidOperatorSequences) {
    EXPECT_THROW(Expression("x//y"), std::invalid_argument);
    EXPECT_THROW(Expression("x^^y"), std::invalid_argument);
    EXPECT_THROW(Expression("x*/y"), std::invalid_argument);
    EXPECT_THROW(Expression("x-*y"), std::invalid_argument);
    EXPECT_THROW(Expression("/x"), std::invalid_argument);
    EXPECT_THROW(Expression("^x"), std::invalid_argument);
    EXPECT_THROW(Expression("+x"), std::invalid_argument);
    EXPECT_THROW(Expression("x-"), std::invalid_argument);
    EXPECT_THROW(Expression("x^"), std::invalid_argument);
    EXPECT_THROW(Expression("x*-"), std::invalid_argument);
    EXPECT_THROW(Expression("-"), std::invalid_argument);
}

TEST(ExpressionTest, InvalidBracketsMore) {
    EXPECT_THROW(Expression("((x)"), std::invalid_argument);
    EXPECT_THROW(Expression("(x))"), std::invalid_argument);
    EXPECT_THROW(Expression("(x)y"), std::invalid_argument);
    EXPECT_THROW(Expression("(x)(y)"), std::invalid_argument);
    EXPECT_THROW(Expression("x(y)"), std::invalid_argument);
    EXPECT_THROW(Expression("2("), std::invalid_argument);
    EXPECT_THROW(Expression("(-)"), std::invalid_argument);
    EXPECT_THROW(Expression("sin(x"), std::invalid_argument);
    EXPECT_THROW(Expression("cos()"), std::invalid_argument);
    EXPECT_THROW(Expression("abs("), std::invalid_argument);
}

TEST(ExpressionTest, InvalidFunctions) {
    EXPECT_THROW(Expression("ln(x)"), std::invalid_argument);
    EXPECT_THROW(Expression("sinx(x)"), std::invalid_argument);
    EXPECT_THROW(Expression("SIN(x)"), std::invalid_argument);
    EXPECT_THROW(Expression("Cos(x)"), std::invalid_argument);
    EXPECT_THROW(Expression("sin x"), std::invalid_argument);
    EXPECT_THROW(Expression("sin"), std::invalid_argument);
}

TEST(ExpressionTest, InvalidNamesAndSymbols) {
    EXPECT_THROW(Expression("ab"), std::invalid_argument);
    EXPECT_THROW(Expression("x1"), std::invalid_argument);
    EXPECT_THROW(Expression("xx+1"), std::invalid_argument);
    EXPECT_THROW(Expression("x#y"), std::invalid_argument);
    EXPECT_THROW(Expression("x@1"), std::invalid_argument);
    EXPECT_THROW(Expression("[x]"), std::invalid_argument);
    EXPECT_THROW(Expression("{x}"), std::invalid_argument);
    EXPECT_THROW(Expression("x,y"), std::invalid_argument);
    EXPECT_THROW(Expression("x=1"), std::invalid_argument);
    EXPECT_THROW(Expression("x!"), std::invalid_argument);
}

TEST(ExpressionTest, ErrorMessages) {
    try {
        Expression expr("x+*y");
        FAIL() << "exception expected";
    } catch (const std::invalid_argument& err) {
        std::string msg = err.what();
        EXPECT_NE(msg.find("Input expression: x+*y"), std::string::npos);
        EXPECT_NE(msg.find("at 3 symbol"), std::string::npos);
        EXPECT_NE(msg.find("operand expected"), std::string::npos);
    }

    try {
        Expression expr("3.14.3");
        FAIL() << "exception expected";
    } catch (const std::invalid_argument& err) {
        std::string msg = err.what();
        EXPECT_NE(msg.find("at 5 symbol"), std::string::npos);
        EXPECT_NE(msg.find("decimal point"), std::string::npos);
    }

    try {
        Expression expr("(x+1");
        FAIL() << "exception expected";
    } catch (const std::invalid_argument& err) {
        std::string msg = err.what();
        EXPECT_NE(msg.find("at 5 symbol"), std::string::npos);
        EXPECT_NE(msg.find("missing ')'"), std::string::npos);
    }

    try {
        Expression expr("Sin(x)");
        FAIL() << "exception expected";
    } catch (const std::invalid_argument& err) {
        std::string msg = err.what();
        EXPECT_NE(msg.find("at 1 symbol"), std::string::npos);
        EXPECT_NE(msg.find("unknown function"), std::string::npos);
    }
}

TEST(ExpressionTest, CalculateSimpleValues) {
    VectorVariables none;
    VectorVariables vars = { { "x", 4.0 }, { "y", 2.0 } };

    EXPECT_DOUBLE_EQ(Expression("7").calculate(none), 7.0);
    EXPECT_DOUBLE_EQ(Expression("x").calculate(vars), 4.0);
    EXPECT_DOUBLE_EQ(Expression("(x)").calculate(vars), 4.0);
    EXPECT_DOUBLE_EQ(Expression("((2))").calculate(none), 2.0);
    EXPECT_DOUBLE_EQ(Expression("0*5").calculate(none), 0.0);
    EXPECT_DOUBLE_EQ(Expression("x-x").calculate(vars), 0.0);
    EXPECT_DOUBLE_EQ(Expression("1000000*1000000").calculate(none), 1e12);
}

TEST(ExpressionTest, CalculatePrecedence) {
    VectorVariables none;

    EXPECT_DOUBLE_EQ(Expression("2+3*4^2").calculate(none), 50.0);
    EXPECT_DOUBLE_EQ(Expression("2*3^2").calculate(none), 18.0);
    EXPECT_DOUBLE_EQ(Expression("(2+3)^2").calculate(none), 25.0);
    EXPECT_DOUBLE_EQ(Expression("2*(3+4)*5").calculate(none), 70.0);
    EXPECT_DOUBLE_EQ(Expression("100-10*5+2").calculate(none), 52.0);
    EXPECT_DOUBLE_EQ(Expression("8/4/2").calculate(none), 1.0);
    EXPECT_DOUBLE_EQ(Expression("2^2^3").calculate(none), 256.0);
    EXPECT_DOUBLE_EQ(Expression("1-2-3-4").calculate(none), -8.0);
    EXPECT_DOUBLE_EQ(Expression("2*3/4").calculate(none), 1.5);
    EXPECT_DOUBLE_EQ(Expression("2/4*3").calculate(none), 1.5);
}

TEST(ExpressionTest, CalculateDecimals) {
    VectorVariables none;

    EXPECT_NEAR(Expression("0.1+0.2").calculate(none), 0.3, 1e-12);
    EXPECT_DOUBLE_EQ(Expression("1.5*4").calculate(none), 6.0);
    EXPECT_DOUBLE_EQ(Expression("0.5^2").calculate(none), 0.25);
    EXPECT_NEAR(Expression("2^0.5").calculate(none), std::sqrt(2.0), 1e-12);
    EXPECT_NEAR(Expression("4^0.5").calculate(none), 2.0, 1e-12);
}

TEST(ExpressionTest, CalculateUnaryMinusMore) {
    VectorVariables vars = { { "x", 3.0 }, { "y", 1.0 } };
    VectorVariables none;

    EXPECT_DOUBLE_EQ(Expression("-x^2").calculate(vars), -9.0);
    EXPECT_DOUBLE_EQ(Expression("(-x)^2").calculate(vars), 9.0);
    EXPECT_DOUBLE_EQ(Expression("x*-y").calculate(vars), -3.0);
    EXPECT_DOUBLE_EQ(Expression("-x-y").calculate(vars), -4.0);
    EXPECT_DOUBLE_EQ(Expression("-(-x)").calculate(vars), 3.0);
    EXPECT_DOUBLE_EQ(Expression("-abs(x)").calculate(vars), -3.0);
    EXPECT_DOUBLE_EQ(Expression("-(2+3)").calculate(none), -5.0);
    EXPECT_DOUBLE_EQ(Expression("2--3").calculate(none), 5.0);
}

TEST(ExpressionTest, CalculatePowerOfNegative) {
    VectorVariables none;

    EXPECT_DOUBLE_EQ(Expression("(-2)^2").calculate(none), 4.0);
    EXPECT_DOUBLE_EQ(Expression("(-2)^3").calculate(none), -8.0);
    EXPECT_DOUBLE_EQ(Expression("0^0").calculate(none), 1.0);
}

TEST(ExpressionTest, CalculateVariablesMore) {
    VectorVariables upper = { { "A", 1.0 }, { "B", 2.0 } };
    VectorVariables four = { { "x", 4.0 } };
    VectorVariables reversed = { { "y", 3.0 }, { "x", 1.0 } };
    VectorVariables negative = { { "x", -2.0 }, { "y", 3.0 } };
    VectorVariables many = { { "x", 1.0 }, { "y", 2.0 }, { "z", 3.0 } };

    EXPECT_DOUBLE_EQ(Expression("A+B").calculate(upper), 3.0);
    EXPECT_DOUBLE_EQ(Expression("x*x").calculate(four), 16.0);
    EXPECT_DOUBLE_EQ(Expression("x-y").calculate(reversed), -2.0);
    EXPECT_DOUBLE_EQ(Expression("x*y").calculate(negative), -6.0);
    EXPECT_DOUBLE_EQ(Expression("x^2").calculate(negative), 4.0);
    EXPECT_DOUBLE_EQ(Expression("x").calculate(many), 1.0);
    EXPECT_DOUBLE_EQ(Expression("z").calculate(many), 3.0);
}

TEST(ExpressionTest, CalculateMissingVariables) {
    VectorVariables none;
    VectorVariables lower = { { "x", 1.0 } };

    EXPECT_THROW(Expression("x").calculate(none), std::invalid_argument);
    EXPECT_THROW(Expression("X").calculate(lower), std::invalid_argument);
    EXPECT_THROW(Expression("x+y").calculate(lower), std::invalid_argument);
}

TEST(ExpressionTest, CalculateFunctionsMore) {
    VectorVariables none;
    VectorVariables big = { { "x", 20.0 } };
    VectorVariables neg_big = { { "x", -100.0 } };
    VectorVariables one = { { "x", 1.0 } };
    VectorVariables minus_one = { { "x", -1.0 } };
    VectorVariables minus_seven = { { "x", -7.5 } };
    VectorVariables two = { { "x", 1.0 }, { "y", 2.0 } };
    VectorVariables half = { { "x", 0.5 } };
    VectorVariables seven = { { "x", 0.7 } };
    VectorVariables twenty = { { "x", 20.0 } };

    EXPECT_NEAR(Expression("sin(x)").calculate(big), std::sin(20), 1e-9);
    EXPECT_NEAR(Expression("cos(x)").calculate(neg_big), std::cos(-100), 1e-9);
    EXPECT_NEAR(Expression("tg(x)").calculate(one), std::tan(1), 1e-9);
    EXPECT_NEAR(Expression("ctg(x)").calculate(one), 1.0 / std::tan(1), 1e-9);
    EXPECT_DOUBLE_EQ(Expression("abs(x)").calculate(minus_seven), 7.5);
    EXPECT_DOUBLE_EQ(Expression("abs(0)").calculate(none), 0.0);
    EXPECT_DOUBLE_EQ(Expression("abs(-abs(-3))").calculate(none), 3.0);
    EXPECT_DOUBLE_EQ(Expression("abs(x-17)").calculate(twenty), 3.0);
    EXPECT_NEAR(Expression("sin(cos(0))").calculate(none), std::sin(1), 1e-9);
    EXPECT_NEAR(Expression("abs(sin(x))").calculate(minus_one), std::sin(1),
        1e-9);
    EXPECT_NEAR(Expression("sin(x+y)").calculate(two), std::sin(3), 1e-9);
    EXPECT_NEAR(Expression("sin(x)*cos(x)").calculate(half),
        std::sin(0.5) * std::cos(0.5), 1e-9);
    EXPECT_NEAR(Expression("sin(x)/cos(x)").calculate(seven), std::tan(0.7),
        1e-9);
}

TEST(ExpressionTest, CalculateMoreErrors) {
    VectorVariables none;
    VectorVariables zero = { { "x", 0.0 } };

    EXPECT_THROW(Expression("x/x").calculate(zero), std::domain_error);
    EXPECT_THROW(Expression("1/(2-2)").calculate(none), std::domain_error);
    EXPECT_THROW(Expression("ctg(0)").calculate(none), std::domain_error);
    EXPECT_THROW(Expression("ctg(x)").calculate(zero), std::domain_error);
    EXPECT_THROW(Expression("0^-1").calculate(none), std::domain_error);
}

TEST(ExpressionTest, CalculateAfterError) {
    Expression expr("1/x");
    VectorVariables zero = { { "x", 0.0 } };
    VectorVariables two = { { "x", 2.0 } };

    EXPECT_THROW(expr.calculate(zero), std::domain_error);
    EXPECT_DOUBLE_EQ(expr.calculate(two), 0.5);
}
