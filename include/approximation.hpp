#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <errlists.hpp>
#include <functional>

namespace approximation {
    std::function<double(double)> splineFitOneDimensional(const std::vector<double>& t, std::vector<double>& z, double lambda); // Returns a function of double t that gives the spline interpolation of the given data points (t, z)
}