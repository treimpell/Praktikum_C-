#pragma once

#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <errlists.hpp>
#include <functional>

namespace figure {
    class FunctionPlot {
        public:
            FunctionPlot() = default; // Default constructor
            FunctionPlot(const std::string& function, double xMin, double xMax, size_t numPoints); // Constructor to initialize the FunctionPlot with a function, x range, and number of points
            FunctionPlot(const std::function<double(double)>& functionPtr, double xMin, double xMax, size_t numPoints); // Constructor to initialize the FunctionPlot with a function pointer, x range, and number of points
            void generateData(); // Function to generate data points for the function plot
            void saveToFile(const std::string& filename) const; // Function to save the generated data points to a file
            void saveToFile(std::ofstream& outFile) const; // Function to save the generated data points to a provided output file stream
            void setDashed(bool dashed); // Function to set the plot style to dashed or solid
            void setName(const std::string& name); // Function to set the name of the function plot
            std::string getName() const; // Function to get the name of the function plot
        private:
            std::string function; // The mathematical function to plot
            std::function<double(double)> functionPtr; // A pointer to the mathematical function to plot
            double xMin; // Minimum x value for the plot
            double xMax; // Maximum x value for the plot
            size_t numPoints; // Number of data points to generate
            std::vector<std::pair<double, double>> dataPoints; // Vector to store the generated data points (x, y)
            bool isDashed; // Flag to indicate if the plot should be dashed
            std::string name; // Name of the function plot
    };
    class ScatterPlot {
        public:
            ScatterPlot() = default; // Default constructor
            ScatterPlot(const std::vector<std::pair<double, double>>& points); // Constructor to initialize the ScatterPlot with a set of points
            ScatterPlot(const errlists::ErrList& xValues, const errlists::ErrList& yValues); // Constructor to initialize the ScatterPlot with x and y ErrLists
            void saveToFile(const std::string& filename) const; // Function to save the scatter plot points and error bars to a file
            void saveToFile(std::ofstream& outFile) const; // Function to save the scatter plot points and error bars to a provided output file stream
            void setName(const std::string& name); // Function to set the name of the scatter plot
            std::string getName() const; // Function to get the name of the scatter plot
        private:
            std::vector<std::pair<double, double>> points; // Vector to store the scatter plot points (x, y)
            std::vector<std::pair<double, double>> errorBars; // Vector to store the error bars for each point (xError, yError)
            std::string name; // Name of the scatter plot
    };
    
    class CurvePlot2D {
        public:
            CurvePlot2D() = default; // Default constructor
            CurvePlot2D(const std::function<std::pair<double, double>(double)>& function, double tMin, double tMax, size_t numPoints); // Constructor to initialize the 2D curve plot with a function
            void generateData(const std::function<std::pair<double, double>(double)>& function, double tMin, double tMax, size_t numPoints); // Function to generate data points for the 2D curve plot
            void saveToFile(const std::string& filename) const; // Function to save the 2D curve plot points to a file
            void saveToFile(std::ofstream& outFile) const; // Function to save the 2D curve plot points to a provided output file stream
            void setName(const std::string& name); // Function to set the name of the 2D curve plot
            std::string getName() const; // Function to get the name of the 2D curve plot
        private:
            std::vector<std::pair<double, double>> points; // Vector to store the 2D curve plot points (x, y)
            std::string name; // Name of the 2D curve plot

    };

    class Figure {
        public:
            Figure() = default; // Default constructor
            Figure(const std::string& name); // Constructor to initialize the Figure with a name
            std::string getName() const; // Function to get the name of the figure
            void setName(const std::string& name); // Function to set the name of the figure
            void addFunctionPlot(const FunctionPlot& plot); // Function to add a FunctionPlot to the figure
            void addScatterPlot(const ScatterPlot& plot); // Function to add a ScatterPlot to the figure
            void addCurvePlot(const CurvePlot2D& plot); // Function to add a CurvePlot2D to the figure
            void setXLabel(const std::string& label); // Function to set the label for the x-axis
            void setYLabel(const std::string& label); // Function to set the label for the y-axis
            std::string getXLabel() const; // Function to get the label for the x-axis
            std::string getYLabel() const; // Function to get the label for the y-axis
            std::vector<FunctionPlot> getFunctionPlots() const; // Function to get all FunctionPlots in the figure
            std::vector<ScatterPlot> getScatterPlots() const; // Function to get all
            void saveToFile(const std::string& filename) const; // Function to save the entire figure (all plots) to a file
            void show(const std::string& filename) const; // Should start the python script to display the figure using matplotlib from the file saved by saveToFile
            void savePlot(const std::string& filename) const; // Function to save the current plot to a file as an image 
        private:
            std::vector<FunctionPlot> functionPlots; // Vector to store all FunctionPlots in the figure
            std::vector<ScatterPlot> scatterPlots; // Vector to store all ScatterPlots in the figure
            std::vector<CurvePlot2D> curvePlots; // Vector to store all CurvePlots in the figure
            std::string name; // Name of the figure
            std::string xLabel; // Label for the x-axis
            std::string yLabel; // Label for the y-axis
    };
}

