#pragma once

#include <string>
#include <vector>
#include <variable.hpp>
#include <errlists.hpp>

namespace parsing {
    class Declaration {
        public:
            Declaration(const std::string& name, const std::string& label, const std::string& content);
            std::string getName() const;
            std::string getLabel() const;
            std::string getContent() const;
        private:
            std::string name;
            std::string label;
            std::string content;
    };

    std::vector<std::string> parseCommand(const std::string& input); // Function to parse the input string into tokens
    char getClosingSymbol(char openingSymbol); // Function to get the corresponding closing symbol for a given opening symbol
    bool isClosingSymbol(char symbol); // Function to check if a given symbol is a closing symbol

    Declaration parseNameAndLabel(const std::string& input); // Function to parse a name and label from a string representation
    errlists::ErrList parseErrList(const std::string& input); // Function to parse an ErrList from a string representation
    variable::Variable parseExpression(const std::string& input); // Function to parse an Expression from a string representation
}