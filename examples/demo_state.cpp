#include <string>
#include <vector>
#include <state.hpp>
#include <expression.hpp>
#include <errlists.hpp>
#include <iostream>

int main() {
    state::State state;

    // Adding variables to the state
    state.addVariable(variable::Variable("x", 1.0));
    state.addVariable(variable::Variable("y", "hello"));
    state.addVariable(variable::Variable("z", errlists::ErrList("list1", "Label", "Unit", {1.0, 2.0}, {0.1, 0.2})));

    // Printing the variables in the state
    std::cout << "Initial State Variables:\n";
    state.printVariables();

    // Replacing a variable
    std::cout << "\nReplacing variable 'y' with new value:\n";
    state.replaceVariable(variable::Variable("y", 5.0));
    state.printVariables();

    // Deleting a variable
    std::cout << "\nDeleting variable 'z':\n";
    state.deleteVariableByName("z");
    state.printVariables();

    return 0;
}