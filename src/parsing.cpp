#include <parsing.hpp>
#include <string>
#include <vector>
#include <iostream>
#include <unordered_map>


namespace parsing {
    Declaration::Declaration(const std::string& name, const std::string& label, const std::string& content)
        : name(name), label(label), content(content) {}
    std::string Declaration::getName() const {
        return name;
    }
    std::string Declaration::getLabel() const {
        return label;
    }
    std::string Declaration::getContent() const {
        return content;
    }

    namespace {
        bool symbolAllowedinUnit(char c) {
            return isalpha(c) || c == '_' || c == '\\' || c == '^' || c == '/' || c == '*' || c == '-' || c == '+' || c == '0' || c == '1' || c == '2' 
            || c == '3' || c == '4' || c == '5' || c == '6' || c == '7' || c == '8' || c == '9' || c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}' || c == '.' || c == ' ' || c == '\t';
        }

        bool symbolAllowedinName(char c) {
            return isalpha(c) || c == '_' || c == '\\' || c == '^' || c == '0' || c == '1' || c == '2' || c == '$'
            || c == '3' || c == '4' || c == '5' || c == '6' || c == '7' || c == '8' || c == '9' || c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}' || c == '.' || c == ' ' || c == '\t';
        }

        bool symbolAllowedinLabel(char c) {
            return isalpha(c) || c == '_' || c == '\\' || c == '^' || c == '0' || c == '1' || c == '2' || c == '$'
            || c == '3' || c == '4' || c == '5' || c == '6' || c == '7' || c == '8' || c == '9' || c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}' || c == '.' || c == ' ' || c == '\t';
        }
    }

    char getClosingSymbol(char openingSymbol) {
        switch (openingSymbol) {
            case '(': return ')';
            case '[': return ']';
            case '{': return '}';
            default: return '\0'; // Return null character for unsupported symbols
        }
    }

    bool isClosingSymbol(char symbol) {
        return symbol == ')' || symbol == ']' || symbol == '}';
    }

    std::vector<std::string> parseCommand(const std::string& input) {
        std::vector<std::string> tokens;
        std::string currentToken;
        int depth = 0;

        for (char c : input) {
            if (c == '(' || c == '[' || c == '{') {
                depth++;
                currentToken += c;
            } else if (c == ')' || c == ']' || c == '}') {
                depth--;
                currentToken += c;
            } else if (isspace(c) && depth == 0) {
                if (!currentToken.empty()) {
                    tokens.push_back(currentToken);
                    currentToken.clear();
                }
            } else {
                currentToken += c;
            }
        }

        if (!currentToken.empty()) {
            tokens.push_back(currentToken);
        }

        return tokens;
    }

    Declaration parseNameAndLabel(const std::string& input) {
        std::string name;
        std::string label;
        std::string content;
        size_t i = 0;
        bool searchingForName = true;
        bool searchingForLabel = false;
        while (searchingForName && i < input.size()) {
            if (symbolAllowedinName(input[i])) {
                name += input[i];
            } else if (input[i] == ':') {
                searchingForName = false;
                searchingForLabel = true;
            } else if (input[i] == '=') {
                searchingForName = false;
                searchingForLabel = false; 
            }
            i++;
        }
        while (searchingForLabel && i < input.size()) {
            if (symbolAllowedinLabel(input[i])) {
                label += input[i];
            } else if (input[i] == '=') {
                searchingForLabel = false;
            }
            i++;
        }
        content = input.substr(i);
        if (label.empty()) {
            label = name;
        }

        // Now replace \<greek letter> with the corresponding Greek letter in the label
        std::unordered_map<std::string, std::string> greekLetters = {
            {"\\alpha", "α"}, {"\\beta", "β"}, {"\\gamma", "γ"}, {"\\delta", "δ"},
            {"\\epsilon", "ϵ"}, {"\\varepsilon", "ε"}, {"\\zeta", "ζ"}, {"\\eta", "η"}, {"\\theta", "θ"}, {"\\vartheta", "ϑ"},
            {"\\iota", "ι"}, {"\\kappa", "κ"}, {"\\lambda", "λ"}, {"\\mu", "μ"},
            {"\\nu", "ν"}, {"\\xi", "ξ"}, {"\\omicron", "ο"}, {"\\pi", "π"},
            {"\\rho", "ρ"}, {"\\sigma", "σ"}, {"\\varsigma", "ς"}, {"\\tau", "τ"}, {"\\upsilon", "υ"},
            {"\\phi", "ϕ"}, {"\\varphi", "φ"}, {"\\chi", "χ"}, {"\\psi", "ψ"}, {"\\omega", "ω"},
            {"\\Gamma", "Γ"}, {"\\Delta", "Δ"}, {"\\Theta", "Θ"}, {"\\Lambda", "Λ"},
            {"\\Xi", "Ξ"}, {"\\Pi", "Π"}, {"\\Sigma", "Σ"}, {"\\Upsilon", "Υ"},
            {"\\Phi", "Φ"}, {"\\Psi", "Ψ"}, {"\\Omega", "Ω"}
        };
        // std::cout << "Original label: " << label << std::endl; // Debugging output
        for (const auto& [latex, greek] : greekLetters) {
            // std::cout << "Replacing " << latex << " with " << greek << std::endl; // Debugging output
            bool searching = true;
            std::string searchTarget = latex;
            while (searching) {
                size_t foundPos = label.find(searchTarget);
                if (foundPos != std::string::npos) {
                    std::string labelBefore = label.substr(0, foundPos);
                    std::string labelAfter = label.substr(foundPos + searchTarget.length());
                    label = labelBefore + greek + labelAfter;
                    // std::cout << "Updated label: " << label << std::endl; // Debugging output
                } else {
                    searching = false;
                }
            }
        }


        return Declaration(name, label, content);
    }

    errlists::ErrList parseErrList(const std::string& input) {
        std::string unit;
        std::vector<double> values, errors;
        std::string current;
        bool searchingForUnit = false, searchingForValues = true, searchingForErrors = false;
        size_t i = 0;
        while (searchingForValues && i < input.size()) {
            if (isdigit(input[i]) || input[i] == '.' || input[i] == '-') {
                current += input[i];
            } else if ((input[i] == 'e' || input[i] == 'E') && ((input[i + 1] == '-' && isdigit(input[i + 2])) || (input[i + 1] == '+' && isdigit(input[i + 2])))) {
                current += input[i];
                current += input[i + 1];
                current += input[i + 2];
                i += 2;
            } else if ((input[i] == 'e' || input[i] == 'E') && isdigit(input[i + 1])) {
                current += input[i];
                current += input[i + 1];
                i += 1;
            } else if (input[i] == ' ' || input[i] == '\t') {
                // Ignore whitespace
            } else if (input[i] == ',') {
                values.push_back(std::stod(current));
                current.clear();
            } else if (input[i] == '+' && input[i + 1] == '-') {
                values.push_back(std::stod(current));
                current.clear();
                searchingForValues = false;
                searchingForErrors = true;
                i++;
            } else if (static_cast<unsigned char>(input[i]) == 0xC2 && static_cast<unsigned char>(input[i+1]) == 0xB1) { // checks for the ± symbol in UTF-8 encoding
                values.push_back(std::stod(current));
                current.clear();
                searchingForValues = false;
                searchingForErrors = true;
                i++;
            } else if (isalpha(input[i]) || input[i] == '_') {
                values.push_back(std::stod(current));
                current.clear();
                searchingForValues = false;
                searchingForUnit = true;
                i--;
            } 
            i++;
        }

        if (!current.empty()) {
            values.push_back(std::stod(current));
            current.clear();
        }
        // std::cout << "Parsed values: ";
        // for (double v : values) {
        //     std::cout << v << " ";
        // }
        // std::cout << std::endl; // Debugging output
        while (searchingForErrors && i < input.size()) {
            if (isdigit(input[i]) || input[i] == '.' || input[i] == '-') {
                current += input[i];
                i++;
            } else if (input[i] == ',') {
                errors.push_back(std::stod(current));
                current.clear();
                i++;
            } else if ((input[i] == 'e' || input[i] == 'E') && ((input[i + 1] == '-' && isdigit(input[i + 2])) || (input[i + 1] == '+' && isdigit(input[i + 2])))) {
                current += input[i];
                current += input[i + 1];
                current += input[i + 2];
                i += 3;
            } else if ((input[i] == 'e' || input[i] == 'E') && isdigit(input[i + 1])) {
                current += input[i];
                current += input[i + 1];
                i += 2;
            } else if (input[i] == '+' && input[i + 1] == '-') {
                errors.push_back(std::stod(current));
                current.clear();
                i += 2;
            } else if (static_cast<unsigned char>(input[i]) == 0xC2 && static_cast<unsigned char>(input[i+1]) == 0xB1) { // checks for the ± symbol in UTF-8 encoding
                errors.push_back(std::stod(current));
                current.clear();
                i += 2;

            }
            
            else if (isalpha(input[i]) || input[i] == '_') {
                errors.push_back(std::stod(current));
                current.clear();
                searchingForErrors = false;
                searchingForUnit = true;
            } else {
                i++;
            }  
        }

        if (!current.empty()) {
            errors.push_back(std::stod(current));
            current.clear();
        }

        // std::cout << "Parsed errors: ";
        while (searchingForUnit && i < input.size()) {
            if (symbolAllowedinUnit(input[i])) {
                unit += input[i];
            }
            i++;
        }
        // std::cout << "Parsed unit: " << unit << std::endl; // Debugging output
        if (!current.empty()) {
            errors.push_back(std::stod(current));
        }
        if (values.size() > 1 && errors.size() == 1) {
            errors.resize(values.size(), errors[0]);
        }
        if (errors.size() == 0) {
            errors.resize(values.size(), 0.0);
        }
        if (unit.empty()) {
            unit = "1";
        }
        return errlists::ErrList(input, "", unit, values, errors);
    }

    variable::Variable parseExpression(const std::string& input) {
        std::string name;
        std::string label;
        std::string expression;
        parsing::Declaration parsed = parsing::parseNameAndLabel(input);
        name = parsed.getName();
        label = parsed.getLabel();
        expression = parsed.getContent();
        return variable::Variable(name, label, expression::Expression(expression));
    }
}