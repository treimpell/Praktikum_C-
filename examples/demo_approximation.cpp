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
    std::vector<double> t = {
    0.0, 0.25, 0.5, 0.75, 1.0, 
    1.25, 1.5, 1.75, 2.0, 2.25, 
    2.5, 2.75, 3.0, 3.25, 3.5
    };

    std::vector<double> z = {
        0.02,  0.68,  0.89,  0.61,  0.12, 
    -0.34, -0.55, -0.48, -0.19,  0.11, 
        0.28,  0.22,  0.07, -0.09, -0.14
    };

    errlists::ErrList t_errList = errlists::ErrList("t", "t", "1", t, std::vector<double>(t.size(), 0.0));
    errlists::ErrList z_errList = errlists::ErrList("z", "z", "1", z, std::vector<double>(z.size(), 0.0));

    figure::ScatterPlot scatterPlot(t_errList, z_errList);
    // regression::Regression reg(t_errList, z_errList);
    // reg.fit();
    // reg.createFigure().show("regression_plot_data.txt"); // Show the regression plot using matplotlib

    auto splineFunction = approximation::splineFitOneDimensional(t, z, 1); // Using a lambda value of 0.1 for smoothing
    auto splineFunctionNoLambda = approximation::splineFitOneDimensional(t, z); // Using no lambda value for smoothing

    figure::FunctionPlot funcPlot(splineFunction, 0.0, 3.5, 1000);
    figure::Figure figure;
    figure::FunctionPlot funcPlotNoLambda(splineFunctionNoLambda, 0.0, 3.5, 1000);
    figure.addFunctionPlot(funcPlotNoLambda);
    figure.addFunctionPlot(funcPlot);
    figure.addScatterPlot(scatterPlot);
    figure.show("spline_plot_data.txt"); // Show the spline plot using matplotlib


    // Now, let's test the two-dimensional spline fitting
    std::vector<double> x = {
        0.0, 0.25, 0.5, 0.75, 1.0, 
        1.25, 1.5, 1.75, 2.0, 2.25, 
        2.5, 2.75, 3.0, 3.25, 3.5
    };
    std::vector<double> y = {
        0.0, 0.5, 0.7, 0.9, 1.0, 
        0.9, 0.7, 0.5, 0.3, 0.1, 
        -0.1, -0.3, -0.5, -0.7, -0.9
    };

    figure::Figure figure2D;

    errlists::ErrList x_errList = errlists::ErrList("x", "x", "1", x, std::vector<double>(x.size(), 0.0));
    errlists::ErrList y_errList = errlists::ErrList("y", "y", "1", y, std::vector<double>(y.size(), 0.0));
    figure::ScatterPlot scatterPlot2D(x_errList, y_errList);
    auto splineFunction2D = approximation::splineFitTwoDimensional(t, x, y, 1); // Using a lambda value of 0.1 for smoothing
    auto splineFunction2DNoLambda = approximation::splineFitTwoDimensional(t, x, y); // Using no lambda value for smoothing

    figure::CurvePlot2D funcPlot2D(splineFunction2D, 0.0, 3.5, 1000);
    figure::CurvePlot2D funcPlot2DNoLambda(splineFunction2DNoLambda, 0.0, 3.5, 1000);
    figure2D.addCurvePlot(funcPlot2DNoLambda);
    figure2D.addCurvePlot(funcPlot2D);
    figure2D.addScatterPlot(scatterPlot2D);
    figure2D.show("spline_plot_2D_data.txt"); // Show the 2D spline plot using matplotlib


    return 0;
}