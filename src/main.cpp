#include "common.h"
#include "lexer.h"
#include "parser.h"
#include "assembler.h"
#include "elf_writer.h"
#include "linker.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstring>

// Helper to read file contents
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

// Assembler mode
Result<void, Error> assemble(const std::string& input_file, const std::string& output_file) {
    // Read source
    auto source_result = read_file(input_file);
    if (source_result.is_err()) {
        return Result<void, Error>(source_result.err());
    }
    std::string source = source_result.ok();
    
    // Lexical analysis
    Lexer lexer(source);
    auto tokens_result = lexer.tokenize();
    if (tokens_result.is_err()) {
        return Result<void, Error>(tokens_result.err());
    }
    std::vector<Token> tokens = tokens_result.ok();
    
    // Parse
    Parser parser(tokens);
    auto lines_result = parser.parse();
    if (lines_result.is_err()) {
        return Result<void, Error>(lines_result.err());
    }
    std::vector<ParsedLine> lines = lines_result.ok();
    
    // Assemble (pass 1 and pass 2)
    Assembler assembler(lines);
    
    auto pass1_result = assembler.pass1();
    if (pass1_result.is_err()) {
        return Result<void, Error>(pass1_result.err());
    }
    
    auto pass2_result = assembler.pass2();
    if (pass2_result.is_err()) {
        return Result<void, Error>(pass2_result.err());
    }
    
    // Write object file
    auto write_result = ElfWriter::write_object_file(
        output_file,
        assembler.get_text_bytes(),
        assembler.get_data_bytes(),
        assembler.get_bss_size(),
        assembler.get_symbol_table(),
        assembler.get_relocation_table());
    
    if (write_result.is_err()) {
        return Result<void, Error>(write_result.err());
    }
    
    return Result<void, Error>(Error{"", 0, ""});  // Success
}

// Linker mode
Result<void, Error> link(const std::vector<std::string>& input_files, 
                         const std::string& output_file) {
    Linker linker;
    
    auto load_result = linker.load_object_files(input_files);
    if (load_result.is_err()) {
        return Result<void, Error>(load_result.err());
    }
    
    auto link_result = linker.link(output_file);
    if (link_result.is_err()) {
        return Result<void, Error>(link_result.err());
    }
    
    return Result<void, Error>(Error{"", 0, ""});  // Success
}

// Main CLI driver
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage:" << std::endl;
        std::cerr << "  helios-as <input.asm> -o <output.o>" << std::endl;
        std::cerr << "  helios-ld <file1.o> [file2.o ...] -o <output>" << std::endl;
        return 1;
    }
    
    std::string program_name = argv[0];
    bool is_assembler = program_name.find("helios-as") != std::string::npos;
    bool is_linker = program_name.find("helios-ld") != std::string::npos;
    
    if (!is_assembler && !is_linker) {
        // Guess based on file extension
        if (argc > 1 && std::string(argv[1]).find(".asm") != std::string::npos) {
            is_assembler = true;
        } else {
            is_linker = true;
        }
    }
    
    if (is_assembler) {
        // Assembler: helios-as <input.asm> -o <output.o>
        if (argc != 4 || strcmp(argv[2], "-o") != 0) {
            std::cerr << "Usage: helios-as <input.asm> -o <output.o>" << std::endl;
            return 1;
        }
        
        std::string input_file = argv[1];
        std::string output_file = argv[3];
        
        auto result = assemble(input_file, output_file);
        if (result.is_err()) {
            std::cerr << result.err().format() << std::endl;
            return 1;
        }
        
        std::cout << "Assembled " << input_file << " -> " << output_file << std::endl;
        return 0;
    } else {
        // Linker: helios-ld <file1.o> [file2.o ...] -o <output>
        std::vector<std::string> input_files;
        std::string output_file;
        
        for (int i = 1; i < argc; i++) {
            if (strcmp(argv[i], "-o") == 0) {
                if (i + 1 >= argc) {
                    std::cerr << "Error: -o requires output filename" << std::endl;
                    return 1;
                }
                output_file = argv[++i];
            } else {
                input_files.push_back(argv[i]);
            }
        }
        
        if (input_files.empty() || output_file.empty()) {
            std::cerr << "Usage: helios-ld <file1.o> [file2.o ...] -o <output>" << std::endl;
            return 1;
        }
        
        auto result = link(input_files, output_file);
        if (result.is_err()) {
            std::cerr << result.err().format() << std::endl;
            return 1;
        }
        
        std::cout << "Linked ";
        for (const auto& f : input_files) {
            std::cout << f << " ";
        }
        std::cout << "-> " << output_file << std::endl;
        return 0;
    }
}
