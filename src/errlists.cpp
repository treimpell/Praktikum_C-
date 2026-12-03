#include <string>
#include <vector>
#include <errlists.hpp>
#include <units.hpp>
#include <cmath>

namespace errlists {
    ErrList::ErrList(std::string name, std::string label, units::Unit unit, std::vector<double> values, std::vector<double> errors)
        : name(name), label(label), unit(unit), values(values), errors(errors) {}

    ErrList::ErrList(std::string name, std::string label, std::string unitStr, std::vector<double> values, std::vector<double> errors)
        : name(name), label(label), unit(units::Unit(unitStr)), values(values), errors(errors) {}

    std::string ErrList::getName() const {
        return name;
    }

    std::string ErrList::getLabel() const {
        return label;
    }

    units::Unit ErrList::getUnit() const {
        return unit;
    }

    std::vector<double> ErrList::getValues() const {
        return values;
    }

    std::vector<double> ErrList::getErrors() const {
        return errors;
    }

    void ErrList::setValues(const std::vector<double>& newValues) {
        values = newValues;
    }

    void ErrList::setErrors(const std::vector<double>& newErrors) {
        errors = newErrors;
    }

    void ErrList::addValue(double value, double error) {
        values.push_back(value);
        errors.push_back(error);
    }

    void ErrList::removeValue(size_t index) {
        if (index < values.size()) {
            values.erase(values.begin() + index);
            errors.erase(errors.begin() + index);
        }
    }

    void ErrList::print() const {
        std::cout << "Name: " << name << ", Label: " << label << ", Unit: " << unit << std::endl;
        for (size_t i = 0; i < values.size(); ++i) {
            std::cout << "  Value: " << values[i] << ", Error: " << errors[i] << std::endl;
        }
    }

    std::ostream& operator<<(std::ostream& os, const ErrList& errList) {
        os << "Name: " << errList.getName() << ", Label: " << errList.getLabel() << ", Unit: " << errList.getUnit() << std::endl;
        for (size_t i = 0; i < errList.getValues().size(); i++) {
            os << "[" << i << "]: " << errList.getValues()[i] << " ± " << errList.getErrors()[i] << " " << errList.getUnit().simplify();
            if (i < errList.getValues().size() - 1) {
                os << std::endl;
            }
        }
        return os;
    }

    void ErrList::changeUnit(const units::Unit& newUnit) {
        if (unit == newUnit) {
            return; // No change needed
        }
        if (!unit.sameDimension(newUnit)) {
            throw std::invalid_argument("Cannot change to a unit with different dimensions.");
        }
        units::Unit conversionUnit = newUnit / unit;
        double conversionFactor = std::pow(10.0, conversionUnit.getPrefixExponent());
        for (size_t i = 0; i < values.size(); i++) {
            values[i] /= conversionFactor;
            errors[i] /= conversionFactor;
        }
        unit = newUnit;
    }
}