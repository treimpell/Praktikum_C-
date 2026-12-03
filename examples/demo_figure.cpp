#include <figure.hpp>
#include <cmath>

int main() {
    // Create a FunctionPlot for the function "x^2" from x = -10 to x = 10 with 100 points
    figure::FunctionPlot funcPlot("x^2", -10.0, 10.0, 100);
    funcPlot.generateData();
    funcPlot.saveToFile("function_plot_data.txt");
    funcPlot.setDashed(true); // Set the plot to be dashed
    funcPlot.saveToFile("function_plot_data_dashed.txt"); // Save the dashed plot data to a different file

    // Create a FunctionPlot using a function pointer for the function "sin(x)" from x = -10 to x = 10 with 100 points
    auto sinFunction = [](double x) { return std::sin(x); };
    figure::FunctionPlot funcPlotPtr(sinFunction, -10.0, 10.0, 100);
    funcPlotPtr.generateData();
    funcPlotPtr.saveToFile("function_plot_ptr_data.txt");

    // Create a ScatterPlot with some sample points
    std::vector<std::pair<double, double>> scatterPoints = {{1.0, 2.0}, {2.0, 3.5}, {3.0, 1.5}};
    figure::ScatterPlot scatterPlot(scatterPoints);
    scatterPlot.saveToFile("scatter_plot_data.txt");
    errlists::ErrList xValues("x", "X Values", "m", {1.0, 2.0, 3.0}, {0.1, 0.2, 0.1});
    errlists::ErrList yValues("y", "Y Values", "m", {2.0, 3.5, 1.5}, {0.2, 0.3, 0.2});
    figure::ScatterPlot scatterPlotWithErrors(xValues, yValues);
    scatterPlotWithErrors.saveToFile("scatter_plot_with_errors_data.txt");

    // Create a Figure and add the plots
    figure::Figure figure;
    figure.addFunctionPlot(funcPlot);
    figure.addFunctionPlot(funcPlotPtr);
    figure.addScatterPlot(scatterPlot);

    // Save the entire figure to a file
    figure.saveToFile("figure_data.txt");

    figure.show("figure_data.txt"); // Show the figure using matplotlib

    return 0;
}