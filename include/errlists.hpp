#pragma once

#include <string>
#include <vector>
#include <iostream>
#include <units.hpp>

namespace errlists {
    class ErrList {
        public:
            ErrList() = default; // Default constructor
            ErrList(std::string name, std::string label, std::string unit, std::vector<double> values, std::vector<double> errors); // Constructor to initialize the ErrList with name, label, unit, values, and errors
            ErrList(std::string name, std::string label, units::Unit unit, std::vector<double> values, std::vector<double> errors); // Constructor to initialize the ErrList with name, label, unit, values, and errors
            std::string getName() const; // Function to get the name of the ErrList
            std::string getLabel() const; // Function to get the label of the ErrList
            units::Unit getUnit() const; // Function to get the unit of the ErrList
            std::vector<double> getValues() const; // Function to get the values of the ErrList
            std::vector<double> getErrors() const; // Function to get the errors of the ErrList
            void setValues(const std::vector<double>& newValues); // Function to set new values for the ErrList
            void setErrors(const std::vector<double>& newErrors); // Function to set new errors for the ErrList
            void addValue(double value, double error); // Function to add a new value and its corresponding error to the ErrList
            void removeValue(size_t index); // Function to remove a value and its corresponding error from the ErrList at the specified index
            void print() const; // Function to print the contents of the ErrList (name, label, unit, values, and errors) to the console
            friend std::ostream& operator<<(std::ostream& os, const ErrList& errList); // Overloaded output operator to print the ErrList's details
            void changeUnit(const units::Unit& newUnit); // Function to change the unit of the ErrList and convert the values and errors accordingly

        private:
            std::string name;
            std::string label;
            units::Unit unit;
            std::vector<double> values;
            std::vector<double> errors;
    };
}