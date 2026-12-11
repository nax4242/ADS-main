#pragma once

// Copyright 2026 Danila Puzanov
#include <cmath>
#include <stdexcept>

namespace MyFunctions {

    constexpr size_t ACCURACY = 50;
    constexpr double PI = 3.14159265358979323846;
    constexpr double EPS = 1e-9;

    double reduce_angle(double x);


    double sin(double x);

    double cos(double x);

    double tg(double x);

    double ctg(double x);

    double abs(double x);


    size_t factorial(size_t n);

}  // namespace MyFunctions
