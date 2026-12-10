#include "TreeBuilder.h"
#include <stdexcept>
#include <string>

void TreeBuilder::fail(const std::string& expected) {
    std::string found = current().type == PieceType::END ? "end of line" : "'" + current().text + "'";
    throw std::runtime_error("expected " + expected + ", got " + found);
}

void TreeBuilder::expect(PieceType type, const std::string& text) {
    if (current().type != type) fail(text);
    advance();
}

NodePtr TreeBuilder::build() {
    NodePtr node = buildExpression();
    expect(PieceType::END, "end of line");
    return node;
}

NodePtr TreeBuilder::buildExpression() {
    NodePtr left = buildTerm();

    while (current().type == PieceType::PLUS || current().type == PieceType::MINUS) {
        char op = current().text[0];
        advance();
        NodePtr right = buildTerm();
        left = std::make_shared<OperationNode>(op, left, right);
    }

    return left;
}

NodePtr TreeBuilder::buildTerm() {
    NodePtr left = buildFactor();

    while (current().type == PieceType::MULTIPLY || current().type == PieceType::DIVIDE) {
        char op = current().text[0];
        advance();
        NodePtr right = buildFactor();
        left = std::make_shared<OperationNode>(op, left, right);
    }

    return left;
}

NodePtr TreeBuilder::buildFactor() {
    Piece piece = current();

    if (piece.type == PieceType::NUMBER) {
        advance();
        try {
            return std::make_shared<NumberNode>(std::stod(piece.text));
        } catch (const std::out_of_range&) {
            throw std::runtime_error("number is out of range");
        }
    }

    if (piece.type == PieceType::MINUS) {
        advance();
        // -x is calculated as 0 - x
        return std::make_shared<OperationNode>('-', std::make_shared<NumberNode>(0), buildFactor());
    }

    if (piece.type == PieceType::OPEN_PAREN) {
        advance();
        NodePtr node = buildExpression();
        expect(PieceType::CLOSE_PAREN, "')'");
        return node;
    }

    if (piece.type == PieceType::IDENTIFIER) {
        advance();
        if (current().type == PieceType::OPEN_PAREN) {
            advance();
            std::vector<NodePtr> arguments;
            if (current().type != PieceType::CLOSE_PAREN) {
                arguments.push_back(buildExpression());
                while (current().type == PieceType::COMMA) {
                    advance();
                    arguments.push_back(buildExpression());
                }
            }
            expect(PieceType::CLOSE_PAREN, "')'");
            return std::make_shared<FunctionCallNode>(piece.text, arguments);
        }
        return std::make_shared<VariableNode>(piece.text);
    }

    fail("a number, a name or '('");
}
