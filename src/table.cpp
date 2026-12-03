#include <table.hpp>
#include <errlists.hpp>
#include <expression.hpp>
#include <algorithm>


namespace table {
    Table::Table(std::vector<std::shared_ptr<variable::Variable>> variables) : variables(variables) {}

    void Table::addVariable(const std::shared_ptr<variable::Variable>& var) {
        variables.push_back(var);
    }

    void Table::removeVariable(const std::string& name) {
        variables.erase(std::remove_if(variables.begin(), variables.end(),
            [&name](const std::shared_ptr<variable::Variable>& var) {
                return var->getName() == name;
            }), variables.end());
    }

    void Table::print() const {
        for (const auto& var : variables) {
            std::cout << *var << "\n";
        }
    }

    void Table::saveToFile(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open file: " + filename);
        }
        // Here the variables need to be encoded to be recoverable.
        for (const auto& var : variables) {
            std::string type = var->getType();
            // First we handle errLists
            if (type == "ErrList") {
                const errlists::ErrList& errList = std::get<errlists::ErrList>(var->getValue());
                file << var->getName() << " " << var->getLabel() << " " << errList.getUnit().toString() << " ";
                for (size_t i = 0; i < errList.getValues().size(); ++i) {
                    file << errList.getValues()[i] << "," << errList.getErrors()[i];
                    if (i < errList.getValues().size() - 1) {
                        file << ";";
                    }
                }
                file << "\n";
            } else if (type == "double") {
                double value = std::get<double>(var->getValue());
                file << var->getName() << " " << var->getLabel() << " double " << value << "\n";
            } else if (type == "string") {
                std::string value = std::get<std::string>(var->getValue());
                file << var->getName() << " " << var->getLabel() << " string \"" << value << "\"\n";
            } else if (type == "Expression") {
                expression::Expression expr = std::get<expression::Expression>(var->getValue());
                file << var->getName() << " " << var->getLabel() << " Expression \"" << expr.getExpression() << "\"\n";
            } else {
                throw std::runtime_error("Unsupported variable type: " + type);
            }
            file << "---\n"; // Separator between variables
        }
        file.close();
    }

    void Table::exportToLaTeX(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open file: " + filename);
        }
        size_t numVars = variables.size();
        size_t lenTable = 0;
        for (const auto& var : variables) {
            std::string type = var->getType();
            if (type == "ErrList") {
                const errlists::ErrList& errList = std::get<errlists::ErrList>(var->getValue());
                lenTable = std::max(lenTable, errList.getValues().size());
            } else if (type == "double" || type == "string" || type == "Expression") {
                lenTable = std::max(lenTable, size_t(1));
            } else {
                throw std::runtime_error("Unsupported variable type: " + type);
            }
        }
        bool horizontal = false;
        if (lenTable < 6) horizontal = true;
        // std::cout << "Length of table: " << lenTable << std::endl;
        // std::cout << "numVars: " << numVars << std::endl;
        // std::cout << "horizontal: " << horizontal << std::endl;
        if (horizontal) {
            file << "\\begin{tabular}{|";
            for (size_t i = 0; i < lenTable + 1; i++) {
                file << "c|";
            }
            file << "}\n";
            for (const auto& var : variables) {
                std::string type = var->getType();
                if (type == "ErrList") {
                    const errlists::ErrList& errList = std::get<errlists::ErrList>(var->getValue());
                    std::string label = errList.getLabel();
                    // std::cout << "Label should be " << label << std::endl; // debugging output
                    file << label << " & ";
                    for (size_t i = 0; i < errList.getValues().size(); i++) {
                        file << errList.getValues()[i] << " ± " << errList.getErrors()[i];
                        if (i < errList.getValues().size() - 1) {
                            file << " & ";
                        }
                    }
                } else if (type == "double") {
                    double value = std::get<double>(var->getValue());
                    file << value;
                } else if (type == "string") {
                    std::string value = std::get<std::string>(var->getValue());
                    file << value;
                } else if (type == "Expression") {
                    expression::Expression expr = std::get<expression::Expression>(var->getValue());
                    file << expr.getExpression();
                }
                file << " \\\\\n"; // New line for the next variable
            }
            file << "\\end{tabular}\n";

        } else {
            file << "\\begin{tabular}{|";
            for (size_t i = 0; i < numVars; i++) {
                file << "c|";
            }
            file << "}\n";
            for (const auto& var : variables) {
                std::string type = var->getType();
                if (type == "ErrList") {
                    const errlists::ErrList& errList = std::get<errlists::ErrList>(var->getValue());
                    std::string label = errList.getLabel();
                    file << label;
                } else if (type == "double") {
                    double value = std::get<double>(var->getValue());
                    file << value;
                } else if (type == "string") {
                    std::string value = std::get<std::string>(var->getValue());
                    file << value;
                } else if (type == "Expression") {
                    expression::Expression expr = std::get<expression::Expression>(var->getValue());
                    file << expr.getExpression();
                }
                if (&var != &variables.back()) { // Not the last variable
                    file << " & ";
                }
            }
            file << " \\\\\n"; // New line for the next row


            for (size_t i = 0; i < lenTable; i++) {
                for (const auto& var : variables) {
                    std::string type = var->getType();
                    if (type == "ErrList") {
                        const errlists::ErrList& errList = std::get<errlists::ErrList>(var->getValue());
                        if (i < errList.getValues().size()) {
                            file << errList.getValues()[i] << " ± " << errList.getErrors()[i];
                        } else {
                            file << " ";
                        }
                    } else if (type == "double") {
                        double value = std::get<double>(var->getValue());
                        if (i == 0) {
                            file << value;
                        } else {
                            file << " ";
                        }
                    } else if (type == "string") {
                        std::string value = std::get<std::string>(var->getValue());
                        if (i == 0) {
                            file << value;
                        } else {
                            file << " ";
                        }
                    } else if (type == "Expression") {
                        expression::Expression expr = std::get<expression::Expression>(var->getValue());
                        if (i == 0) {
                            file << expr.getExpression();
                        } else {
                            file << " ";
                        }
                    }
                    if (&var != &variables.back()) { // Not the last variable
                        file << " & ";
                    }
                }
                file << " \\\\\n"; // New line for the next row
            }
            file << "\\end{tabular}\n";
        }
    }
}