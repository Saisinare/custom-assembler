#ifndef HELIOS_PARSER_H
#define HELIOS_PARSER_H

#include "common.h"

class Parser {
public:
    Parser(const std::vector<Token>& tokens);
    
    Result<std::vector<ParsedLine>, Error> parse();

private:
    std::vector<Token> tokens_;
    size_t pos_;
    
    Token peek(size_t offset = 0) const;
    Token consume();
    
    Result<ParsedLine, Error> parse_line();
    Result<Instruction, Error> parse_instruction();
    Result<Directive, Error> parse_directive();
    Result<std::vector<Operand>, Error> parse_operands();
    Result<Operand, Error> parse_operand();
};

#endif // HELIOS_PARSER_H
