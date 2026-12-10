#include "Splitter.h"
#include <cctype>
#include <stdexcept>

// The <cctype> functions accept only unsigned char values, a negative char is undefined behaviour.
static bool isDigit(char c) { return std::isdigit(static_cast<unsigned char>(c)); }
static bool isLetter(char c) { return std::isalpha(static_cast<unsigned char>(c)); }
static bool isSpace(char c) { return std::isspace(static_cast<unsigned char>(c)); }

Piece Splitter::readNumber(const std::string& line, size_t& pos) {
    size_t start = pos;
    while (pos < line.size() && (isDigit(line[pos]) || line[pos] == '.')) {
        pos++;
    }
    std::string text = line.substr(start, pos - start);
    if (text.find('.') != text.rfind('.')) {
        throw std::runtime_error("invalid number '" + text + "'");
    }
    return Piece(PieceType::NUMBER, text);
}

Piece Splitter::readName(const std::string& line, size_t& pos) {
    size_t start = pos;
    while (pos < line.size() && (isLetter(line[pos]) || isDigit(line[pos]) || line[pos] == '_')) {
        pos++;
    }
    std::string text = line.substr(start, pos - start);
    return Piece(PieceType::IDENTIFIER, text);
}

std::vector<Piece> Splitter::split(const std::string& line) {
    std::vector<Piece> pieces;
    size_t pos = 0;
    while (pos < line.size()) {
        char c = line[pos];
        if (isSpace(c)) {
            pos++;
            continue;
        }
        if (isDigit(c)) {
            pieces.push_back(readNumber(line, pos));
            continue;
        }
        if (isLetter(c)) {
            pieces.push_back(readName(line, pos));
            continue;
        }
        switch (c) {
            case '+': pieces.push_back(Piece(PieceType::PLUS, "+")); break;
            case '-': pieces.push_back(Piece(PieceType::MINUS, "-")); break;
            case '*': pieces.push_back(Piece(PieceType::MULTIPLY, "*")); break;
            case '/': pieces.push_back(Piece(PieceType::DIVIDE, "/")); break;
            case '(': pieces.push_back(Piece(PieceType::OPEN_PAREN, "(")); break;
            case ')': pieces.push_back(Piece(PieceType::CLOSE_PAREN, ")")); break;
            case ',': pieces.push_back(Piece(PieceType::COMMA, ",")); break;
            case '=': pieces.push_back(Piece(PieceType::ASSIGN, "=")); break;
            default:
                throw std::runtime_error("unexpected character at position " + std::to_string(pos + 1));
        }
        pos++;
    }
    pieces.push_back(Piece(PieceType::END, ""));
    return pieces;
}
