#ifndef INTERPRETER_NODE_H
#define INTERPRETER_NODE_H

#include <string>
#include <vector>
#include <memory>
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include "Memory.h"

class Node {
public:
    virtual double calculate(const Memory& memory) = 0;
    virtual ~Node() = default;
};

using NodePtr = std::shared_ptr<Node>;

class NumberNode : public Node {
public:
    double value;
    NumberNode(double value) : value(value) {}
    double calculate(const Memory&) override {
        return value;
    }
};

class VariableNode : public Node {
public:
    std::string name;
    VariableNode(std::string name) : name(name) {}
    double calculate(const Memory& memory) override {
        return memory.get(name);
    }
};

class OperationNode : public Node {
public:
    char op;
    NodePtr left, right;
    OperationNode(char op, NodePtr left, NodePtr right)
        : op(op), left(left), right(right) {}

    double calculate(const Memory& memory) override {
        double l = left->calculate(memory);
        double r = right->calculate(memory);
        switch (op) {
            case '+': return l + r;
            case '-': return l - r;
            case '*': return l * r;
            case '/':
                if (r == 0) throw std::runtime_error("division by zero");
                return l / r;
        }
        throw std::logic_error("unknown operation");
    }
};

class FunctionCallNode : public Node {
public:
    std::string name;
    std::vector<NodePtr> arguments;
    FunctionCallNode(std::string name, std::vector<NodePtr> arguments)
        : name(name), arguments(arguments) {
        size_t expected = argumentCount(name);
        if (arguments.size() != expected) {
            throw std::runtime_error("function '" + name + "' expects " + std::to_string(expected)
                + " argument(s), got " + std::to_string(arguments.size()));
        }
    }

    double calculate(const Memory& memory) override {
        std::vector<double> values;
        for (auto& argument : arguments) {
            values.push_back(argument->calculate(memory));
        }

        if (name == "pow")  return std::pow(values[0], values[1]);
        if (name == "abs")  return std::fabs(values[0]);
        if (name == "max")  return std::max(values[0], values[1]);
        if (name == "min")  return std::min(values[0], values[1]);

        throw std::logic_error("function '" + name + "' is not implemented");
    }

private:
    static size_t argumentCount(const std::string& name) {
        if (name == "abs") return 1;
        if (name == "pow" || name == "max" || name == "min") return 2;
        throw std::runtime_error("unknown function '" + name + "'");
    }
};

#endif //INTERPRETER_NODE_H
