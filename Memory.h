#ifndef INTERPRETER_MEMORY_H
#define INTERPRETER_MEMORY_H

#include <map>
#include <stdexcept>
#include <string>

class Memory {
public:
    double get(const std::string& name) const {
        auto found = values.find(name);
        if (found == values.end()) {
            throw std::runtime_error("variable '" + name + "' is not defined");
        }
        return found->second;
    }

    void add(const std::string& name, double value) {
        if (values.count(name) > 0) {
            throw std::runtime_error("variable '" + name + "' already defined");
        }
        values[name] = value;
    }

private:
    std::map<std::string, double> values;
};

#endif //INTERPRETER_MEMORY_H
