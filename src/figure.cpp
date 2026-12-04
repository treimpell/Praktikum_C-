#include <figure.hpp>
#include <expression.hpp>
#include <iostream>
#include <unordered_map>

namespace figure {
    FunctionPlot::FunctionPlot(const std::string& function, double xMin, double xMax, size_t numPoints)
        : function(function), xMin(xMin), xMax(xMax), numPoints(numPoints), isDashed(false) {
            std::function<double(double)> funcPtr = [this](double x) {
                expression::Expression expr(this->function);
                return expr.evaluate({{"x", x}});
            };
            functionPtr = funcPtr;
            generateData();
        }

    FunctionPlot::FunctionPlot(const std::function<double(double)>& functionPtr, double xMin, double xMax, size_t numPoints)
        : function(""), functionPtr(functionPtr), xMin(xMin), xMax(xMax), numPoints(numPoints), isDashed(false) {
            generateData();
        }

    void FunctionPlot::generateData() {
        dataPoints.clear();
        double step = (xMax - xMin) / (numPoints - 1);
        for (size_t i = 0; i < numPoints; i++) {
            double x = xMin + i * step;
            double y = functionPtr(x);
            
            dataPoints.emplace_back(x, y);
        }
    }

    void FunctionPlot::saveToFile(const std::string& filename) const {
        std::string trueFilename = filename;
        std::ofstream outFile(trueFilename);
        if (!outFile) {
            std::cerr << "Error opening file: " << trueFilename << std::endl;
            return;
        }
        if (isDashed) {
            outFile << "dashed,";
        } 
        outFile << "function_plot,name:" << name;

        outFile << "\n";

        for (const auto& point : dataPoints) {
            outFile << point.first << " 0 " << point.second << " 0 \n";
        }
    }

    void FunctionPlot::saveToFile(std::ofstream& outFile) const {
        if (isDashed) {
            outFile << "dashed,";
        } 
        outFile << "function_plot,name:" << name;

        outFile << "\n";

        for (const auto& point : dataPoints) {
            outFile << point.first << " 0 " << point.second << " 0 \n";
        }
        outFile << "---\n"; // Add a newline after the data
    }

    void FunctionPlot::setDashed(bool dashed) {
        isDashed = dashed;
    }

    void FunctionPlot::setName(const std::string& name) {
        this->name = name;
    }

    std::string FunctionPlot::getName() const {
        return name;
    }

    CurvePlot2D::CurvePlot2D(const std::function<std::pair<double, double>(double)>& function, double tMin, double tMax, size_t numPoints)
        : points({}) {
        generateData(function, tMin, tMax, numPoints);
    }

    void CurvePlot2D::generateData(const std::function<std::pair<double, double>(double)>& function, double tMin, double tMax, size_t numPoints) {
        points.clear();
        double step = (tMax - tMin) / (numPoints - 1);
        for (size_t i = 0; i < numPoints; i++) {
            double t = tMin + i * step;
            std::pair<double, double> curvePoint = function(t);
            points.emplace_back(curvePoint.first, curvePoint.second);
        }
    }

    void CurvePlot2D::saveToFile(const std::string& filename) const {
        std::string trueFilename = filename;
        std::ofstream outFile(trueFilename);
        if (!outFile) {
            std::cerr << "Error opening file: " << trueFilename << std::endl;
            return;
        }
        outFile << "curve_plot,name:" << name;

        outFile << "\n"; // Add a newline after the header

        for (const auto& point : points) {
            outFile << point.first << " 0 " << point.second << " 0 \n";
        }
        outFile << "---\n"; // Add a newline after the data
    }

    void CurvePlot2D::saveToFile(std::ofstream& outFile) const {
        outFile << "curve_plot,name:" << name;

        outFile << "\n"; // Add a newline after the header

        for (const auto& point : points) {
            outFile << point.first << " 0 " << point.second << " 0 \n";
        }
        outFile << "---\n"; // Add a newline after the data
    }

    ScatterPlot::ScatterPlot(const std::vector<std::pair<double, double>>& points)
        : points(points), errorBars({}) {
        for (const auto& point : points) {
            errorBars.emplace_back(0.0, 0.0); // Default error bars to zero
        }
    }

    ScatterPlot::ScatterPlot(const errlists::ErrList& xValues, const errlists::ErrList& yValues)
        : points({}), errorBars({}) {
        if (xValues.getValues().size() != yValues.getValues().size()) {
            throw std::invalid_argument("xValues and yValues must have the same size.");
        }
        for (size_t i = 0; i < xValues.getValues().size(); ++i) {
            points.emplace_back(xValues.getValues()[i], yValues.getValues()[i]);
            errorBars.emplace_back(xValues.getErrors()[i], yValues.getErrors()[i]);
        }
    }
    
    void ScatterPlot::saveToFile(const std::string& filename) const {
        std::string trueFilename = filename;
        std::ofstream outFile(trueFilename);
        if (!outFile) {
            std::cerr << "Error opening file: " << trueFilename << std::endl;
            return;
        }
        outFile << "scatter_plot,name:" << name;

        outFile << "\n"; // Add a newline after the header

        for (size_t i = 0; i < points.size(); i++) {
            outFile << points[i].first << " " << errorBars[i].first << " "
                    << points[i].second << " " << errorBars[i].second << "\n";
        }
    }

    void ScatterPlot::saveToFile(std::ofstream& outFile) const {
        outFile << "scatter_plot,name:" << name;

        outFile << "\n"; // Add a newline after the header

        for (size_t i = 0; i < points.size(); i++) {
            outFile << points[i].first << " " << errorBars[i].first << " "
                    << points[i].second << " " << errorBars[i].second << "\n";
        }
        outFile << "---\n"; // Add a newline after the data
    }

    void ScatterPlot::setName(const std::string& name) {
        this->name = name;
    }

    std::string ScatterPlot::getName() const {
        return name;
    }



    Figure::Figure(const std::string& name) : name(name), xLabel(""), yLabel("") {}

    void Figure::setName(const std::string& name) {
        this->name = name;
    }

    std::string Figure::getName() const {
        return name;
    }

    void Figure::addFunctionPlot(const FunctionPlot& plot) {
        functionPlots.push_back(plot);
    }

    void Figure::addScatterPlot(const ScatterPlot& plot) {
        scatterPlots.push_back(plot);
    }

    void Figure::addCurvePlot(const CurvePlot2D& plot) {
        curvePlots.push_back(plot);
    }

    void Figure::saveToFile(const std::string& filename) const {
        std::string trueFilename = filename;
        std::ofstream outFile(trueFilename);
        if (!outFile) {
            std::cerr << "Error opening file: " << trueFilename << std::endl;
            return;
        }
        std::string metadata = "Figure: " + name + ",XLabel: " + xLabel + ",YLabel: " + yLabel + "\n";

        outFile << metadata;

        for (const auto& plot : functionPlots) {
            plot.saveToFile(outFile);
        }
        for (const auto& plot : scatterPlots) {
            plot.saveToFile(outFile);
        }
        for (const auto& plot : curvePlots) {
            plot.saveToFile(outFile);
        }
    }

    void Figure::show(const std::string& filename) const {
        // Save the figure to a file
        saveToFile(filename);

        // Call the Python script to display the figure using matplotlib
        std::string command = "python3 plotting.py " + filename;
        int result = std::system(command.c_str());
        if (result != 0) {
            std::cerr << "Error executing Python script to display the figure." << std::endl;
        }
    }

    void Figure::savePlot(const std::string& filename) const {
        // Save the figure to a file
        saveToFile(filename);

        // Call the Python script to display the figure using matplotlib
        std::string command = "python3 plotting.py " + filename + " --save";
        std::cout << "Executing command: " << command << std::endl; // Debugging line
        int result = std::system(command.c_str());
        if (result != 0) {
            std::cerr << "Error executing Python script to display the figure." << std::endl;
        }
    }

    std::vector<FunctionPlot> Figure::getFunctionPlots() const {
        return functionPlots;
    }

    std::vector<ScatterPlot> Figure::getScatterPlots() const {
        return scatterPlots;
    }

    void Figure::setXLabel(const std::string& label) {
        xLabel = label;
    }

    void Figure::setYLabel(const std::string& label) {
        yLabel = label;
    }

    std::string Figure::getXLabel() const {
        return xLabel;
    }

    std::string Figure::getYLabel() const {
        return yLabel;
    }
}