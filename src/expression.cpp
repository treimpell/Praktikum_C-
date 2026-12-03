#include <string>
#include <vector>
#include <expression.hpp>
#include <stdexcept>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <units.hpp>




namespace expression {
    std::vector<std::string> find_variables(const std::string& expr) {
        std::vector<std::string> found;
        const size_t n = expr.size();
        auto digit = [](char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; };
        auto start = [](char c) { return std::isalpha(static_cast<unsigned char>(c)) || c == '_' || c == '$'; };
        auto part  = [](char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '$'; };

        size_t i = 0;
        while (i < n) {
            char c = expr[i];
            if (c == '"' || c == '\'') {                       // skip text
                size_t j = expr.find(c, i + 1);
                if (j == std::string::npos) throw std::invalid_argument("unterminated quote");
                i = j + 1;
            } else if (digit(c) || (c == '.' && i + 1 < n && digit(expr[i + 1]))) {   // number
                i++;
                while (i < n) {
                    if (digit(expr[i]) || expr[i] == '.') i++;
                    else if ((expr[i] == 'e' || expr[i] == 'E') && i + 1 < n &&
                            (digit(expr[i + 1]) ||
                            ((expr[i + 1] == '+' || expr[i + 1] == '-') && i + 2 < n && digit(expr[i + 2]))))
                        i += 2;                                // exponent
                    else break;
                }
            } else if (start(c)) {                             // identifier
                size_t j = i;
                while (j < n && part(expr[j])) j++;
                size_t k = j;
                while (k < n && std::isspace(static_cast<unsigned char>(expr[k]))) k++;
                bool call = k < n && expr[k] == '(';
                bool attr = i > 0 && expr[i - 1] == '.';
                std::string word = expr.substr(i, j - i);
                if (!call && !attr && std::ranges::find(found.begin(), found.end(), word) == found.end())
                    found.push_back(word);
                i = j;
            } else {
                i++;
            }
        }
        return found;
    }

    using NodePtr = std::shared_ptr<Node>;
    class Number : public Node {
        double value;
    public:
        explicit Number(double v) : value(v) {}
        double evaluate(const Vars&) const override { return value; }
        void print(int depth) const override {
            for (int i = 0; i < depth; ++i) std::cout << "  ";
            std::cout << "Number Node: " << value << "\n";
        }
        double getValue() const { return value; }
        NodePtr derivative(const std::string& var) const override;
        units::Unit getUnit(const ListVars& vars) const override {
            return units::Unit(); // dimensionless
        }
    };

    class Binary : public Node {
        char op;
        NodePtr left, right;
    public:
        Binary(char o, NodePtr l, NodePtr r) : op(o), left(std::move(l)), right(std::move(r)) {}

        double evaluate(const Vars& variableValues) const override {
            double lval = left->evaluate(variableValues);
            double rval = right->evaluate(variableValues);
            switch (op) {
                case '+': return lval + rval;
                case '-': return lval - rval;
                case '*': return lval * rval;
                case '/': return lval / rval;
                case '^': return std::pow(lval, rval);
                default: throw std::invalid_argument("Unknown operator");
            }
        }
        void print(int depth) const override {
            for (int i = 0; i < depth; ++i) std::cout << "  ";
            std::cout << "Binary Node: '" << op << "'\n";
            if (left)  left->print(depth + 1);
            if (right) right->print(depth + 1);
        }
        NodePtr derivative(const std::string& var) const override;
        units::Unit getUnit(const ListVars& vars) const override {
            const units::Unit l = left->getUnit(vars);
            const units::Unit r = right->getUnit(vars);
            switch (op) {
                case '+':
                case '-':
                    if (l != r) throw std::invalid_argument("Units must match for addition/subtraction");
                    return l;
                case '*': return l * r;
                case '/': return l / r;
                case '^': {
                    if (r != units::Unit()) throw std::invalid_argument("Exponent must be dimensionless");
                    if (l == units::Unit()) return l;
                    const double p = right->evaluate({}); // throws if the exponent contains a variable
                    if (p == 0.5) return l.sqrt();
                    if (p != std::round(p) || std::abs(p) > 1000)
                        throw std::invalid_argument("Unsupported exponent for a unit");
                    return l.pow(static_cast<int>(p));
                }
                default: throw std::invalid_argument("Unknown operator");
            }
        }
    };

    
    class VarNode : public Node {
        std::string name;
    public:
        explicit VarNode(const std::string& n) : name(n) {}
        double evaluate(const Vars& variableValues) const override {
            auto it = variableValues.find(name);
            if (it == variableValues.end()) {
                throw std::invalid_argument("Variable not found in evaluation map: " + name);
            }
            return it->second;
        }
        void print(int depth) const override {
            for (int i = 0; i < depth; ++i) std::cout << "  ";
            std::cout << "Variable Node: " << name << "\n";
        }
        NodePtr derivative(const std::string& var) const override;
        units::Unit getUnit(const ListVars& vars) const override {
            auto it = vars.find(name);
            if (it == vars.end()) {
                throw std::invalid_argument("Variable not found: " + name);
            }
            return it->second.getUnit();
        }
    };

    using Fn = double (*)(double);
    const std::unordered_map<std::string, Fn> functions = {
        {"sin",  static_cast<Fn>(std::sin)},  {"cos",  static_cast<Fn>(std::cos)},
        {"tan",  static_cast<Fn>(std::tan)},  {"exp",  static_cast<Fn>(std::exp)},
        {"log",  static_cast<Fn>(std::log)},  {"sqrt", static_cast<Fn>(std::sqrt)},
        {"abs",  static_cast<Fn>(std::fabs)},
    };

    class FuncNode : public Node {
        std::string name;
        Fn fn;
        std::shared_ptr<Node> arg;
    public:
        FuncNode(std::string n, Fn f, std::shared_ptr<Node> a)
            : name(std::move(n)), fn(f), arg(std::move(a)) {}

        double evaluate(const Vars& variableValues) const override {
            return fn(arg->evaluate(variableValues));      // evaluate the argument, then apply the function
        }
        void print(int depth) const override {
            for (int i = 0; i < depth; ++i) std::cout << "  ";
            std::cout << "Function Node: " << name << "\n";
            if (arg) arg->print(depth + 1);
        }
        NodePtr derivative(const std::string& var) const override;
        units::Unit getUnit(const ListVars& vars) const override {
            const units::Unit u = arg->getUnit(vars);
            if (name == "sqrt") return u.sqrt();
            if (name == "abs") return u;
            if (u != units::Unit())
                throw std::invalid_argument(name + " needs a dimensionless argument");
            return units::Unit();
        }
    };
   
    void Expression::skipWhitespace(size_t& pos) {
        while (pos < expression.size() && std::isspace(static_cast<unsigned char>(expression[pos]))) {
            pos++;
        }
    }

    bool Expression::eat(char c, size_t& pos) {
        skipWhitespace(pos);
        if (pos < expression.size() && expression[pos] == c) {
            pos++;
            return true;
        }
        return false;
    }

    NodePtr Expression::makeTree() {
        size_t pos = 0;
        auto tree = parseExpr(pos);
        skipWhitespace(pos);
        if (pos != expression.size())
            throw std::invalid_argument(std::string("Unexpected '") + expression[pos] + "' at position " + std::to_string(pos));
        return tree;
    }

    NodePtr Expression::parseExpr(size_t& pos) { // expr = term (('+' | '-') term)*
        auto left = parseTerm(pos);
        while (true) {
            if (eat('+', pos)) {
                left = std::make_shared<Binary>('+', std::move(left), parseTerm(pos));
            } else if (eat('-', pos)) {
                left = std::make_shared<Binary>('-', std::move(left), parseTerm(pos));
            } else {
                break;
            }
        }
        return left;
    }

    NodePtr Expression::parseTerm(size_t& pos) { // term = unary (('*' | '/') unary)*
        auto left = parseUnary(pos);
        while (true) {
            if (eat('*', pos)) {
                left = std::make_shared<Binary>('*', std::move(left), parseUnary(pos));
            } else if (eat('/', pos)) {
                left = std::make_shared<Binary>('/', std::move(left), parseUnary(pos));
            } else {
                break;
            }
        }
        return left;    
    }

    NodePtr Expression::parseUnary(size_t& pos) {
        if (eat('-', pos)) {
            return std::make_shared<Binary>('*', std::make_shared<Number>(-1.0), parseUnary(pos));
        }
        if (eat('+', pos)) {
            return parseUnary(pos);
        }
        return parsePower(pos);
    }

    NodePtr Expression::parsePower(size_t& pos) {
        auto base = parsePrimary(pos);
        if (eat('^', pos)) {
            return std::make_shared<Binary>('^', std::move(base), parseUnary(pos));
        }
        return base;
    }

    NodePtr Expression::parsePrimary(size_t& pos) {
        skipWhitespace(pos);
        if (pos >= expression.size()) throw std::invalid_argument("Unexpected end of expression");
        char c = expression[pos];

        if (c == '(') {
            pos++;
            auto inner = parseExpr(pos);
            if (!eat(')', pos)) throw std::invalid_argument("Expected ')'");
            return inner;
        }
        if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
            size_t used = 0;
            double value = std::stod(expression.substr(pos), &used);
            pos += used;
            return std::make_shared<Number>(value);
        }
        if (std::isalpha(static_cast<unsigned char>(c)) || c == '_' || c == '$') {
            size_t start = pos;
            while (pos < expression.size() && (std::isalnum(static_cast<unsigned char>(expression[pos])) || expression[pos] == '_' || expression[pos] == '$')) {
                pos++;
            }
            std::string name = expression.substr(start, pos - start);

            if (eat('(', pos)) {                                   // name followed by '(' => function call
                auto f = functions.find(name);
                if (f == functions.end()) throw std::invalid_argument("Unknown function: " + name);
                auto arg = parseExpr(pos);                         // the argument is a complete expression
                if (!eat(')', pos)) throw std::invalid_argument("Expected ')' after argument of " + name);
                return std::make_shared<FuncNode>(name, f->second, std::move(arg));
            }
            return std::make_shared<VarNode>(name);
        }
        throw std::invalid_argument("Unexpected character in expression");
    }

    // Now the Tree class implementation

    Tree::Tree(std::shared_ptr<Node> root) : root(root) {}

    std::shared_ptr<Node> Tree::getRoot() const { return root; }
    std::shared_ptr<Node> Tree::derivative(const std::string& var) const { return root->derivative(var); }




    Expression::Expression(const std::string& expr) : expression(expr), variables(find_variables(expr)), root(makeTree()), tree(root) {}

    std::string Expression::getExpression() const {
        return expression;
    }

    std::vector<std::string> Expression::getVariables() const {
        return variables;
    }

    
    double Expression::evaluate(const Vars& variableValues) const {
        if (!root) {
            throw std::runtime_error("Expression tree is not constructed.");
        }
        return root->evaluate(variableValues);
    }

    void Expression::printTree() const {
        if (root) {
            root->print(0);
        } else {
            std::cout << "Empty Expression Tree\n";
        }
    }

    void Expression::printTree(const std::shared_ptr<Node>& node, int depth) const {
        if (node) {
            node->print(depth);
        }
    }

    units::Unit Expression::getUnit(const ListVars& vars) const {
        if (!root) {
            throw std::runtime_error("Expression tree is not constructed.");
        }
        return root->getUnit(vars);
    }

    std::ostream& operator<<(std::ostream& os, const Expression& expr) {
        os << "Expression: " << expr.getExpression() << "\n";
        os << "Variables: ";
        for (const auto& var : expr.getVariables()) {
            os << var << " ";
        }
        os << "\n";
        return os;
    }

    // Additional methods for derivative follow now:

    using NodePtr = std::shared_ptr<Node>;

    bool isNum(const NodePtr& n, double v) {
        auto p = std::dynamic_pointer_cast<Number>(n);
        return p && p->getValue() == v;                 // Number needs a getter or friend access
    }

    NodePtr num(double v) {
        return std::make_shared<Number>(v);
    }

    NodePtr add(NodePtr a, NodePtr b) {
        if (isNum(a, 0)) return b;
        if (isNum(b, 0)) return a;
        return std::make_shared<Binary>('+', a, b);
    }

    NodePtr sub(NodePtr a, NodePtr b) {
        if (isNum(b, 0)) return a;
        return std::make_shared<Binary>('-', a, b);
    }

    NodePtr mul(NodePtr a, NodePtr b) {
        if (isNum(a, 0) || isNum(b, 0)) return num(0);
        if (isNum(a, 1)) return b;
        if (isNum(b, 1)) return a;
        return std::make_shared<Binary>('*', a, b);
    }

    NodePtr dvd(NodePtr a, NodePtr b) {
        if (isNum(a, 0)) return num(0);
        return std::make_shared<Binary>('/', a, b);
    }

    NodePtr pw(NodePtr a, NodePtr b) {
        if (isNum(b, 0)) return num(1);
        if (isNum(b, 1)) return a;
        return std::make_shared<Binary>('^', a, b);
    }
    NodePtr func (const std::string& name, NodePtr arg) {
        return std::make_shared<FuncNode>(name, functions.at(name), arg); 
    }

    NodePtr Number::derivative(const std::string&) const { 
        return num(0); 
    }

    NodePtr VarNode::derivative(const std::string& var) const { 
        return num(name == var ? 1 : 0); 
    }

    NodePtr Binary::derivative(const std::string& var) const {
        NodePtr du = left->derivative(var);       // recursion: derivatives of the two children
        NodePtr dv = right->derivative(var);
        switch (op) {
            case '+': return add(du, dv);
            case '-': return sub(du, dv);
            case '*': return add(mul(du, right), mul(left, dv));                          // (uv)' = u'v + uv'
            case '/': return dvd(sub(mul(du, right), mul(left, dv)), pw(right, num(2)));  // (u/v)' = (u'v - uv')/v²
            case '^':
                if (auto n = std::dynamic_pointer_cast<Number>(right))                    // u^n, n constant
                    return mul(mul(num(n->getValue()), pw(left, num(n->getValue() - 1))), du);
                // general case: (u^v)' = u^v · (v' ln u + v u'/u)
                return mul(pw(left, right),
                        add(mul(dv, func("log", left)), dvd(mul(right, du), left)));
        }
        throw std::logic_error("unknown operator");
    }

    NodePtr FuncNode::derivative(const std::string& var) const {
        NodePtr outer;                                                                     // f'(arg)
        if      (name == "sin")  outer = func("cos", arg);
        else if (name == "cos")  outer = mul(num(-1), func("sin", arg));
        else if (name == "tan")  outer = dvd(num(1), pw(func("cos", arg), num(2)));
        else if (name == "exp")  outer = func("exp", arg);
        else if (name == "log")  outer = dvd(num(1), arg);
        else if (name == "sqrt") outer = dvd(num(1), mul(num(2), func("sqrt", arg)));
        else throw std::invalid_argument("no derivative for function: " + name);
        return mul(outer, arg->derivative(var));                                           // chain rule
    }

    errlists::ErrList Expression::evaluate(const ListVars& variableValues) const {
        if (!root) {
            throw std::runtime_error("Expression tree is not constructed.");
        }
        std::vector<std::string> relevantVariables = find_variables(expression);
        std::unordered_map<std::string, errlists::ErrList> filteredVariableValues;
        for (const auto& var : relevantVariables) {
            auto it = variableValues.find(var);
            if (it != variableValues.end()) {
                filteredVariableValues[var] = it->second;
            } else {
                throw std::invalid_argument("Variable " + var + " not found in evaluation map.");
            }
        }
        // Get the sizes of all ErrLists in the filteredVariableValues map
        std::vector<size_t> Ns;
        for (const auto& [name, errList] : filteredVariableValues) {
            Ns.push_back(errList.getValues().size());
        }
        size_t v = Ns.size();
        size_t n = 1;
        for (size_t i = 0; i < v; i++) {
            if (Ns[i] != 1 && Ns[i] != n) {
                if (n == 1) n = Ns[i];
                else throw std::invalid_argument("Incompatible sizes of ErrLists for evaluation.");
            }
        }
        // Replace the variables with only one set of values with lists of the same size as the other variables
        std::unordered_map<std::string, errlists::ErrList> expandedVariableValues;
        for (const auto& [name, errList] : filteredVariableValues) {
            if (errList.getValues().size() == 1) {
                std::vector<double> expandedValues(n, errList.getValues()[0]);
                std::vector<double> expandedErrors(n, errList.getErrors()[0]);
                expandedVariableValues[name] = errlists::ErrList(errList.getName(), errList.getLabel(), errList.getUnit(), expandedValues, expandedErrors);
            } else {
                expandedVariableValues[name] = errList;
            }
        }

        // Check, whether all variables in the expression are present in the variableValues map
        for (const auto& var : variables) {
            if (variableValues.find(var) == variableValues.end()) {
                throw std::invalid_argument("Variable " + var + " not found in evaluation map.");
            }
        }
        // Get the derivative of the expression tree with respect to each variable as an expression tree
        std::unordered_map<std::string, std::shared_ptr<Node>> derivatives;
        for (const auto& var : variables) {
            derivatives[var] = tree.derivative(var);
        }
        std::vector<double> resultValues(n);
        std::vector<double> resultErrors(n);
        for (size_t i = 0; i < n; i++) {
            // i goes through slices of the Errlists. 
            // Create a map of variable values for this slice
            Vars sliceVariableValues;
            Vars sliceVariableErrors;
            for (const auto& var : variables) {
                sliceVariableValues[var] = expandedVariableValues[var].getValues()[i];  
                sliceVariableErrors[var] = expandedVariableValues[var].getErrors()[i];
            }
            // Evaluate the expression tree for this slice
            double value = root->evaluate(sliceVariableValues);
            // Evaluate the derivatives for this slice and calculate the error using Gaussian error propagation
            double errorSquared = 0.0;
            for (const auto& var : variables) {
                double derivativeValue = derivatives[var]->evaluate(sliceVariableValues);
                double error = sliceVariableErrors[var];
                errorSquared += (derivativeValue * error) * (derivativeValue * error);
            }
            double error = std::sqrt(errorSquared);
            resultValues[i] = value;
            resultErrors[i] = error;
        }
        // Now the calculation for the unit of the result.
        units::Unit newUnit = getUnit(variableValues);


        std::string newName = expression;
        std::string newLabel = "";
        return errlists::ErrList(newName, newLabel, newUnit, resultValues, resultErrors);
    }
    
}