#include <commands.hpp>
#include <parsing.hpp>
#include <variable.hpp>
#include <regression.hpp>

namespace commands {
    void printHelp() {
        std::cout << "Available commands:\n";
        std::cout << "  help - Show this help message\n";
        std::cout << "  exit - Exit the terminal\n";
        std::cout << "  print - Print the value of a variable\n";
        std::cout << "  input - Input a literal to create a variable\n";
        std::cout << "  apply - Apply an expression to variables in the state\n";
        std::cout << "  regression - Perform linear regression on two ErrLists\n";
        std::cout << "  unit - Change the unit of an ErrList variable\n";
        // Add more commands as needed
    }

    void print(const std::vector<std::string>& tokens, const state::State& state) {
        if (tokens.size() < 2) {
            std::cout << "Usage: print <variable_name>\n";
            return;
        }
        if (tokens[1] == "all") {
            state.printVariables();
            return;
        }
        const std::string& varName = tokens[1];
        const auto& variables = state.getVariables();
        auto it = variables.find(varName);
        if (it != variables.end()) {
            const variable::Variable& var = *(it->second);
            std::cout << var << "\n";
        } else {
            std::cout << "Variable not found: " << varName << "\n";
        }
    }

    void input(const std::vector<std::string>& tokens, state::State& state) {
        if (tokens.size() < 2) {
            std::cout << "Usage: input <literal>\n";
            return;
        }
        std::string literal = tokens[1];
        try {
            parsing::Declaration parsed = parsing::parseNameAndLabel(literal);
            std::string name = parsed.getName();
            std::string label = parsed.getLabel();
            // std::cout << "Parsed Name: " << name << ", Label: " << label << ", Content: " << parsed.getContent() << std::endl;
            errlists::ErrList errList = parsing::parseErrList(parsed.getContent());
            variable::Variable var(name, label, errlists::ErrList(name, label, errList.getUnit(), errList.getValues(), errList.getErrors()));
            state.addVariable(var);
            std::cout << "Variable added: " << var << "\n";
        } catch (const std::invalid_argument&) {
            std::cout << "Invalid literal: " << literal << "\n";
        }
    }

    // apply expression to variables in state
    void apply(const std::vector<std::string>& tokens, state::State& state) {
        if (tokens.size() < 2) {
            std::cout << "Usage: apply <expression>\n";
            return;
        }
        variable::Variable parsed_input = parsing::parseExpression(tokens[1]);
        expression::Expression expression = std::get<expression::Expression>(parsed_input.getValue());
        std::string name = parsed_input.getName();
        std::string label = parsed_input.getLabel();
        try {
            std::unordered_map<std::string, errlists::ErrList> variableValues;
            for (const auto& [name, var] : state.getVariables()) {
                if (var->getType() == "ErrList") {
                    variableValues[name] = std::get<errlists::ErrList>(var->getValue());
                }
            }
            errlists::ErrList raw_result = expression.evaluate(variableValues);
            errlists::ErrList result = errlists::ErrList(name, label, raw_result.getUnit(), raw_result.getValues(), raw_result.getErrors());
            state.addVariable(variable::Variable(result.getName(), result));
            std::cout << "Expression result: " << result << "\n";
        } catch (const std::invalid_argument&) {
            std::cout << "Invalid expression: " << expression.getExpression() << "\n";
        }
    }

    // regression command to perform linear regression on two ErrLists
    void regression(const std::vector<std::string>& tokens, state::State& state) {
        if (tokens.size() < 3 || (tokens.size() > 3 && tokens[3] != "as")) {
            std::cout << "Usage: regression <x_variable> <y_variable> [as <slope_name> <intercept_name>] [plot]\n";
            return;
        }
        const std::string& x_var_name = tokens[1];
        const std::string& y_var_name = tokens[2];
        if (tokens[3] == "as" && tokens.size() < 6) {
            std::cout << "Usage: regression <x_variable> <y_variable> [as <slope_name> <intercept_name>]\n";
            return;
        } 
        const auto& variables = state.getVariables();
        auto x_it = variables.find(x_var_name);
        auto y_it = variables.find(y_var_name);
        if (x_it == variables.end() || y_it == variables.end()) {
            std::cout << "One or both variables not found: " << x_var_name << ", " << y_var_name << "\n";
            return;
        }
        regression::Regression reg(std::get<errlists::ErrList>(x_it->second->getValue()), std::get<errlists::ErrList>(y_it->second->getValue()));
        reg.fit();
        
        auto& x_val = std::get<errlists::ErrList>(x_it->second->getValue());
        auto& y_val = std::get<errlists::ErrList>(y_it->second->getValue());

        units::Unit slope_unit = y_val.getUnit() / x_val.getUnit();
        units::Unit intercept_unit = y_val.getUnit();


        errlists::ErrList slope("slope", "Slope", slope_unit, {reg.getSlope().getValues()[0]}, {reg.getSlope().getErrors()[0]});
        errlists::ErrList intercept("intercept", "Intercept", intercept_unit, {reg.getIntercept().getValues()[0]}, {reg.getIntercept().getErrors()[0]});

        std::cout << "Slope: " << slope.getValues()[0] << " ± " << slope.getErrors()[0] << " " << slope.getUnit().simplify() << "\n";
        std::cout << "Intercept: " << intercept.getValues()[0] << " ± " << intercept.getErrors()[0] << " " << intercept.getUnit().simplify() << "\n";
        std::string slope_name;
        std::string intercept_name;
        if (tokens[3] == "as" && tokens.size() >= 6) {
            slope_name = tokens[4];
            intercept_name = tokens[5];
        }
        
        if (!slope_name.empty() && !intercept_name.empty()) {
            state.addVariable(variable::Variable(slope_name, errlists::ErrList(slope_name, slope_name, slope_unit, {reg.getSlope().getValues()[0]}, {reg.getSlope().getErrors()[0]})));
            state.addVariable(variable::Variable(intercept_name, errlists::ErrList(intercept_name, intercept_name, intercept_unit, {reg.getIntercept().getValues()[0]}, {reg.getIntercept().getErrors()[0]})));
            std::cout << "Slope and intercept stored as variables: " << slope_name << ", " << intercept_name << "\n";
        }
        if ((tokens.size() > 6 && tokens[6] == "plot") || (tokens.size() < 6 && tokens.size() > 3 && tokens[3] == "plot")) {
            reg.plot("regression_plot.png");
        }
    }

    void unit(const std::vector<std::string>& tokens, state::State& state) {
        if (tokens.size() < 3) {
            std::cout << "Usage: unit <variable_name> <new_unit>\n";
            return;
        }
        const std::string& varName = tokens[1];
        const std::string& newUnitStr = tokens[2];
        const auto& variables = state.getVariables();
        auto it = variables.find(varName);
        if (it == variables.end()) {
            std::cout << "Variable not found: " << varName << "\n";
            return;
        }
        variable::Variable var = *(it->second);
        if (var.getType() != "ErrList") {
            std::cout << "Variable is not an ErrList: " << varName << "\n";
            return;
        }
        errlists::ErrList errList = std::get<errlists::ErrList>(var.getValue());
        try {
            units::Unit newUnit(newUnitStr);
            errList.changeUnit(newUnit);
            state.replaceVariable(variable::Variable(varName, errList));
            std::cout << "Unit of variable " << varName << " changed to " << newUnit.simplify() << "\n";
        } catch (const std::invalid_argument&) {
            std::cout << "Invalid unit: " << newUnitStr << "\n";
        }
    }

    void figure(const std::vector<std::string>& tokens, state::State& state) {
        if (tokens.size() < 2) {
            std::cout << "Usage: figure <subcommand>\n";
            return;
        }
        std::string subcommand = tokens[1];
        if (subcommand == "add") {
            if (tokens.size() < 5) {
                std::cout << "Usage: figure add <figure_name> [<variables>...]\n";
                return;
            }
            std::string figureName = tokens[2];
            std::vector<std::string> figureVars(tokens.begin() + 3, tokens.end());

            // Implement logic to add a figure with the given name and variables
            figure::Figure newFigure(figureName);
            try {
                figure::Figure newFigure = *state.getFigurePointer(figureName);
            } catch (const std::exception&) {}
            variable::Variable xVar = *(state.getVariablePointer(figureVars[0]));
            std::vector<variable::Variable> yVars;
            for (size_t i = 1; i < figureVars.size(); ++i) {
                yVars.push_back(*(state.getVariablePointer(figureVars[i])));
            }
            for (const auto& yVar : yVars) {
                if (xVar.getType() != "ErrList" || yVar.getType() != "ErrList") {
                    std::cout << "Both x and y variables must be ErrLists.\n";
                    return;
                }
                newFigure.addScatterPlot(figure::ScatterPlot(std::get<errlists::ErrList>(xVar.getValue()), std::get<errlists::ErrList>(yVar.getValue())));
            }

            newFigure.setXLabel(xVar.getLabel() + " [" + std::get<errlists::ErrList>(xVar.getValue()).getUnit().simplify() + "]");
            newFigure.setYLabel(yVars[0].getLabel() + " [" + std::get<errlists::ErrList>(yVars[0].getValue()).getUnit().simplify() + "]");

            state.addFigure(newFigure);

            std::cout << "Figure " << figureName << " added with variables: ";
            for (const auto& var : figureVars) {
                std::cout << var << " ";  
            }
            std::cout << "\n";
        }

        if (subcommand == "show") {
            if (tokens.size() < 3) {
                std::cout << "Usage: figure show <figure_name>\n";
                return;
            }
            std::string figureName = tokens[2];
            const auto& figures = state.getFigures();
            auto it = figures.find(figureName);
            if (it != figures.end()) {
                it->second->saveToFile(figureName + ".txt");
                it->second->show(figureName + ".txt");
            } else {
                std::cout << "Figure not found: " << figureName << "\n";
            }
        }

        if (subcommand == "fit") {
            if (tokens.size() != 5) {
                std::cout << "Usage: figure fit <figure_name> <x_variable> <y_variable>\n";
                return;
            }
            std::string figureName = tokens[2];
            std::string xVarName = tokens[3];
            std::string yVarName = tokens[4];

            const auto& figures = state.getFigures();
            figure::Figure newFigure(figureName);
            if (figures.find(figureName) != figures.end()) {
                newFigure = *state.getFigurePointer(figureName);
            }

            const auto& variables = state.getVariables();
            if (variables.find(xVarName) == variables.end() || variables.find(yVarName) == variables.end()) {
                std::cout << "One or both variables not found: " << xVarName << ", " << yVarName << "\n";
                return;
            }
            variable::Variable xVar = *(state.getVariablePointer(xVarName));
            variable::Variable yVar = *(state.getVariablePointer(yVarName));
            if (xVar.getType() != "ErrList" || yVar.getType() != "ErrList") {
                std::cout << "Both x and y variables must be ErrLists.\n";
                return;
            }
            regression::Regression reg(std::get<errlists::ErrList>(xVar.getValue()), std::get<errlists::ErrList>(yVar.getValue()));
            reg.fit();
            figure::Figure regFigure = reg.createFigure();
            for (const auto& plot : regFigure.getScatterPlots()) {
                newFigure.addScatterPlot(plot);
            }
            for (const auto& plot : regFigure.getFunctionPlots()) {
                newFigure.addFunctionPlot(plot);
            }

            newFigure.setXLabel(xVar.getLabel() + " [" + std::get<errlists::ErrList>(xVar.getValue()).getUnit().simplify() + "]");
            newFigure.setYLabel(yVar.getLabel() + " [" + std::get<errlists::ErrList>(yVar.getValue()).getUnit().simplify() + "]");

            state.addFigure(newFigure);
            std::cout << "Regression fit added to figure " << figureName << "\n";

        }

        if (subcommand == "function") {
            if (tokens.size() < 6) {
                std::cout << "Usage: figure function <figure_name> <function_expression> <xMin> <xMax> [<num_points>]\n";
                return;
            }
            std::string figureName = tokens[2];
            std::string functionExpression = tokens[3];
            double xMin = std::stod(tokens[4]);
            double xMax = std::stod(tokens[5]);
            size_t numPoints = 100; // Default number of points
            if (tokens.size() >= 7) {
                numPoints = std::stoul(tokens[6]);
            }

            const auto& figures = state.getFigures();
            figure::Figure newFigure(figureName);
            if (figures.find(figureName) != figures.end()) {
                newFigure = *state.getFigurePointer(figureName);
            }

            figure::FunctionPlot funcPlot(functionExpression, xMin, xMax, numPoints);
            newFigure.addFunctionPlot(funcPlot);
            state.addFigure(newFigure);
            std::cout << "Function plot added to figure " << figureName << "\n";
        }

        if (subcommand == "label") {
            if (tokens.size() < 5) {
                std::cout << "Usage: figure label <figure_name> <x_label> <y_label>\n";
                return;
            }
            std::string figureName = tokens[2];
            std::string xLabel = tokens[3];
            std::string yLabel = tokens[4];

            const auto& figures = state.getFigures();
            auto it = figures.find(figureName);
            if (it != figures.end()) {
                if (xLabel != "_") {
                    it->second->setXLabel(xLabel);
                }
                if (yLabel != "_") {
                    it->second->setYLabel(yLabel);
                }
                std::cout << "Labels set for figure " << figureName << ": X-axis: " << xLabel << ", Y-axis: " << yLabel << "\n";
            } else {
                std::cout << "Figure not found: " << figureName << "\n";
            }
        }

        if (subcommand == "delete") {
            if (tokens.size() < 3) {
                std::cout << "Usage: figure delete <figure_name>\n";
                return;
            }
            std::string figureName = tokens[2];
            try {
                state.deleteFigureByName(figureName);
                std::cout << "Figure deleted: " << figureName << "\n";
            } catch (const std::exception& e) {
                std::cout << e.what() << "\n";
            }
        }

        if (subcommand == "export") {
            if (tokens.size() < 4) {
                std::cout << "Usage: figure export <figure_name> <filename>\n";
                return;
            }
            std::string figureName = tokens[2];
            std::string filename = tokens[3];
            const auto& figures = state.getFigures();
            auto it = figures.find(figureName);
            if (it != figures.end()) {
                it->second->saveToFile(filename);
                it->second->savePlot(filename);
            } else {
                std::cout << "Figure not found: " << figureName << "\n";
            }
        }
    }
}