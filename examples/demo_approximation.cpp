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
    // figure.show("spline_plot_data.txt"); // Show the spline plot using matplotlib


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

    t = approximation::calculateT2D(x, y); // Calculate the t values for the 2D data points

    figure::Figure figure2D;

    errlists::ErrList x_errList = errlists::ErrList("x", "x", "1", x, std::vector<double>(x.size(), 0.0));
    errlists::ErrList y_errList = errlists::ErrList("y", "y", "1", y, std::vector<double>(y.size(), 0.0));
    figure::ScatterPlot scatterPlot2D(x_errList, y_errList);
    auto splineFunction2D = approximation::splineFitTwoDimensional(x, y, 1); // Using a lambda value of 0.1 for smoothing
    auto splineFunction2DNoLambda = approximation::splineFitTwoDimensional(x, y); // Using no lambda value for smoothing
    double tMax = t.back();

    figure::CurvePlot2D funcPlot2D(splineFunction2D, 0.0, tMax, 1000);
    figure::CurvePlot2D funcPlot2DNoLambda(splineFunction2DNoLambda, 0.0, tMax, 1000);
    figure2D.addCurvePlot(funcPlot2DNoLambda);
    figure2D.addCurvePlot(funcPlot2D);
    figure2D.addScatterPlot(scatterPlot2D);
    // figure2D.show("spline_plot_2D_data.txt"); // Show the 2D spline plot using matplotlib


    std::vector<double> x2 = {
    3.401, 0.444, 4.380, 1.841, 1.142, 5.713, 2.285, 2.794, 5.078, 0.635,
    3.809, 1.333, 4.825, 2.031, 0.889, 5.459, 2.476, 3.047, 5.967, 0.000,
    3.555, 0.571, 4.507, 1.968, 1.269, 5.840, 2.348, 2.921, 5.205, 0.762,
    3.936, 1.460, 4.951, 2.158, 1.016, 5.586, 2.603, 3.174, 6.094, 0.127,
    3.682, 0.698, 4.634, 2.094, 1.396, 5.903, 2.412, 2.984, 5.269, 0.825,
    4.063, 1.523, 5.015, 2.221, 1.079, 5.650, 2.667, 3.238, 6.157, 0.190,
    3.428, 0.508, 4.444, 1.904, 1.206, 5.777, 3.890, 2.857, 5.142, 0.317, // 3.890 ist der Ausreißer
    3.873, 1.411, 4.888, 2.102, 0.952, 5.523, 2.540, 3.111, 6.030, 0.064,
    3.619, 0.651, 4.571, 2.044, 1.342, 5.849, 2.359, 2.933, 5.211, 0.771,
    4.126, 1.587, 5.082, 2.233, 1.082, 5.655, 2.730, 3.301, 6.221, 0.254
};

std::vector<double> y2 = {
    -0.101,  0.395, -0.402,  0.732,  0.741, -0.151,  0.490,  0.191, -0.261,  0.498,
    -0.279,  0.725, -0.323,  0.612,  0.581, -0.203,  0.379,  0.061, -0.062,  0.015,
    -0.192,  0.435, -0.443,  0.672,  0.709, -0.119,  0.472,  0.138, -0.228,  0.551,
    -0.341,  0.722, -0.297,  0.548,  0.649, -0.181,  0.287, -0.011, -0.029,  0.112,
    -0.392,  0.518, -0.471,  0.589,  0.738, -0.112,  0.438,  0.072, -0.242,  0.575,
    -0.428,  0.731, -0.312,  0.512,  0.679, -0.169,  0.241, -0.024, -0.022,  0.155,
    -0.122,  0.411, -0.419,  0.699,  0.728, -0.132,  0.450,  0.152, -0.269,  0.261, // 0.450 y-Wert für den Ausreißer
    -0.311,  0.718, -0.311,  0.591,  0.618, -0.199,  0.344,  0.005, -0.048,  0.049,
    -0.229,  0.505, -0.459,  0.609,  0.719, -0.115,  0.461,  0.129, -0.221,  0.559,
    -0.449,  0.739, -0.259,  0.509,  0.671, -0.165,  0.242, -0.075, -0.003,  0.201
};

    std::vector<std::pair<double, double>> ordered_points = approximation::getPointOrderGreedy2D(x2, y2);
    std::vector<double> ordered_x, ordered_y;
    for (const auto& point : ordered_points) {
        ordered_x.push_back(point.first);
        ordered_y.push_back(point.second);
    }

    // approximation::plotSplineFit2D(x2, y2, 1.0, "spline_plot_2D_data_2.txt"); // Show the 2D spline plot using matplotlib
    // approximation::plotSplineFit2D(x2, y2, "spline_plot_2D_data_3.txt"); // Show the 2D spline plot using matplotlib with default lambda
    approximation::plotSplineFit2D(ordered_x, ordered_y, "spline_plot_2D_data_4.txt"); // Show the 2D spline plot using matplotlib 
    approximation::plotSplineFit2D(ordered_x, ordered_y, 1e-1, "spline_plot_2D_data_5.txt"); // Show the 2D spline plot using matplotlib with lambda = 1.0

    return 0;
}