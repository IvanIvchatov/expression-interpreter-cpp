
#ifndef INTERPRETER_TREEBUILDER_H
#define INTERPRETER_TREEBUILDER_H

#include <string>
#include <vector>
#include "Piece.h"
#include "Node.h"

class TreeBuilder {
public:
    TreeBuilder(std::vector<Piece> pieces) : pieces(std::move(pieces)), pos(0) {}

    // Builds the tree of the whole line, anything left after the expression is an error.
    NodePtr build();

private:
    std::vector<Piece> pieces;
    size_t pos;

    Piece& current() { return pieces[pos]; }
    void advance() { pos++; }
    void expect(PieceType type, const std::string& text);
    [[noreturn]] void fail(const std::string& expected);

    NodePtr buildExpression();
    NodePtr buildTerm();
    NodePtr buildFactor();
};

#endif //INTERPRETER_TREEBUILDER_H
