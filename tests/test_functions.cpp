// Copyright 2026 Danila Puzanov
#include <gtest/gtest.h>
#include <cmath>
#include <stdexcept>
#include "../lib_expression/functions.h"

TEST(FunctionsTest, SinBasicValues) {
    EXPECT_NEAR(MyFunctions::sin(0), 0.0, 1e-9);
    EXPECT_NEAR(MyFunctions::sin(MyFunctions::PI / 2), 1.0, 1e-9);
    EXPECT_NEAR(MyFunctions::sin(MyFunctions::PI), 0.0, 1e-9);
    EXPECT_NEAR(MyFunctions::sin(-MyFunctions::PI / 6), -0.5, 1e-9);
}

TEST(FunctionsTest, SinLargeArguments) {
    EXPECT_NEAR(MyFunctions::sin(20), std::sin(20), 1e-9);
    EXPECT_NEAR(MyFunctions::sin(-100), std::sin(-100), 1e-9);
}

TEST(FunctionsTest, CosBasicValues) {
    EXPECT_NEAR(MyFunctions::cos(0), 1.0, 1e-9);
    EXPECT_NEAR(MyFunctions::cos(MyFunctions::PI), -1.0, 1e-9);
    EXPECT_NEAR(MyFunctions::cos(MyFunctions::PI / 3), 0.5, 1e-9);
    EXPECT_NEAR(MyFunctions::cos(MyFunctions::PI / 2), 0.0, 1e-9);
}

TEST(FunctionsTest, CosLargeArguments) {
    EXPECT_NEAR(MyFunctions::cos(20), std::cos(20), 1e-9);
    EXPECT_NEAR(MyFunctions::cos(-100), std::cos(-100), 1e-9);
}

TEST(FunctionsTest, TgValues) {
    EXPECT_NEAR(MyFunctions::tg(0), 0.0, 1e-9);
    EXPECT_NEAR(MyFunctions::tg(MyFunctions::PI / 4), 1.0, 1e-9);
    EXPECT_NEAR(MyFunctions::tg(1), std::tan(1), 1e-9);
}

TEST(FunctionsTest, TgUndefined) {
    EXPECT_THROW(MyFunctions::tg(MyFunctions::PI / 2), std::domain_error);
}

TEST(FunctionsTest, CtgValues) {
    EXPECT_NEAR(MyFunctions::ctg(MyFunctions::PI / 4), 1.0, 1e-9);
    EXPECT_NEAR(MyFunctions::ctg(MyFunctions::PI / 2), 0.0, 1e-9);
    EXPECT_NEAR(MyFunctions::ctg(1), 1.0 / std::tan(1), 1e-9);
}

TEST(FunctionsTest, CtgUndefined) {
    EXPECT_THROW(MyFunctions::ctg(0), std::domain_error);
    EXPECT_THROW(MyFunctions::ctg(MyFunctions::PI), std::domain_error);
}

TEST(FunctionsTest, Abs) {
    EXPECT_DOUBLE_EQ(MyFunctions::abs(-3.5), 3.5);
    EXPECT_DOUBLE_EQ(MyFunctions::abs(2), 2.0);
    EXPECT_DOUBLE_EQ(MyFunctions::abs(0), 0.0);
}

TEST(FunctionsTest, Factorial) {
    EXPECT_EQ(MyFunctions::factorial(0), 1);
    EXPECT_EQ(MyFunctions::factorial(1), 1);
    EXPECT_EQ(MyFunctions::factorial(5), 120);
    EXPECT_EQ(MyFunctions::factorial(10), 3628800);
}

TEST(FunctionsTest, ReduceAngle) {
    EXPECT_NEAR(MyFunctions::reduce_angle(0), 0.0, 1e-12);
    EXPECT_NEAR(MyFunctions::reduce_angle(2 * MyFunctions::PI), 0.0, 1e-9);
    EXPECT_NEAR(MyFunctions::reduce_angle(3 * MyFunctions::PI / 2),
        -MyFunctions::PI / 2, 1e-9);
    EXPECT_NEAR(MyFunctions::reduce_angle(-3 * MyFunctions::PI / 2),
        MyFunctions::PI / 2, 1e-9);
}
