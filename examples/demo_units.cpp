#include <units.hpp>
#include <iostream>

int main() {
    // Test the default constructor
    units::Unit defaultUnit;
    std::cout << "Default Unit: " << defaultUnit << std::endl;

    // Test the string constructor
    units::Unit stringUnit("ug m^2 / ms^2");
    std::cout << "String Unit: " << stringUnit << std::endl;

    // Test the array constructor
    std::array<int, 7> exponents = {1, 0, -2, 0, 0, 0, 0}; // Represents kg m^2 / s^2
    // The prefix of mass is in relation to g, not kg, so it is adjusted by 3*exponent.
    int prefixExponents = -3; // Represents milli (10^-3)
    units::Unit arrayUnit(exponents, prefixExponents);
    std::cout << "Array Unit: " << arrayUnit << std::endl;

    // Now combine the units using multiplication and division and powers
    units::Unit combinedUnit = stringUnit * arrayUnit;
    std::cout << "Combined Unit (Multiplication): " << combinedUnit << std::endl;
    units::Unit dividedUnit = stringUnit / arrayUnit;
    std::cout << "Combined Unit (Division): " << dividedUnit << std::endl;
    units::Unit poweredUnit = stringUnit.pow(2);
    std::cout << "Powered Unit (Squared): " << poweredUnit << std::endl;

    // Test simplification and equality
    units::Unit unit1("mT");
    units::Unit unit2("kg / (A * s^2)");
    units::Unit unit3(unit1.getExponents(), unit1.getPrefixExponent()); // Copy of unit1
    std::cout << "Unit1: " << unit1 << ", Unit2: " << unit2 << ", Unit3: " << unit3 << std::endl;
    std::cout << "Are they equal? " << (unit1 == unit2 ? "Yes" : "No") << std::endl;
    std::cout << "Is unit1 equal to unit3? " << (unit1 == unit3 ? "Yes" : "No") << std::endl;

    std::cout << "Simplified Unit1: " << unit1.simplify() << std::endl;
    std::cout << "Simplified Unit2: " << unit2.simplify() << std::endl;
    std::cout << "Simplified Unit3: " << unit3.simplify() << std::endl;

    // Test for conversion between units with the same dimension
    units::Unit unitA("m");
    units::Unit unitB("cm");
    std::cout << "Unit A: " << unitA << ", Unit B: " << unitB << std::endl;
    std::cout << "Are they of the same dimension? " << (unitA.sameDimension(unitB) ? "Yes" : "No") << std::endl;
    units::Unit unitC = unitA / unitB;
    std::cout << "Unit C (A/B): " << unitC << std::endl;
    std::cout << "Is Unit C dimensionless? " << (unitC.sameDimension(units::Unit()) ? "Yes" : "No") << std::endl;
    

    return 0;
}