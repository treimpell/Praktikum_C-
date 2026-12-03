#include <string>
#include <vector>
#include <errlists.hpp>
#include <iostream>

int main() {
    std::vector<double> values = {1.0, 2.0, 3.0};
    std::vector<double> errors = {0.1, 0.2, 0.3};

    errlists::ErrList errList("myErrList", "My Error List", "m", values, errors);

    std::cout << "ErrList: " << errList << std::endl;

    // Change the unit of the ErrList
    errList.changeUnit(units::Unit("cm"));
    std::cout << "ErrList after changing unit to cm: " << errList << std::endl;

    return 0;
}