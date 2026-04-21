#include "parser.h"

Parser::Parser(const std::vector<Token>& tokens)
    : tokens_(tokens), pos_(0) {}

Token Parser::peek(size_t offset) const {
    if (pos_ + offset >= tokens_.size()) {
        return Token(TokenType::EOF_TOKEN, "", 0);
    }
    return tokens_[pos_ + offset];
}

Token Parser::consume() {
    if (pos_ >= tokens_.size()) {
        return Token(TokenType::EOF_TOKEN, "", 0);
    }
    return tokens_[pos_++];
}

Result<std::vector<ParsedLine>, Error> Parser::parse() {
    // TODO: Implement parser
    std::vector<ParsedLine> lines;
    return Result<std::vector<ParsedLine>, Error>(lines);
}

Result<ParsedLine, Error> Parser::parse_line() {
    return Result<ParsedLine, Error>(BlankLine{0});
}

Result<Instruction, Error> Parser::parse_instruction() {
    return Result<Instruction, Error>(Error{"Parser", 0, "Not implemented"});
}

Result<Directive, Error> Parser::parse_directive() {
    return Result<Directive, Error>(Error{"Parser", 0, "Not implemented"});
}

Result<std::vector<Operand>, Error> Parser::parse_operands() {
    std::vector<Operand> operands;
    return Result<std::vector<Operand>, Error>(operands);
}

Result<Operand, Error> Parser::parse_operand() {
    return Result<Operand, Error>(Error{"Parser", 0, "Not implemented"});
}
