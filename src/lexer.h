#ifndef HELIOS_LEXER_H
#define HELIOS_LEXER_H

#include "common.h"

class Lexer {
public:
    Lexer(const std::string& source);
    
    // Tokenize the source and return token stream
    Result<std::vector<Token>, Error> tokenize();

private:
    std::string source_;
    size_t pos_;
    int line_number_;
    
    // Helper methods
    char peek(size_t offset = 0) const;
    char consume();
    void skip_whitespace_except_newline();
    void skip_comment();
    
    Result<Token, Error> next_token();
    Result<Token, Error> read_number();
    Result<Token, Error> read_ident_or_mnemonic();
    Result<Token, Error> read_string();
    
    bool is_hex_digit(char c) const;
    bool is_decimal_digit(char c) const;
    bool is_alpha(char c) const;
    bool is_alnum(char c) const;
    
    static bool is_mnemonic(const std::string& s);
    static bool is_directive(const std::string& s);
    static bool is_register(const std::string& s);
};

#endif // HELIOS_LEXER_H
