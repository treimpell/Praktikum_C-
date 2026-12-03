#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <errlists.hpp>



namespace expression {
    using Vars = std::unordered_map<std::string, double>;
    using ListVars = std::unordered_map<std::string, errlists::ErrList>;
    class Node {
        public:
            virtual ~Node() = default;
            virtual double evaluate(const Vars& variableValues) const = 0;
            virtual void print(int depth) const = 0; 
            virtual std::shared_ptr<Node> derivative(const std::string& var) const = 0;
            virtual units::Unit getUnit(const ListVars& vars) const = 0; // Get the unit of the node based on the provided variable units
    };

    class Tree {
            public:
                Tree(std::shared_ptr<Node> root);
                std::shared_ptr<Node> getRoot() const;
                std::shared_ptr<Node> derivative(const std::string& var) const;
            private:
                std::shared_ptr<Node> root;
        };

    class Expression {
        public:
            Expression(const std::string& expr); // Constructor to initialize the Expression with a string representation of the expression
            std::string getExpression() const; // Function to get the string representation of the expression
            std::vector<std::string> getVariables() const; // Function to get the list of variable names found in the expression
            std::shared_ptr<Node> makeTree(); // Function to construct the expression tree from the string representation of the expression
            double evaluate(const Vars& variableValues) const; // Function to evaluate the expression given a map of variable values
            void printTree() const;
            void printTree(const std::shared_ptr<Node>& node, int depth = 0) const; // Function to print the expression tree for debugging purposes
            friend std::ostream& operator<<(std::ostream& os, const Expression& expr); // Overloaded output operator to print the Expression's details
            errlists::ErrList evaluate(const ListVars& variableValues) const; // Function to evaluate the expression given a map of errList variable values 
            units::Unit getUnit(const ListVars& vars) const; // Function to get the unit of the expression result

        private:
            std::string expression;
            std::vector<std::string> variables;
            std::shared_ptr<Node> root; // Root node of the expression tree
            expression::Tree tree; // Expression tree constructed from the string representation of the expression
            units::Unit unit; // Unit of the expression result

            // Helper functions for parsing the expression
            void skipWhitespace(size_t& pos);
            bool eat(char c, size_t& pos);
            std::shared_ptr<Node> parseExpr(size_t& pos);
            std::shared_ptr<Node> parseTerm(size_t& pos);
            std::shared_ptr<Node> parseUnary(size_t& pos);
            std::shared_ptr<Node> parsePower(size_t& pos);
            std::shared_ptr<Node> parsePrimary(size_t& pos);
    };
    
}