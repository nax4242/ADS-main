// Copyright 2026 Danila Puzanov
#include  "../lib_expression/functions.h"

namespace MyFunctions {

double sin(double x) {
    double result = 0.0;

    for (size_t n = 0; n < ACCURACY; n++) {
        double term = pow(-1, n) * (pow(x, 2 * n + 1) / factorial(2 * n + 1));
        result += term;
    }

    return result;
}

double cos(double x) {
    double result = 0.0;

    for (size_t n = 0; n < ACCURACY; n++) {
        double term = pow(-1, n) * (pow(x, 2 * n) / factorial(2 * n));
        result += term;
    }

    return result;
}

double tg(double x) {
    double cos_value = cos(x);

    if (cos_value == 0) {
        throw std::domain_error("Tangent is undefined for this input.");
    }

    return sin(x) / cos_value;
}

double ctg(double x) {
    double sin_value = sin(x);

    if (sin_value == 0) {
        throw std::domain_error("Cotangent is undefined for this input.");
    }

    return cos(x) / sin_value;
}


size_t factorial(size_t n) {
    double result = 1.0;

    for (int i = 2; i <= n; ++i) {
        result *= i;
    }

    return result;
}

}  // namespace MyFunctions
