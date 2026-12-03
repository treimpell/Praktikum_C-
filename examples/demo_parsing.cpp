#include <string>
#include <vector>
#include <parsing.hpp>
#include <iostream>

int main() {
    std::string input = "This is a test (with some [nested] structures) and {braces}.";
    std::vector<std::string> tokens = parsing::parseCommand(input);

    for (const auto& token : tokens) {
        std::cout << token << std::endl;
    }

    std::string errListInput = "a:A=1.0,2.0+-0.1,0.2V";
    parsing::Declaration parsed = parsing::parseNameAndLabel(errListInput);
    std::cout << "Parsed Name: " << parsed.getName() << ", Label: " << parsed.getLabel() << ", Content: " << parsed.getContent() << std::endl;
    errlists::ErrList errListVar = parsing::parseErrList(parsed.getContent());
    std::cout << "Parsed ErrList Variable: " << errListVar  << std::endl;

    std::string exprInput = "I:i=U/R";
    variable::Variable exprVar = parsing::parseExpression(exprInput);
    std::cout << "Parsed Expression Variable: " << exprVar << std::endl;

    return 0;
}