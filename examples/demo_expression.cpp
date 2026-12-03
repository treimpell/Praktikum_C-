#include <iostream>
#include "expression.hpp"
#include <cmath>

int main() {
    const expression::Vars vars = {{"x", 1.0}, {"y", 2.0}, {"z", 3.0}};

    struct Case { std::string text; double expected; };
    const Case cases[] = {
        {"3 *x + 2 * y - z/ 3e-1", -3.0},
        {"5.0e+2", 500.0},
        {"2^3^2", 512.0},
        {"-2^2", -4.0},
        {"2^-3", 0.125},
        {"2*(x+1)", 4.0},
        {"(x+y)*(y+z)", 15.0},
        {"sin(x) + cos(y) - tan(z)", std::sin(1.0) + std::cos(2.0) - std::tan(3.0)},
        {"sqrt(x^2 + y^2 + z^2)", std::sqrt(1.0*1.0 + 2.0*2.0 + 3.0*3.0)},
        {"log(x) + exp(y) - abs(z)", std::log(1.0) + std::exp(2.0) - std::abs(3.0)},
        {"x * (y + z) / (x - y)", 1.0 * (2.0 + 3.0) / (1.0 - 2.0)},
        {"x * y * z", 1.0 * 2.0 * 3.0},
        {"x / y / z", 1.0 / 2.0 / 3.0},
        {"x + y + z", 1.0 + 2.0 + 3.0},
        {"x - y - z", 1.0 - 2.0 - 3.0}
    };

    for (const auto& c : cases) {
        try {
            expression::Expression e(c.text);
            double r = e.evaluate(vars);
            std::cout << c.text << " = " << r
                      << (r == c.expected ? "   ok\n" : "   WRONG, expected " + std::to_string(c.expected) + "\n");
        } catch (const std::exception& ex) {
            std::cout << c.text << " -> error: " << ex.what() << "\n";
        }
    }
    // Now testing the derivative functionality
    std::cout << "\nTesting derivatives:\n";
    const struct DerivCase { std::string expr; std::string var; std::string expected; } derivCases[] = {
        {"x^2 + 3*x + 2", "x", "2*x + 3"},
        {"sin(x) + cos(y)", "x", "cos(x)"},
        {"sin(x) + cos(y)", "y", "-sin(y)"},
        {"x*y + y^2", "x", "y"},
        {"x*y + y^2", "y", "x + 2*y"},
        {"exp(x) * log(y)", "x", "exp(x) * log(y)"},
        {"exp(x) * log(y)", "y", "exp(x) / y"},
        {"x^y", "x", "y * x^(y - 1)"},
        {"x^y", "y", "x^y * log(x)"},
    };
    for (const auto& dc : derivCases) {
        try {
            expression::Expression e(dc.expr);
            auto deriv = e.makeTree()->derivative(dc.var);
            std::cout << "d/d" << dc.var << " of " << dc.expr << " = ";
            deriv->print(0);
            std::cout << "\n";
        } catch (const std::exception& ex) {
            std::cout << "Error computing derivative of " << dc.expr << ": " << ex.what() << "\n";
        }
    }
}