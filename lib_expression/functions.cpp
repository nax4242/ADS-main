// Copyright 2026 Danila Puzanov
#include  "../lib_expression/functions.h"

namespace MyFunctions {

    double reduce_angle(double x) {
        x = std::fmod(x, 2 * PI);

        if (x > PI) {
            x -= 2 * PI;
        } else if (x < -PI) {
            x += 2 * PI;
        }

        return x;
    }

    double sin(double x) {
        x = reduce_angle(x);
        double result = 0.0;

        for (size_t n = 0; n < ACCURACY; n++) {
            double term = pow(-1, n) * (pow(x, 2 * n + 1) / factorial(2 * n + 1));
            result += term;
        }

        return result;
    }

    double cos(double x) {
        x = reduce_angle(x);
        double result = 0.0;

        for (size_t n = 0; n < ACCURACY; n++) {
            double term = pow(-1, n) * (pow(x, 2 * n) / factorial(2 * n));
            result += term;
        }

        return result;
    }

    double tg(double x) {
        double cos_value = cos(x);

        if (std::fabs(cos_value) < EPS) {
            throw std::domain_error("Tangent is undefined for this input.");
        }

        return sin(x) / cos_value;
    }

    double ctg(double x) {
        double sin_value = sin(x);

        if (std::fabs(sin_value) < EPS) {
            throw std::domain_error("Cotangent is undefined for this input.");
        }

        return cos(x) / sin_value;
    }


    double abs(double x) {
        return x < 0 ? -x : x;
    }


    size_t factorial(size_t n) {
        double result = 1.0;

        for (int i = 2; i <= n; ++i) {
            result *= i;
        }

        return result;
    }

}  // namespace MyFunctions
