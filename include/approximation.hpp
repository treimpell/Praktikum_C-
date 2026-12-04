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
    std::function<std::pair<double, double>(double)> splineFitTwoDimensional(const std::vector<double>& t, const std::vector<double>& x, const std::vector<double>& y, double lambda); // Returns a function of double t that gives the spline interpolation of the given data points (t, x, y) for 2D data
    std::function<std::pair<double, double>(double)> splineFitTwoDimensional(const std::vector<double>& t, const std::vector<double>& x, const std::vector<double>& y); // Returns a function of double t that gives the spline interpolation of the given data points (t, x, y) for 2D data for tr S (lambda) = 0
}