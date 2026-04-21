#include "assembler.h"

Assembler::Assembler(const std::vector<ParsedLine>& lines)
    : lines_(lines), bss_size_(0) {
    section_lcs_[".text"] = 0;
    section_lcs_[".data"] = 0;
}

Result<void, Error> Assembler::pass1() {
    // TODO: Implement pass 1
    return Result<void, Error>(Error{"Assembler", 0, "Not implemented"});
}

Result<void, Error> Assembler::pass2() {
    // TODO: Implement pass 2
    return Result<void, Error>(Error{"Assembler", 0, "Not implemented"});
}
