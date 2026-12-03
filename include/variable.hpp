#pragma once

#include <string>
#include <vector>
#include <variant>
#include <errlists.hpp>
#include <expression.hpp>

namespace variable {

    class Variable {
        public:
            using Value = std::variant<double, std::string, errlists::ErrList, expression::Expression>;
            Variable() = default; // Default constructor
            Variable(const std::string& name, Value value); // Constructor to initialize the variable with a name and value
            Variable(const std::string& name, const std::string label, Value value); // Constructor to initialize the variable with a name, label, and value
            std::string getName() const; // Function to get the name of the variable
            std::string getType() const; // Function to get the type of the variable as a string
            const Value& getValue() const; // Function to get the value of the variable
            std::string getLabel() const; // Function to get the label of the variable
            friend std::ostream& operator<<(std::ostream& os, const Variable& var); // Overloaded output operator to print the variable's details

        private:
            std::string name;
            std::string type;
            std::string label;
            Value value;
    };
}