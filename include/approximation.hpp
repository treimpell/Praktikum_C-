#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <errlists.hpp>
#include <functional>
#include <utility>

namespace approximation {
    std::function<double(double)> splineFitOneDimensional(const std::vector<double>& t, const std::vector<double>& z, double lambda); // Returns a function of double t that gives the spline interpolation of the given data points (t, z)
    std::function<double(double)> splineFitOneDimensional(const std::vector<double>& t, const std::vector<double>& z); // Returns a function of double t that gives the spline interpolation of the given data points (t, z) for tr S (lambda) = 0
    std::vector<double> calculateT2D(const std::vector<double>& x, const std::vector<double>& y); // Returns a vector of t values for the given 2D data points (x, y)
    std::function<std::pair<double, double>(double)> splineFitTwoDimensional(const std::vector<double>& t, const std::vector<double>& x, const std::vector<double>& y, double lambda); // Returns a function of double t that gives the spline interpolation of the given data points (t, x, y) for 2D data
    std::function<std::pair<double, double>(double)> splineFitTwoDimensional(const std::vector<double>& t, const std::vector<double>& x, const std::vector<double>& y); // Returns a function of double t that gives the spline interpolation of the given data points (t, x, y) for 2D data for tr S (lambda) = 0
    std::function<std::pair<double, double>(double)> splineFitTwoDimensional(const std::vector<double>& x, const std::vector<double>& y, double lambda); // Returns a function of double t that gives the spline interpolation of the given data points (x, y) for 2D data
    std::function<std::pair<double, double>(double)> splineFitTwoDimensional(const std::vector<double>& x, const std::vector<double>& y); // Returns a function of double t that gives the spline interpolation of the given data points (x, y) for 2
    void plotSplineFit2D(const std::vector<double>& x, const std::vector<double>& y, double lambda, const std::string& filename); // Plots the spline interpolation of the given 2D data points (x, y) with the specified lambda and saves it to a file
    void plotSplineFit2D(const std::vector<double>& x, const std::vector<double>& y, const std::string& filename); // Plots the spline interpolation of the given 2D data points (x, y) with the default lambda and saves it to a file
    std::vector<std::pair<double, double>> getPointOrderGreedy2D(const std::vector<double>& x, const std::vector<double>& y); // Returns a vector of points (x, y) ordered in a greedy manner to minimize the distance between consecutive points
}