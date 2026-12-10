#ifndef INTERPRETER_PIECE_H
#define INTERPRETER_PIECE_H

#include <string>
#include <utility>

enum class PieceType {
    NUMBER,
    IDENTIFIER,
    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,
    OPEN_PAREN,
    CLOSE_PAREN,
    COMMA,
    ASSIGN,
    END
};

struct Piece {
    PieceType type;
    std::string text;

    Piece(PieceType type, std::string text)
        : type(type), text(std::move(text)) {}
};

#endif //INTERPRETER_PIECE_H
