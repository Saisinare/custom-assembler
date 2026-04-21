#include "lexer.h"
#include <cctype>
#include <algorithm>
#include <set>

// ============================================================================
// Mnemonic and keyword tables
// ============================================================================
static const std::set<std::string> MNEMONICS = {
    // Data movement
    "mov", "push", "pop", "lea",
    // Arithmetic
    "add", "sub", "mul", "imul", "div", "idiv", "inc", "dec", "neg",
    // Bitwise
    "and", "or", "xor", "not", "shl", "shr",
    // Control flow
    "jmp", "je", "jne", "jl", "jg", "jle", "jge", "call", "ret",
    // Comparison
    "cmp", "test",
    // System
    "syscall",
};

static const std::set<std::string> DIRECTIVES = {
    "section", "global", "extern", "db", "dw", "dd", "dq",
    "resb", "resw", "resd", "resq", "equ",
};

static const std::set<std::string> REGISTERS = {
    // 64-bit
    "rax", "rbx", "rcx", "rdx", "rsi", "rdi", "rsp", "rbp",
    "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15",
    // 32-bit
    "eax", "ebx", "ecx", "edx", "esi", "edi", "esp", "ebp",
    "r8d", "r9d", "r10d", "r11d", "r12d", "r13d", "r14d", "r15d",
    // 16-bit
    "ax", "bx", "cx", "dx", "si", "di", "sp", "bp",
    "r8w", "r9w", "r10w", "r11w", "r12w", "r13w", "r14w", "r15w",
    // 8-bit
    "al", "ah", "bl", "bh", "cl", "ch", "dl", "dh",
    "sil", "dil", "spl", "bpl",
    "r8b", "r9b", "r10b", "r11b", "r12b", "r13b", "r14b", "r15b",
};

// ============================================================================
// Constructor
// ============================================================================
Lexer::Lexer(const std::string& source)
    : source_(source), pos_(0), line_number_(1) {}

// ============================================================================
// Character helpers
// ============================================================================
char Lexer::peek(size_t offset) const {
    if (pos_ + offset >= source_.size()) {
        return '\0';
    }
    return source_[pos_ + offset];
}

char Lexer::consume() {
    if (pos_ >= source_.size()) {
        return '\0';
    }
    char c = source_[pos_++];
    return c;
}

void Lexer::skip_whitespace_except_newline() {
    while (pos_ < source_.size()) {
        char c = peek();
        if (c == ' ' || c == '\t' || c == '\r') {
            consume();
        } else {
            break;
        }
    }
}

void Lexer::skip_comment() {
    if (peek() == ';') {
        while (pos_ < source_.size() && peek() != '\n') {
            consume();
        }
    }
}

bool Lexer::is_hex_digit(char c) const {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

bool Lexer::is_decimal_digit(char c) const {
    return c >= '0' && c <= '9';
}

bool Lexer::is_alpha(char c) const {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_' || c == '.';
}

bool Lexer::is_alnum(char c) const {
    return is_alpha(c) || is_decimal_digit(c);
}

// ============================================================================
// Keyword checking
// ============================================================================
bool Lexer::is_mnemonic(const std::string& s) {
    std::string lower = s;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return MNEMONICS.find(lower) != MNEMONICS.end();
}

bool Lexer::is_directive(const std::string& s) {
    std::string lower = s;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return DIRECTIVES.find(lower) != DIRECTIVES.end();
}

bool Lexer::is_register(const std::string& s) {
    std::string lower = s;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return REGISTERS.find(lower) != REGISTERS.end();
}

// ============================================================================
// Number parsing (decimal or hex)
// ============================================================================
Result<Token, Error> Lexer::read_number() {
    std::string num_str;
    int64_t value = 0;
    bool is_hex = false;
    
    // Check for hex prefix
    if (peek() == '0' && (peek(1) == 'x' || peek(1) == 'X')) {
        consume();  // 0
        consume();  // x
        is_hex = true;
        
        if (!is_hex_digit(peek())) {
            return Result<Token, Error>(Error{"Lexer", line_number_,
                "Invalid hex literal"});
        }
        
        while (is_hex_digit(peek())) {
            char c = consume();
            num_str += c;
            value = value * 16 + (c >= 'a' ? (c - 'a' + 10) : 
                                 c >= 'A' ? (c - 'A' + 10) : (c - '0'));
        }
    } else {
        // Decimal
        while (is_decimal_digit(peek())) {
            char c = consume();
            num_str += c;
            value = value * 10 + (c - '0');
        }
    }
    
    return Result<Token, Error>(Token(TokenType::INTEGER, value, line_number_));
}

// ============================================================================
// Identifier and mnemonic parsing
// ============================================================================
Result<Token, Error> Lexer::read_ident_or_mnemonic() {
    std::string ident;
    
    while (is_alnum(peek())) {
        ident += consume();
    }
    
    std::string lower = ident;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    
    if (is_mnemonic(lower)) {
        return Result<Token, Error>(Token(TokenType::MNEMONIC, lower, line_number_));
    } else if (is_register(lower)) {
        return Result<Token, Error>(Token(TokenType::REGISTER, lower, line_number_));
    } else if (is_directive(lower)) {
        return Result<Token, Error>(Token(TokenType::DIRECTIVE, lower, line_number_));
    } else {
        // Regular identifier (label, etc.)
        return Result<Token, Error>(Token(TokenType::IDENT, ident, line_number_));
    }
}

// ============================================================================
// String parsing
// ============================================================================
Result<Token, Error> Lexer::read_string() {
    consume();  // opening quote
    std::string str;
    
    while (pos_ < source_.size() && peek() != '"') {
        if (peek() == '\n') {
            return Result<Token, Error>(Error{"Lexer", line_number_,
                "Unterminated string literal"});
        }
        if (peek() == '\\' && peek(1) == 'n') {
            consume();
            consume();
            str += '\n';
        } else if (peek() == '\\' && peek(1) == 't') {
            consume();
            consume();
            str += '\t';
        } else if (peek() == '\\' && peek(1) == 'r') {
            consume();
            consume();
            str += '\r';
        } else if (peek() == '\\' && peek(1) == '\\') {
            consume();
            consume();
            str += '\\';
        } else if (peek() == '\\' && peek(1) == '"') {
            consume();
            consume();
            str += '"';
        } else {
            str += consume();
        }
    }
    
    if (peek() != '"') {
        return Result<Token, Error>(Error{"Lexer", line_number_,
            "Unterminated string literal"});
    }
    consume();  // closing quote
    
    return Result<Token, Error>(Token(TokenType::STRING, str, line_number_));
}

// ============================================================================
// Next token
// ============================================================================
Result<Token, Error> Lexer::next_token() {
    skip_whitespace_except_newline();
    skip_comment();
    skip_whitespace_except_newline();
    
    if (pos_ >= source_.size()) {
        return Result<Token, Error>(Token(TokenType::EOF_TOKEN, "", line_number_));
    }
    
    char c = peek();
    
    // Newline
    if (c == '\n') {
        consume();
        line_number_++;
        return Result<Token, Error>(Token(TokenType::NEWLINE, "", line_number_ - 1));
    }
    
    // String
    if (c == '"') {
        return read_string();
    }
    
    // Semicolon (comment start) - skip the whole line
    if (c == ';') {
        skip_comment();
        return next_token();  // Get next token after comment
    }
    
    // Numbers
    if (is_decimal_digit(c) || (c == '0' && (peek(1) == 'x' || peek(1) == 'X'))) {
        return read_number();
    }
    
    // Identifiers, mnemonics, keywords, registers
    if (is_alpha(c)) {
        return read_ident_or_mnemonic();
    }
    
    // Single-character tokens
    if (c == ':') {
        consume();
        return Result<Token, Error>(Token(TokenType::COLON, ":", line_number_));
    }
    if (c == ',') {
        consume();
        return Result<Token, Error>(Token(TokenType::COMMA, ",", line_number_));
    }
    if (c == '[') {
        consume();
        return Result<Token, Error>(Token(TokenType::LBRACKET, "[", line_number_));
    }
    if (c == ']') {
        consume();
        return Result<Token, Error>(Token(TokenType::RBRACKET, "]", line_number_));
    }
    if (c == '+') {
        consume();
        return Result<Token, Error>(Token(TokenType::PLUS, "+", line_number_));
    }
    if (c == '*') {
        consume();
        return Result<Token, Error>(Token(TokenType::STAR, "*", line_number_));
    }
    if (c == '$') {
        consume();
        return Result<Token, Error>(Token(TokenType::DOLLAR, "$", line_number_));
    }
    
    // Unknown character
    return Result<Token, Error>(Error{"Lexer", line_number_,
        std::string("Unknown character: ") + c});
}

// ============================================================================
// Main tokenize method
// ============================================================================
Result<std::vector<Token>, Error> Lexer::tokenize() {
    std::vector<Token> tokens;
    
    while (true) {
        auto result = next_token();
        
        if (result.is_err()) {
            return Result<std::vector<Token>, Error>(result.err());
        }
        
        Token token = result.ok();
        tokens.push_back(token);
        
        if (token.type == TokenType::EOF_TOKEN) {
            break;
        }
    }
    
    return Result<std::vector<Token>, Error>(tokens);
}
