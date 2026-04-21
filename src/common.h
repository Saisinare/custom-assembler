#ifndef HELIOS_COMMON_H
#define HELIOS_COMMON_H

#include <cstdint>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <variant>
#include <optional>

// ============================================================================
// Result type for error handling
// ============================================================================
template<typename T, typename E>
class Result {
public:
    explicit Result(const T& value) : data_(value), is_ok_(true) {}
    explicit Result(const E& error) : error_(error), is_ok_(false) {}
    
    bool is_ok() const { return is_ok_; }
    bool is_err() const { return !is_ok_; }
    
    T& ok() { return std::get<T>(data_); }
    const T& ok() const { return std::get<T>(data_); }
    
    E& err() { return error_; }
    const E& err() const { return error_; }

private:
    std::variant<T, std::monostate> data_;
    E error_;
    bool is_ok_;
};

// ============================================================================
// Error reporting
// ============================================================================
struct Error {
    std::string stage;
    int line_number;
    std::string message;
    
    std::string format() const {
        return "[" + stage + "] Error at line " + std::to_string(line_number) + 
               ": " + message;
    }
};

// ============================================================================
// Token types and Token struct
// ============================================================================
enum class TokenType {
    // Keywords
    MNEMONIC,      // mov, add, sub, etc.
    REGISTER,      // rax, rbx, etc.
    DIRECTIVE,     // section, global, extern, db, dw, dd, dq, resb, resw, resd, resq, equ
    
    // Literals
    INTEGER,       // 123, 0xFF
    STRING,        // "hello"
    
    // Identifiers
    IDENT,         // label names, section names
    
    // Punctuation
    COLON,         // :
    COMMA,         // ,
    LBRACKET,      // [
    RBRACKET,      // ]
    PLUS,          // +
    STAR,          // *
    DOLLAR,        // $
    
    // Special
    NEWLINE,
    EOF_TOKEN,
};

struct Token {
    TokenType type;
    std::string text;
    int64_t value;      // for INTEGER tokens
    int line_number;
    
    Token() : type(TokenType::EOF_TOKEN), text(""), value(0), line_number(0) {}
    Token(TokenType t, const std::string& txt, int line)
        : type(t), text(txt), value(0), line_number(line) {}
    Token(TokenType t, int64_t val, int line)
        : type(t), text(std::to_string(val)), value(val), line_number(line) {}
};

// ============================================================================
// Register and operand types
// ============================================================================
enum class RegisterName {
    RAX, RBX, RCX, RDX, RSI, RDI, RSP, RBP,
    R8, R9, R10, R11, R12, R13, R14, R15,
    // 32-bit variants
    EAX, EBX, ECX, EDX, ESI, EDI, ESP, EBP,
    R8D, R9D, R10D, R11D, R12D, R13D, R14D, R15D,
    // 16-bit variants
    AX, BX, CX, DX, SI, DI, SP, BP,
    R8W, R9W, R10W, R11W, R12W, R13W, R14W, R15W,
    // 8-bit variants
    AL, AH, BL, BH, CL, CH, DL, DH,
    SIL, DIL, SPL, BPL,
    R8B, R9B, R10B, R11B, R12B, R13B, R14B, R15B,
};

// Get register encoding (0-15) and size (8, 16, 32, 64)
struct RegisterInfo {
    uint8_t encoding;  // 0-15
    uint8_t size;      // 8, 16, 32, or 64
};

RegisterInfo get_register_info(RegisterName reg);
std::optional<RegisterName> string_to_register(const std::string& s);
std::string register_to_string(RegisterName reg);

// ============================================================================
// Operand types
// ============================================================================
struct RegisterOperand {
    RegisterName reg;
    uint8_t size;  // 8, 16, 32, or 64
};

struct ImmediateOperand {
    int64_t value;
    uint8_t size;  // 8, 16, 32, or 64 (for validation during encoding)
};

struct MemoryOperand {
    std::optional<RegisterName> base;      // [base]
    std::optional<RegisterName> index;     // [base + index*scale]
    uint8_t scale;                         // 1, 2, 4, 8
    int64_t displacement;                  // [base + disp]
};

struct LabelOperand {
    std::string name;
};

using Operand = std::variant<RegisterOperand, ImmediateOperand, MemoryOperand, LabelOperand>;

// ============================================================================
// Parsed line types
// ============================================================================
struct LabelDef {
    std::string name;
    int line_number;
};

struct Instruction {
    std::string mnemonic;  // movlower case
    std::vector<Operand> operands;
    int line_number;
};

struct Directive {
    std::string name;  // "section", "global", "extern", "db", "dw", etc.
    std::vector<std::string> args;  // args as strings
    std::vector<int64_t> data;      // for db/dw/dd/dq
    int line_number;
};

struct BlankLine {
    int line_number;
};

using ParsedLine = std::variant<LabelDef, Instruction, Directive, BlankLine>;

// ============================================================================
// Symbol table
// ============================================================================
enum class SymbolBinding {
    LOCAL,
    GLOBAL,
    EXTERN,
};

enum class SymbolType {
    NOTYPE,
    OBJECT,
    FUNC,
};

struct Symbol {
    std::string name;
    uint8_t binding;  // SymbolBinding
    uint8_t type;     // SymbolType
    std::string section;  // ".text", ".data", ".bss", or "" for EXTERN/ABSOLUTE
    uint64_t offset;      // offset within section
    uint64_t size;        // size in bytes
    bool is_absolute;     // for equ constants
    int line_number;      // where symbol was defined
};

using SymbolTable = std::unordered_map<std::string, Symbol>;

// ============================================================================
// Relocation
// ============================================================================
enum class RelocationType {
    R_X86_64_64,      // absolute 64-bit
    R_X86_64_PC32,    // PC-relative 32-bit
    R_X86_64_PLT32,   // treat same as PC32
    R_X86_64_32,      // absolute 32-bit
};

struct Relocation {
    std::string section;           // which section this applies to
    uint64_t offset;               // offset within section
    std::string symbol_name;       // which symbol to relocate
    RelocationType type;
    int64_t addend;
};

using RelocationTable = std::vector<Relocation>;

// ============================================================================
// Section data
// ============================================================================
struct Section {
    std::vector<uint8_t> bytes;
    uint64_t alignment;
};

// ============================================================================
// Object file representation (for linker input)
// ============================================================================
struct ObjectFile {
    std::string filename;
    std::unordered_map<std::string, Section> sections;  // ".text", ".data", ".bss", etc.
    std::vector<Symbol> symbols;
    std::vector<Relocation> relocations;
};

#endif // HELIOS_COMMON_H
