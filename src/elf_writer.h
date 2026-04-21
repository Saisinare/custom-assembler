#ifndef HELIOS_ELF_WRITER_H
#define HELIOS_ELF_WRITER_H

#include "common.h"
#include <string>

class ElfWriter {
public:
    // Write a relocatable object file
    static Result<void, Error> write_object_file(
        const std::string& filename,
        const std::vector<uint8_t>& text_bytes,
        const std::vector<uint8_t>& data_bytes,
        uint64_t bss_size,
        const SymbolTable& symbol_table,
        const RelocationTable& relocations);
    
    // Write an executable file (for linker)
    static Result<void, Error> write_executable(
        const std::string& filename,
        const std::vector<uint8_t>& text_bytes,
        const std::vector<uint8_t>& data_bytes,
        uint64_t bss_size,
        const SymbolTable& symbol_table,
        uint64_t entry_point);
};

#endif // HELIOS_ELF_WRITER_H
