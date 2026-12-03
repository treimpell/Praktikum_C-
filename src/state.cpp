#include <string>
#include <vector>
#include <state.hpp>
#include <iostream>
#include <variant>
#include <figure.hpp>

namespace state {
    State::State() : variables(), figures() {}

    void State::addVariable(const variable::Variable& var) {
        variables[var.getName()] = std::make_shared<variable::Variable>(var);
    }

    const std::unordered_map<std::string, std::shared_ptr<variable::Variable>>& State::getVariables() const {
        return variables;
    }

    void State::printVariables() const {
        for (const auto& pair : variables) {
            const variable::Variable& var = *pair.second;
            
            std::cout << "Variable Name: " << var.getName() << ", Value: ";
            
            // std::visit leitet den aktuellen Inhalt des Variant-Typs an das Lambda weiter
            std::visit([](const auto& value) {
                std::cout << value; 
            }, var.getValue());
            std::cout << "\n";
        
        }
    }

    void State::replaceVariable(variable::Variable var) {
        auto it = variables.find(var.getName());
        if (it != variables.end()) {
            *(it->second) = std::move(var);
        } else {
            throw std::runtime_error("Variable not found: " + var.getName());
        }
    }

    void State::deleteVariableByName(const std::string& name) {
        auto it = variables.find(name);
        if (it != variables.end()) {
            variables.erase(it);
        } else {
            throw std::runtime_error("Variable not found: " + name);
        }
    }

    std::shared_ptr<variable::Variable> State::getVariablePointer(const std::string& name) const {
        auto it = variables.find(name);
        if (it != variables.end()) {
            return it->second;
        } else {
            throw std::runtime_error("Variable not found: " + name);
        }
    }

    void State::addFigure(const figure::Figure& fig) {
        figures[fig.getName()] = std::make_shared<figure::Figure>(fig);
    }

    const std::unordered_map<std::string, std::shared_ptr<figure::Figure>>& State::getFigures() const {
        return figures;
    }

    std::shared_ptr<figure::Figure> State::getFigurePointer(const std::string& name) const {
        auto it = figures.find(name);
        if (it != figures.end()) {
            return it->second;
        } else {
            throw std::runtime_error("Figure not found: " + name);
        }
    }

    void State::deleteFigureByName(const std::string& name) {
        auto it = figures.find(name);
        if (it != figures.end()) {
            figures.erase(it);
        } else {
            throw std::runtime_error("Figure not found: " + name);
        }
    }
}