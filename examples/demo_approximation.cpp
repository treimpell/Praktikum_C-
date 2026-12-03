#include <string>
#include <vector>
#include <unordered_map>
#include <approximation.hpp>
#include <figure.hpp>
#include <errlists.hpp>
#include <regression.hpp>
#include <iostream>
#include <cmath>

int main() {
    std::vector<double> t = {0.0, 1.0, 2.0, 3.0};
    std::vector<double> z = {1.0, 2.0, 0.0, 3.0};

    errlists::ErrList t_errList = errlists::ErrList("t", "t", "1", t, std::vector<double>(t.size(), 0.0));
    errlists::ErrList z_errList = errlists::ErrList("z", "z", "1", z, std::vector<double>(z.size(), 0.0));

    figure::ScatterPlot scatterPlot(t_errList, z_errList);
    // regression::Regression reg(t_errList, z_errList);
    // reg.fit();
    // reg.createFigure().show("regression_plot_data.txt"); // Show the regression plot using matplotlib

    auto splineFunction = approximation::splineFitOneDimensional(t, z, 1e-1);

    // Test the spline function at some points
    for (double x = 0.0; x <= 3.0; x += 0.5) {
        double y = splineFunction(x);
        std::cout << "spline(" << x << ") = " << y << std::endl;
    }

    figure::FunctionPlot funcPlot(splineFunction, 0.0, 3.0, 100);
    figure::Figure figure;
    figure.addFunctionPlot(funcPlot);
    figure.addScatterPlot(scatterPlot);
    figure.show("spline_plot_data.txt"); // Show the spline plot using matplotlib


    return 0;
}