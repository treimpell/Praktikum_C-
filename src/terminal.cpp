#include <string>
#include <vector>
#include <state.hpp>
#include <iostream>
#include <terminal.hpp>
#include <commands.hpp>
#include <cstdlib>
#include <readline/readline.h>
#include <readline/history.h>
#include <errlists.hpp>

namespace terminal {
    Terminal::Terminal() : state() {
        std::vector<variable::Variable> constants = {
            {variable::Variable("$pi", errlists::ErrList("$pi", "π", "1", std::vector<double>{3.141592653589793}, std::vector<double>{0.0}))},
            {variable::Variable("$e", errlists::ErrList("$e", "e", "1", std::vector<double>{2.718281828459045}, std::vector<double>{0.0}))},
            {variable::Variable("$c", errlists::ErrList("$c", "c", "m/s", std::vector<double>{299792458.0}, std::vector<double>{0.0}))},
            {variable::Variable("$h", errlists::ErrList("$h", "h", "J*s", std::vector<double>{6.62607015e-34}, std::vector<double>{0.0}))},
            {variable::Variable("$G", errlists::ErrList("$G", "G", "m^3/(kg*s^2)", std::vector<double>{6.67430e-11}, std::vector<double>{0.0}))},
            {variable::Variable("$k", errlists::ErrList("$k", "k", "J/K", std::vector<double>{1.380649e-23}, std::vector<double>{0.0}))},
            {variable::Variable("$N_A", errlists::ErrList("$N_A", "N_A", "1/mol", std::vector<double>{6.02214076e23}, std::vector<double>{0.0}))},
            {variable::Variable("$R", errlists::ErrList("$R", "R", "J/(mol*K)", std::vector<double>{8.314462618}, std::vector<double>{0.0}))},
            {variable::Variable("$mu_0", errlists::ErrList("$mu_0", "mu_0", "N/A^2", std::vector<double>{1.25663706212e-6}, std::vector<double>{0.0}))},
            {variable::Variable("$epsilon_0", errlists::ErrList("$epsilon_0", "epsilon_0", "F/m", std::vector<double>{8.8541878128e-12}, std::vector<double>{0.0}))},
            {variable::Variable("$g", errlists::ErrList("$g", "g", "m/s^2", std::vector<double>{9.80665}, std::vector<double>{0.0}))}
        };
        for (const auto& var : constants) {
            state.addVariable(var);
        }
    }

    void Terminal::run() {
        std::cout << "Welcome to the Terminal Interface. Type 'help' for a list of commands.\n";
        while (true) {
            char* input = readline("> ");
            if (!input) break;               // Ctrl-D
            std::string command(input);
            std::free(input);                // readline allocates with malloc

            if (command == "exit") break;
            if (!command.empty()) add_history(command.c_str());
            processCommand(command);
        }
    }

    void Terminal::processCommand(const std::string& command) {
        std::vector<std::string> tokens = parsing::parseCommand(command);
        if (tokens.empty()) {
            return;
        }
        if (tokens[0] == "help") {
            commands::printHelp();
        } else if (tokens[0] == "print") {
            commands::print(tokens, state);
        } else if (tokens[0] == "input") {
            commands::input(tokens, state);
        } else if (tokens[0] == "apply") {
            commands::apply(tokens, state);
        } else if (tokens[0] == "regression") {
            commands::regression(tokens, state);
        } else if (tokens[0] == "unit") {
            commands::unit(tokens, state);
        } else if (tokens[0] == "figure") {
            commands::figure(tokens, state);
        }
        else {
            std::cout << "Unknown command: " << tokens[0] << "\n";
        }
    }
}