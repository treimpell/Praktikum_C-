#include <regression.hpp>
#include <figure.hpp>
#include <algorithm>

namespace regression {
    Regression::Regression(const errlists::ErrList& xValues, const errlists::ErrList& yValues)
        : xValues(xValues), yValues(yValues) {
            slope = errlists::ErrList("slope", "Slope", "1", {0.0}, {0.0});
            intercept = errlists::ErrList("intercept", "Intercept", "1", {0.0}, {0.0});
        }

    void Regression::fit() {
        std::vector<double> x = xValues.getValues();
        std::vector<double> y = yValues.getValues();
        size_t n = x.size();
        std::vector<double> errorsX = xValues.getErrors();
        std::vector<double> errorsY = yValues.getErrors();

        // Check if errorsY is empty or contains zeros, and if so, do regression without weighting
        bool useWeights = true;
        for (double error : errorsY) {
            if (error == 0.0) {
                useWeights = false;
                break;
            }
        }

        if (!useWeights) {
            double sumX = 0.0, sumY = 0.0, sumXY = 0.0, sumXX = 0.0;
            for (size_t i = 0; i < n; i++) {
                sumX += x[i];
                sumY += y[i];
                sumXY += x[i] * y[i];
                sumXX += x[i] * x[i];
            }
            double slope_local = (n * sumXY - sumX * sumY) / (n * sumXX - sumX * sumX);
            double intercept_local = (sumY - slope_local * sumX) / n;

            // Calculate errors using standard formulas
            double slopeError = std::sqrt(n / (n * sumXX - sumX * sumX));
            double interceptError = std::sqrt(sumXX / (n * sumXX - sumX * sumX));
            slope = errlists::ErrList("slope", "Slope", "1", {slope_local}, {slopeError});
            intercept = errlists::ErrList("intercept", "Intercept", "1", {intercept_local}, {interceptError});
            return;
        } 
        double x_bar = 0.0, y_bar = 0.0, xy_bar = 0.0, xx_bar = 0.0;
        double denom = 0.0;
        for (size_t i = 0; i < n; i++) {
            x_bar += x[i] / (errorsY[i] * errorsY[i]);
            y_bar += y[i] / (errorsY[i] * errorsY[i]);
            xy_bar += x[i] * y[i] / (errorsY[i] * errorsY[i]);
            xx_bar += x[i] * x[i] / (errorsY[i] * errorsY[i]);
            denom += 1.0 / (errorsY[i] * errorsY[i]);
        }
        x_bar /= denom;
        y_bar /= denom;
        xy_bar /= denom;
        xx_bar /= denom;
        

        double slope_local = (xy_bar - x_bar * y_bar) / (xx_bar - x_bar * x_bar);
        double intercept_local = y_bar - slope_local * x_bar;

        double slopeError = std::sqrt(1.0 / (denom * (xx_bar - x_bar * x_bar)));
        double interceptError = std::sqrt(xx_bar / (denom * (xx_bar - x_bar * x_bar)));
        slope = errlists::ErrList("slope", "Slope", "1", {slope_local}, {slopeError});
        intercept = errlists::ErrList("intercept", "Intercept", "1", {intercept_local}, {interceptError});
        
    }

    double Regression::predict(double x) const {
        return slope.getValues()[0] * x + intercept.getValues()[0];
    }

    errlists::ErrList Regression::getSlope() const {
        return slope;
    }

    errlists::ErrList Regression::getIntercept() const {
        return intercept;
    }

    void Regression::print() const {
        std::cout << "Slope: " << slope.getValues()[0] << " ± " << slope.getErrors()[0] << ", Intercept: " << intercept.getValues()[0] << " ± " << intercept.getErrors()[0] << std::endl;
    }

    void Regression::plot(std::string filename) const {
        figure::Figure fig;
        // First, the data points
        figure::ScatterPlot scatterPlot(xValues, yValues);
        fig.addScatterPlot(scatterPlot);
        // Now, the regression line
        std::vector<double> xData = xValues.getValues();
        if (xData.empty()) {
            std::cerr << "Error: No data available for plotting." << std::endl;
            return;
        }

        double xMin = *std::min_element(xData.begin(), xData.end());
        double xMax = *std::max_element(xData.begin(), xData.end());
        std::string function = std::to_string(slope.getValues()[0]) + " * x + " + std::to_string(intercept.getValues()[0]);
        figure::FunctionPlot functionPlot(function, xMin, xMax, 100);
        functionPlot.generateData();
        fig.addFunctionPlot(functionPlot);
        // Now the error lines dashed
        std::string upperFunction = std::to_string(slope.getValues()[0] + slope.getErrors()[0]) + " * x + " + std::to_string(intercept.getValues()[0] - intercept.getErrors()[0]);
        figure::FunctionPlot upperFunctionPlot(upperFunction, xMin, xMax, 100);
        upperFunctionPlot.generateData();
        upperFunctionPlot.setDashed(true);
        fig.addFunctionPlot(upperFunctionPlot);
        std::string lowerFunction = std::to_string(slope.getValues()[0] - slope.getErrors()[0]) + " * x + " + std::to_string(intercept.getValues()[0] + intercept.getErrors()[0]);
        figure::FunctionPlot lowerFunctionPlot(lowerFunction, xMin, xMax, 100);
        lowerFunctionPlot.generateData();
        lowerFunctionPlot.setDashed(true);
        fig.addFunctionPlot(lowerFunctionPlot);
        // Save the figure to a file and show it
        fig.saveToFile(filename);
        fig.show(filename);
    }

    figure::Figure Regression::createFigure() const {
        figure::Figure fig;
        // First, the data points
        figure::ScatterPlot scatterPlot(xValues, yValues);
        scatterPlot.setName("data " + xValues.getLabel() + " - " + yValues.getLabel());
        fig.addScatterPlot(scatterPlot);
        // Now, the regression line
        std::vector<double> xData = xValues.getValues();
        if (xData.empty()) {
            std::cerr << "Error: No data available for plotting." << std::endl;
            return fig;
        }
        std::string xLabel = xValues.getLabel();
        std::string yLabel = yValues.getLabel();

        double xMin = *std::min_element(xData.begin(), xData.end());
        double xMax = *std::max_element(xData.begin(), xData.end());
        std::string function = std::to_string(slope.getValues()[0]) + " * x + " + std::to_string(intercept.getValues()[0]);
        figure::FunctionPlot functionPlot(function, xMin, xMax, 100);
        functionPlot.generateData();
        functionPlot.setName("fit " + xLabel + " - " + yLabel);
        fig.addFunctionPlot(functionPlot);
        // Now the error lines dashed
        std::string upperFunction = std::to_string(slope.getValues()[0] + slope.getErrors()[0]) + " * x + " + std::to_string(intercept.getValues()[0] - intercept.getErrors()[0]);
        figure::FunctionPlot upperFunctionPlot(upperFunction, xMin, xMax, 100);
        upperFunctionPlot.generateData();
        upperFunctionPlot.setDashed(true);
        upperFunctionPlot.setName("fit " + xLabel + " - " + yLabel + " (upper error)");
        fig.addFunctionPlot(upperFunctionPlot);
        std::string lowerFunction = std::to_string(slope.getValues()[0] - slope.getErrors()[0]) + " * x + " + std::to_string(intercept.getValues()[0] + intercept.getErrors()[0]);
        figure::FunctionPlot lowerFunctionPlot(lowerFunction, xMin, xMax, 100);
        lowerFunctionPlot.generateData();
        lowerFunctionPlot.setDashed(true);
        lowerFunctionPlot.setName("fit " + xLabel + " - " + yLabel + " (lower error)");
        fig.addFunctionPlot(lowerFunctionPlot);

        return fig;
    }
}