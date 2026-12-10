#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include "Splitter.h"
#include "TreeBuilder.h"
#include "Node.h"
#include "Memory.h"

// The parser is recursive, so an endless "((((..." would overflow the stack.
const size_t MAX_LINE_LENGTH = 1000;

double calculate(const std::vector<Piece>& pieces, const Memory& memory) {
    TreeBuilder builder(pieces);
    double result = builder.build()->calculate(memory);
    if (!std::isfinite(result)) {
        throw std::runtime_error("the result is not a finite number");
    }
    return result;
}

// var <name> = <expression>
void declareVariable(const std::vector<Piece>& pieces, Memory& memory) {
    // The last piece is always END, so pieces[2] exists whenever pieces[1] is a name.
    if (pieces[1].type != PieceType::IDENTIFIER || pieces[1].text == "var"
        || pieces[2].type != PieceType::ASSIGN) {
        throw std::runtime_error("expected: var <name> = <expression>");
    }
    std::vector<Piece> expression(pieces.begin() + 3, pieces.end());
    memory.add(pieces[1].text, calculate(expression, memory));
}

void execute(const std::string& line, Memory& memory) {
    if (line.size() > MAX_LINE_LENGTH) {
        throw std::runtime_error("the line is longer than " + std::to_string(MAX_LINE_LENGTH) + " characters");
    }

    Splitter splitter;
    std::vector<Piece> pieces = splitter.split(line);
    if (pieces[0].type == PieceType::END) return;

    if (pieces[0].type == PieceType::IDENTIFIER && pieces[0].text == "var") {
        declareVariable(pieces, memory);
    } else {
        std::cout << calculate(pieces, memory) << std::endl;
    }
}

int main() {
    Memory memory;
    std::string line;
    std::cout << std::setprecision(15);

    while (std::getline(std::cin, line)) {
        if (line == "exit" || line == "quit") break;

        try {
            execute(line, memory);
        } catch (const std::runtime_error& error) {
            std::cout << "Error: " << error.what() << std::endl;
        }
    }

    return 0;
}
