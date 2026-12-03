#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <variable.hpp>
#include <figure.hpp>

namespace state {
    class State {
        public:
            State();
            void addVariable(const variable::Variable& var);
            const std::unordered_map<std::string, std::shared_ptr<variable::Variable>>& getVariables() const;
            void printVariables() const;
            void replaceVariable(variable::Variable var);
            void deleteVariableByName(const std::string& name);
            std::shared_ptr<variable::Variable> getVariablePointer(const std::string& name) const;
            void addFigure(const figure::Figure& fig);
            void deleteFigureByName(const std::string& name);
            const std::unordered_map<std::string, std::shared_ptr<figure::Figure>>& getFigures() const;
            std::shared_ptr<figure::Figure> getFigurePointer(const std::string& name) const;
        private:
            std::unordered_map<std::string, std::shared_ptr<variable::Variable>> variables;
            std::unordered_map<std::string, std::shared_ptr<figure::Figure>> figures;
    };
}