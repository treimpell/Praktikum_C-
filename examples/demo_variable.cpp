#include <string>
#include <vector>
#include <variable.hpp>
#include <expression.hpp>
#include <iostream>

int main() {
    variable::Variable var1("var1", 42.0);
    variable::Variable var2("var2", std::string("Hello, World!"));
    variable::Variable var3("var3", errlists::ErrList("list1", "Label", "Unit", {1.0, 2.0}, {0.1, 0.2}));
    variable::Variable var4("var4", expression::Expression("x + y"));

    std::cout << "Variable Name: " << var1.getName() << ", Type: " << var1.getType() << ", Value: " << std::get<double>(var1.getValue()) << std::endl;
    std::cout << "Variable Name: " << var2.getName() << ", Type: " << var2.getType() << ", Value: " << std::get<std::string>(var2.getValue()) << std::endl;
    std::cout << "Variable Name: " << var3.getName() << ", Type: " << var3.getType() << ", Value: " << std::endl;
    const auto& errListValue = std::get<errlists::ErrList>(var3.getValue());
    errListValue.print();
    std::cout << "Variable Name: " << var4.getName() << ", Type: " << var4.getType() << ", Value: " << std::get<expression::Expression>(var4.getValue()).getExpression() << std::endl;

    return 0;
}