#include <regression.hpp>

int main() {
    // Create x and y values with errors
    errlists::ErrList xValues("x", "X Values", "1", {1.0, 2.0, 3.0}, {0.0, 0.0, 0.0});
    errlists::ErrList yValues("y", "Y Values", "1", {2.0, 4.1, 6.2}, {0.2, 0.1, 0.2});

    // Create a Regression object
    regression::Regression reg(xValues, yValues);

    // Fit the regression line
    reg.fit();

    // Print the slope and intercept
    std::cout << "Slope: " << reg.getSlope().getValues()[0] << " ± " << reg.getSlope().getErrors()[0] << std::endl;
    std::cout << "Intercept: " << reg.getIntercept().getValues()[0] << " ± " << reg.getIntercept().getErrors()[0] << std::endl;

    // Predict a value
    double xToPredict = 4.0;
    double predictedY = reg.predict(xToPredict);
    std::cout << "Predicted Y for X = " << xToPredict << ": " << predictedY << std::endl;

    // Optionally plot the data and regression line
    reg.plot("regression_plot.png");

    return 0;
}