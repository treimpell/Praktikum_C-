#pragma once
 
#include <array>
#include <cstddef>
#include <ostream>
#include <string>
#include <vector>
 
namespace units {
 
    // Number of SI base units, in the order: m, kg, s, A, K, mol, cd
    inline constexpr std::size_t baseUnitCount = 7;
 
    using Exponents = std::array<int, baseUnitCount>;
 
    // A unit is stored as  10^prefixExponent * m^e0 * kg^e1 * s^e2 * A^e3 * K^e4 * mol^e5 * cd^e6
    class Unit {
        public:
            Unit(); // Dimensionless unit "1"
            explicit Unit(const std::string& string);
 
            explicit Unit(const Exponents& exponents, int prefixExponent = 0);
 
            std::string toString() const; // String representation, can be parsed again
            const Exponents& getExponents() const; // Exponents of the base units
            int getPrefixExponent() const; // Overall power of ten (e.g. 3 for km, 6 for km^2, -3 for g)
 
            bool operator==(const Unit& other) const; // Same dimension and same power of ten
            bool operator!=(const Unit& other) const;
            Unit operator*(const Unit& other) const;
            Unit operator/(const Unit& other) const;
            bool sameDimension(const Unit& other) const; // Same base unit exponents, prefix ignored
            Unit pow(int exponent) const;
            std::string simplify() const; // Gives a simplified string with combined units etc.
            Unit sqrt() const; // Returns the square root of the unit, throws if not possible
 
        private:
            Exponents exponents{};
            int prefixExponent = 0;
    };
 
    std::ostream& operator<<(std::ostream& os, const Unit& unit);
}
 