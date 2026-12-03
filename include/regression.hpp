#pragma once

#include <string>
#include <vector>
#include <errlists.hpp>
#include <cmath>
#include <figure.hpp>

namespace regression {
    class Regression {
    public:
        Regression() = default; // Default constructor
        Regression(const errlists::ErrList& xValues, const errlists::ErrList& yValues); // Constructor to initialize the Regression with x and y values
        void fit(); // Function to perform linear regression on the provided x and y values
        double predict(double x) const; // Function to predict the y value for a given x using the fitted regression line
        errlists::ErrList getSlope() const; // Function to get the slope of the fitted regression line
        errlists::ErrList getIntercept() const; // Function to get the intercept of the fitted regression line
        void print() const;
        void plot(std::string filename) const; // Function to plot the data points and the fitted regression line using matplotlib
        figure::Figure createFigure() const; // Function to create a Figure object containing the data points and the fitted regression line
    private:
        errlists::ErrList xValues; // Vector to store the x values of the data points
        errlists::ErrList yValues; // Vector to store the y values of the data points
        errlists::ErrList slope; // Slope of the fitted regression line
        errlists::ErrList intercept; // Intercept of the fitted regression line
    };
}