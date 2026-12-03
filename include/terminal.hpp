#include <string>
#include <vector>
#include <state.hpp>
#include <iostream>
#include <parsing.hpp>

namespace terminal {
    class Terminal {
        public:
            Terminal();
            void run(); // Function to start the terminal interface
        private:
            std::vector<variable::Variable> constants; // Vector of predefined constants
            state::State state; // State object to manage variables
            void processCommand(const std::string& command); // Function to process user commands
    };
}