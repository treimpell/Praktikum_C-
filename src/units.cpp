#include "units.hpp"

#include <cctype>
#include <charconv>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <cstdlib>

namespace units {
    namespace {
        // Everything in this anonymous namespace is only visible inside this file

        constexpr std::size_t massIndex = 1;

        const std::array<std::string, baseUnitCount> baseSymbols = {
            "m", "kg", "s", "A", "K", "mol", "cd"
        };

        const std::unordered_map<std::string, int> prefixes = {
            {"q", -30}, {"r", -27}, {"y", -24}, {"z", -21}, {"a", -18}, {"f", -15},
            {"p", -12}, {"n", -9},  {"u", -6},  {"µ", -6},  {"μ", -6},  {"m", -3},
            {"c", -2},  {"d", -1},  {"da", 1},  {"h", 2},   {"k", 3},   {"M", 6},
            {"G", 9},   {"T", 12},  {"P", 15},  {"E", 18},  {"Z", 21},  {"Y", 24},
            {"R", 27},  {"Q", 30}
        };

        struct Definition {
            Exponents exponents;
            int prefixExponent;
        };

        //                          m  kg   s   A   K mol  cd   power of ten
        const std::unordered_map<std::string, Definition> symbols = {
            {"m",   {{ 1,  0,  0,  0,  0,  0,  0},  0}},
            {"g",   {{ 0,  1,  0,  0,  0,  0,  0}, -3}}, // "kg" is parsed as k + g
            {"s",   {{ 0,  0,  1,  0,  0,  0,  0},  0}},
            {"A",   {{ 0,  0,  0,  1,  0,  0,  0},  0}},
            {"K",   {{ 0,  0,  0,  0,  1,  0,  0},  0}},
            {"mol", {{ 0,  0,  0,  0,  0,  1,  0},  0}},
            {"cd",  {{ 0,  0,  0,  0,  0,  0,  1},  0}},
            {"Hz",  {{ 0,  0, -1,  0,  0,  0,  0},  0}},
            {"N",   {{ 1,  1, -2,  0,  0,  0,  0},  0}},
            {"Pa",  {{-1,  1, -2,  0,  0,  0,  0},  0}},
            {"J",   {{ 2,  1, -2,  0,  0,  0,  0},  0}},
            {"W",   {{ 2,  1, -3,  0,  0,  0,  0},  0}},
            {"C",   {{ 0,  0,  1,  1,  0,  0,  0},  0}},
            {"V",   {{ 2,  1, -3, -1,  0,  0,  0},  0}},
            {"F",   {{-2, -1,  4,  2,  0,  0,  0},  0}},
            {"Ohm", {{ 2,  1, -3, -2,  0,  0,  0},  0}},
            {"Ω",   {{ 2,  1, -3, -2,  0,  0,  0},  0}},
            {"S",   {{-2, -1,  3,  2,  0,  0,  0},  0}},
            {"Wb",  {{ 2,  1, -2, -1,  0,  0,  0},  0}},
            {"T",   {{ 0,  1, -2, -1,  0,  0,  0},  0}},
            {"H",   {{ 2,  1, -2, -2,  0,  0,  0},  0}},
            {"L",   {{ 3,  0,  0,  0,  0,  0,  0}, -3}},
            {"t",   {{ 0,  1,  0,  0,  0,  0,  0},  3}}
        };

        // Derived units which simplify() may use, in order of priority.
        // Hz is left out on purpose: s^-1 is not always a frequency.
        const std::array<std::string, 12> outputUnits = {
            "N", "J", "W", "Pa", "V", "C", "Ohm", "S", "F", "T", "H", "Wb"
        };

        // A part of the output, e.g. V or m^-1
        struct Factor {
            std::string symbol;
            int exponent;
        };

        // All base units with a non-zero exponent
        std::vector<Factor> baseFactors(const Exponents& exponents) {
            std::vector<Factor> factors;
            for (std::size_t i = 0; i < baseUnitCount; ++i) {
                if (exponents[i] != 0) {
                    factors.push_back({baseSymbols[i], exponents[i]});
                }
            }
            return factors;
        }

        // Chooses the shortest factors (including derived units) for the given dimension
        std::vector<Factor> chooseFactors(const Exponents& target) {
            // 1. The dimension is exactly one derived unit: V/A -> Ohm
            for (const std::string& name : outputUnits) {
                if (symbols.at(name).exponents == target) {
                    return {{name, 1}};
                }
            }

            // 2. Otherwise compare "base units only" with "one derived unit and base units".
            // The cost is the sum of all |exponents|, where a derived unit counts three times,
            // so that it is only used if it really shortens the result.
            constexpr int derivedCost = 3;
            int bestCost = 0;
            for (int value : target) {
                bestCost += std::abs(value);
            }
            std::string bestName;
            int bestPower = 0;

            for (int power : {1, -1, 2, -2}) { // positive and small powers win a tie
                for (const std::string& name : outputUnits) {
                    const Exponents& derived = symbols.at(name).exponents;
                    int cost = derivedCost * std::abs(power);
                    for (std::size_t i = 0; i < baseUnitCount; ++i) {
                        cost += std::abs(target[i] - power * derived[i]);
                    }
                    if (cost < bestCost) {
                        bestCost = cost;
                        bestName = name;
                        bestPower = power;
                    }
                }
            }

            std::vector<Factor> factors;
            Exponents rest = target;
            if (bestPower != 0) {
                factors.push_back({bestName, bestPower});
                for (std::size_t i = 0; i < baseUnitCount; i++) {
                    rest[i] -= bestPower * symbols.at(bestName).exponents[i];
                }
            }
            for (const Factor& factor : baseFactors(rest)) {
                factors.push_back(factor);
            }
            return factors;
        }

        // Looks up a symbol with an optional prefix, e.g. "N", "mN", "dam"
        Definition lookUp(const std::string& token) {
            // A symbol without prefix has priority ("mol", "cd", "Pa", "T", "m")
            const auto exact = symbols.find(token);
            if (exact != symbols.end()) {
                return exact->second;
            }
            for (const auto& [prefix, power] : prefixes) {
                if (token.compare(0, prefix.size(), prefix) != 0) {
                    continue;
                }
                const auto unit = symbols.find(token.substr(prefix.size()));
                if (unit != symbols.end()) {
                    Definition result = unit->second;
                    result.prefixExponent += power;
                    return result;
                }
            }
            throw std::invalid_argument("Unknown unit: '" + token + "'");
        }

        int parseInteger(const std::string& text) {
            int value = 0;
            const char* end = text.data() + text.size();
            const auto [position, error] = std::from_chars(text.data(), end, value);
            // The limit protects against integer overflow in later calculations
            if (error != std::errc() || position != end || value < -1000 || value > 1000) {
                throw std::invalid_argument("Invalid exponent: '" + text + "'");
            }
            return value;
        }

        // Parses a single factor such as "km^2", "s^-1", "1" or "10^3"
        Unit parseFactor(const std::string& factor) {
            const std::size_t caret = factor.find('^');
            const std::string symbol = factor.substr(0, caret);
            const int power = caret == std::string::npos ? 1 : parseInteger(factor.substr(caret + 1));

            if (symbol == "1") {
                return Unit();
            }
            if (symbol == "10") {
                return Unit(Exponents{}, 1).pow(power);
            }
            const Definition definition = lookUp(symbol);
            return Unit(definition.exponents, definition.prefixExponent).pow(power);
        }

        // Protects against integer overflow, e.g. in "((m^1000)^1000)^1000"
        void checkRange(const Unit& unit) {
            constexpr int limit = 1000000;
            bool ok = unit.getPrefixExponent() >= -limit && unit.getPrefixExponent() <= limit;
            for (int value : unit.getExponents()) {
                ok = ok && value >= -limit && value <= limit;
            }
            if (!ok) {
                throw std::invalid_argument("Exponent out of range");
            }
        }

        // Length in bytes of the operator at position pos, 0 if there is none
        std::size_t operatorLength(const std::string& text, std::size_t pos) {
            if (text[pos] == '*' || text[pos] == '/') return 1;
            const std::string dot = "·"; // two bytes in UTF-8
            return text.compare(pos, dot.size(), dot) == 0 ? dot.size() : 0;
        }

        bool isSpace(char c) {
            return std::isspace(static_cast<unsigned char>(c)) != 0;
        }

        // Reads from pos up to the next space, operator or bracket and advances pos
        std::string readToken(const std::string& text, std::size_t& pos) {
            const std::size_t start = pos;
            while (pos < text.size() && !isSpace(text[pos]) && text[pos] != '(' &&
                   text[pos] != ')' && operatorLength(text, pos) == 0) {
                pos++;
            }
            return text.substr(start, pos - start);
        }

        // Parses factors until the end of the string or a closing bracket.
        // Calls itself for every opening bracket; depth is the current nesting level.
        Unit parseProduct(const std::string& text, std::size_t& pos, int depth) {
            Unit result;
            int sign = 1;                 // -1 if the next factor follows a '/'
            bool expectingFactor = false; // true directly after an operator
            bool hasFactor = false;

            while (pos < text.size() && text[pos] != ')') {
                if (isSpace(text[pos])) {
                    ++pos;
                    continue;
                }
                const std::size_t length = operatorLength(text, pos);
                if (length > 0) {
                    if (!hasFactor || expectingFactor) {
                        throw std::invalid_argument("Misplaced operator in unit: '" + text + "'");
                    }
                    sign = text[pos] == '/' ? -1 : 1;
                    expectingFactor = true;
                    pos += length;
                    continue;
                }

                Unit factor;
                if (text[pos] == '(') {
                    if (depth >= 100) { // protects against a stack overflow
                        throw std::invalid_argument("Brackets are nested too deeply");
                    }
                    ++pos;
                    factor = parseProduct(text, pos, depth + 1);
                    if (pos >= text.size()) {
                        throw std::invalid_argument("Missing ')' in unit: '" + text + "'");
                    }
                    pos++; // skip ')'
                    if (pos < text.size() && text[pos] == '^') {
                        pos++;
                        factor = factor.pow(parseInteger(readToken(text, pos)));
                    }
                } else {
                    factor = parseFactor(readToken(text, pos));
                }
                checkRange(factor);
                result = result * factor.pow(sign);
                checkRange(result);

                sign = 1;
                expectingFactor = false;
                hasFactor = true;
            }

            if (expectingFactor) {
                throw std::invalid_argument("Missing factor after operator in unit: '" + text + "'");
            }
            if (depth > 0 && !hasFactor) {
                throw std::invalid_argument("Empty brackets in unit: '" + text + "'");
            }
            return result;
        }

        // Returns the prefix symbol for a power of ten, or "" if there is none
        std::string prefixSymbol(int power) {
            if (power == -6) {
                return "μ"; // always print micro as μ
            }
            for (const auto& [symbol, value] : prefixes) {
                if (value == power) {
                    return symbol;
                }
            }
            return "";
        }

        std::string format(std::vector<Factor> factors, int prefixExponent) {
            // Puts the whole power of ten as a prefix in front of one factor, if possible
            const auto tryPrefix = [prefixExponent](Factor& factor) {
                // The prefix of mass is relative to g, not kg
                const bool isMass = factor.symbol == baseSymbols[massIndex];
                const int total = prefixExponent + (isMass ? 3 * factor.exponent : 0);
                if (total % factor.exponent != 0) return false;

                const int power = total / factor.exponent;
                const std::string prefix = prefixSymbol(power);
                if (power != 0 && prefix.empty()) return false;

                factor.symbol = prefix + (isMass ? "g" : factor.symbol);
                return true;
            };

            bool prefixDone = prefixExponent == 0;
            // Mass is tried last, so that e.g. 10^3 m*kg is printed as km*kg
            for (Factor& factor : factors) {
                if (!prefixDone && factor.symbol != baseSymbols[massIndex]) {
                    prefixDone = tryPrefix(factor);
                }
            }
            for (Factor& factor : factors) {
                if (!prefixDone && factor.symbol == baseSymbols[massIndex]) {
                    prefixDone = tryPrefix(factor);
                }
            }

            std::string result;
            const auto append = [&result](const std::string& text) {
                if (!result.empty()) result += '*';
                result += text;
            };

            // No suitable factor: write the power of ten explicitly
            if (!prefixDone) {
                append("10^" + std::to_string(prefixExponent));
            }
            for (const Factor& factor : factors) {
                const std::string power =
                    factor.exponent == 1 ? "" : "^" + std::to_string(factor.exponent);
                append(factor.symbol + power);
            }
            return result.empty() ? "1" : result;
        }
    }

    // These functions are visible outside this file, so they are declared in units.hpp

    Unit::Unit() = default;

    Unit::Unit(const Exponents& baseExponents, int powerOfTen)
        : exponents(baseExponents), prefixExponent(powerOfTen) {}

    Unit::Unit(const std::string& string) {
        std::size_t pos = 0;
        *this = parseProduct(string, pos, 0);
        // At the top level, parsing only stops early at an unmatched ')'
        if (pos != string.size()) {
            throw std::invalid_argument("Unmatched ')' in unit: '" + string + "'");
        }
    }

    std::string Unit::toString() const {
        // Find one factor which can carry the whole power of ten as a prefix.
        // Mass is tried last, so that e.g. kN is printed as km*kg*s^-2.
        // The prefix of mass is in relation to g, not kg, so it is adjusted by 3*exponent.
        std::size_t prefixed = baseUnitCount; // baseUnitCount means "none"
        std::string prefixedSymbol;

        const auto tryPrefix = [&](std::size_t index) {
            const int exponent = exponents[index];
            if (prefixed != baseUnitCount || exponent == 0) return;

            const bool isMass = index == massIndex;
            const int total = prefixExponent + (isMass ? 3 * exponent : 0);
            if (total % exponent != 0) return;

            const int power = total / exponent;
            const std::string prefix = prefixSymbol(power);
            if (power != 0 && prefix.empty()) return;

            prefixed = index;
            prefixedSymbol = prefix + (isMass ? "g" : baseSymbols[index]);
        };

        if (prefixExponent != 0) {
            for (std::size_t i = 0; i < baseUnitCount; ++i) {
                if (i != massIndex) tryPrefix(i);
            }
            tryPrefix(massIndex);
        }

        std::string result;
        const auto append = [&result](const std::string& factor) {
            if (!result.empty()) result += '*';
            result += factor;
        };

        // No suitable factor: write the power of ten explicitly
        if (prefixExponent != 0 && prefixed == baseUnitCount) {
            append("10^" + std::to_string(prefixExponent));
        }
        for (std::size_t i = 0; i < baseUnitCount; i++) {
            if (exponents[i] == 0) continue;
            std::string factor = i == prefixed ? prefixedSymbol : baseSymbols[i];
            if (exponents[i] != 1) {
                factor += "^" + std::to_string(exponents[i]);
            }
            append(factor);
        }
        return result.empty() ? "1" : result;
    }

    const Exponents& Unit::getExponents() const {
        return exponents;
    }

    int Unit::getPrefixExponent() const {
        return prefixExponent;
    }

    bool Unit::operator==(const Unit& other) const {
        return sameDimension(other) && prefixExponent == other.prefixExponent;
    }

    bool Unit::operator!=(const Unit& other) const {
        return !(*this == other);
    }

    Unit Unit::operator*(const Unit& other) const {
        Unit result = *this;
        for (std::size_t i = 0; i < baseUnitCount; i++) {
            result.exponents[i] += other.exponents[i];
        }
        result.prefixExponent += other.prefixExponent;
        return result;
    }

    Unit Unit::operator/(const Unit& other) const {
        return *this * other.pow(-1);
    }

    bool Unit::sameDimension(const Unit& other) const {
        return exponents == other.exponents;
    }

    Unit Unit::pow(int exponent) const {
        Unit result = *this;
        for (int& value : result.exponents) {
            value *= exponent;
        }
        result.prefixExponent *= exponent;
        return result;
    }

    std::ostream& operator<<(std::ostream& os, const Unit& unit) {
        return os << unit.simplify();
    }

    std::string Unit::simplify() const {
        return format(chooseFactors(exponents), prefixExponent);
    }

    Unit Unit::sqrt() const {
    Unit result = *this;
    for (int& value : result.exponents) {
        if (value % 2 != 0) throw std::invalid_argument("Cannot take square root of unit");
        value /= 2;
    }
    if (prefixExponent % 2 != 0) throw std::invalid_argument("Cannot take square root of prefix");
    result.prefixExponent /= 2;
    return result;
}
}