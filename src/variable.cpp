#include <string>
#include <vector>
#include <variable.hpp>

namespace variable {
    Variable::Variable(const std::string& name, Value value) : name(name), value(value) {
        if (std::holds_alternative<double>(value)) {
            type = "double";
        } else if (std::holds_alternative<std::string>(value)) {
            type = "string";
        } else if (std::holds_alternative<errlists::ErrList>(value)) {
            type = "ErrList";
        } else if (std::holds_alternative<expression::Expression>(value)) {
            type = "Expression";
        } else {
            type = "unknown";
        }
    }
    Variable::Variable(const std::string& name, const std::string label, Value value) : name(name), label(label), value(value) {
        if (std::holds_alternative<double>(value)) {
            type = "double";
        } else if (std::holds_alternative<std::string>(value)) {
            type = "string";
        } else if (std::holds_alternative<errlists::ErrList>(value)) {
            type = "ErrList";
        } else if (std::holds_alternative<expression::Expression>(value)) {
            type = "Expression";
        } else {
            type = "unknown";
        }
    }

    std::string Variable::getName() const {
        return name;
    }

    std::string Variable::getType() const {
        return type;
    }

    const Variable::Value& Variable::getValue() const {
        return value;
    }
    std::string Variable::getLabel() const {
        return label;
    }

    std::ostream& operator<<(std::ostream& os, const Variable& var) {
        os << var.getName() << " (" << var.getType() << "): ";

        std::visit([&os](const auto& value) {
            using T = std::decay_t<decltype(value)>;
            if constexpr (std::is_same_v<T, double>) {
                os << value;
            } else if constexpr (std::is_same_v<T, std::string>) {
                os << value;
            } else if constexpr (std::is_same_v<T, errlists::ErrList>) {
                os << value;
            } else if constexpr (std::is_same_v<T, expression::Expression>) {
                os  << value.getExpression();
            }
        }, var.getValue());
        return os;
    }
}