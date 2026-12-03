#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <errlists.hpp>
#include <variable.hpp>
#include <units.hpp>
#include <fstream>
#include <memory>

namespace table {
    class Table {
        public:
            Table() = default;
            Table(std::vector<std::shared_ptr<variable::Variable>> variables);
            void addVariable(const std::shared_ptr<variable::Variable>& var);
            void removeVariable(const std::string& name);
            void print() const;
            void saveToFile(const std::string& filename) const;
            void exportToLaTeX(const std::string& filename) const;
        private:
            std::vector<std::shared_ptr<variable::Variable>> variables;
    };
}