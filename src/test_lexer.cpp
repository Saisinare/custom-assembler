#include "common.h"
#include "lexer.h"
#include <iostream>
#include <fstream>
#include <sstream>

Result<std::string, Error> read_file(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return Result<std::string, Error>(Error{"IO", 0,
            "Failed to open file: " + filename});
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return Result<std::string, Error>(buffer.str());
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: test_lexer <input.asm>" << std::endl;
        return 1;
    }
    
    // Read the input file
    auto source_result = read_file(argv[1]);
    if (source_result.is_err()) {
        std::cerr << source_result.err().format() << std::endl;
        return 1;
    }
    
    std::string source = source_result.ok();
    
    // Run the lexer
    Lexer lexer(source);
    auto tokens_result = lexer.tokenize();
    
    if (tokens_result.is_err()) {
        std::cerr << tokens_result.err().format() << std::endl;
        return 1;
    }
    
    std::vector<Token> tokens = tokens_result.ok();
    
    // Print the tokens
    std::cout << "=== TOKEN STREAM ===" << std::endl;
    for (const auto& token : tokens) {
        std::string type_str;
        switch (token.type) {
            case TokenType::MNEMONIC: type_str = "MNEMONIC"; break;
            case TokenType::REGISTER: type_str = "REGISTER"; break;
            case TokenType::DIRECTIVE: type_str = "DIRECTIVE"; break;
            case TokenType::INTEGER: type_str = "INTEGER"; break;
            case TokenType::STRING: type_str = "STRING"; break;
            case TokenType::IDENT: type_str = "IDENT"; break;
            case TokenType::COLON: type_str = "COLON"; break;
            case TokenType::COMMA: type_str = "COMMA"; break;
            case TokenType::LBRACKET: type_str = "LBRACKET"; break;
            case TokenType::RBRACKET: type_str = "RBRACKET"; break;
            case TokenType::PLUS: type_str = "PLUS"; break;
            case TokenType::STAR: type_str = "STAR"; break;
            case TokenType::DOLLAR: type_str = "DOLLAR"; break;
            case TokenType::NEWLINE: type_str = "NEWLINE"; break;
            case TokenType::EOF_TOKEN: type_str = "EOF"; break;
        }
        
        std::cout << "[Line " << token.line_number << "] " 
                  << type_str << ": \"" << token.text << "\"";
        if (token.type == TokenType::INTEGER) {
            std::cout << " (value=" << token.value << ")";
        }
        std::cout << std::endl;
    }
    
    std::cout << "\n=== TOKEN COUNT ===" << std::endl;
    std::cout << "Total tokens: " << tokens.size() << std::endl;
    
    return 0;
}
