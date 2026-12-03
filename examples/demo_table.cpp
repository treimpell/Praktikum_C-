#include <table.hpp>

int main() {
    // Create some short variables
    auto var1 = std::make_shared<variable::Variable>("var1", errlists::ErrList("list1", "Label1", "1", {1.0, 2.0}, {0.1, 0.2}));
    auto var2 = std::make_shared<variable::Variable>("var2", errlists::ErrList("list2", "Label2", "1", {3.0, 4.0}, {0.3, 0.4}));
    auto var3 = std::make_shared<variable::Variable>("var3", errlists::ErrList("list3", "Label3", "1", {5.0, 6.0}, {0.5, 0.6}));
    auto var4 = std::make_shared<variable::Variable>("var4", errlists::ErrList("list4", "Label4", "1", {7.0, 8.0, 9.0, 10, 11, 1, 14, 17, 14}, {0.7, 0.8, 0.9, 1.0, 1.1, 1.2, 1.3, 1.4, 1.5}));
    // Create a table and add variables to it
    table::Table myTable;
    myTable.addVariable(var1);
    myTable.addVariable(var2);
    myTable.addVariable(var3);
    myTable.addVariable(var4);

    // Print the table
    // myTable.print();

    // Export the table to a LaTeX file
    myTable.exportToLaTeX("my_table.tex");

    return 0;
}