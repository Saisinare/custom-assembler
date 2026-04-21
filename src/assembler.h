#ifndef HELIOS_ASSEMBLER_H
#define HELIOS_ASSEMBLER_H

#include "common.h"

class Assembler {
public:
    Assembler(const std::vector<ParsedLine>& lines);
    
    Result<void, Error> pass1();
    Result<void, Error> pass2();
    
    const SymbolTable& get_symbol_table() const { return symbol_table_; }
    const RelocationTable& get_relocation_table() const { return relocations_; }
    const std::vector<uint8_t>& get_text_bytes() const { return text_bytes_; }
    const std::vector<uint8_t>& get_data_bytes() const { return data_bytes_; }
    uint64_t get_bss_size() const { return bss_size_; }

private:
    std::vector<ParsedLine> lines_;
    SymbolTable symbol_table_;
    RelocationTable relocations_;
    std::vector<uint8_t> text_bytes_;
    std::vector<uint8_t> data_bytes_;
    uint64_t bss_size_;
    
    std::unordered_map<std::string, uint64_t> section_lcs_;  // location counters
};

#endif // HELIOS_ASSEMBLER_H
