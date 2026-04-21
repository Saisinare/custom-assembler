#include "common.h"
#include <algorithm>

RegisterInfo get_register_info(RegisterName reg) {
    switch (reg) {
        // 64-bit
        case RegisterName::RAX: return {0, 64};
        case RegisterName::RBX: return {3, 64};
        case RegisterName::RCX: return {1, 64};
        case RegisterName::RDX: return {2, 64};
        case RegisterName::RSI: return {6, 64};
        case RegisterName::RDI: return {7, 64};
        case RegisterName::RSP: return {4, 64};
        case RegisterName::RBP: return {5, 64};
        case RegisterName::R8:  return {8, 64};
        case RegisterName::R9:  return {9, 64};
        case RegisterName::R10: return {10, 64};
        case RegisterName::R11: return {11, 64};
        case RegisterName::R12: return {12, 64};
        case RegisterName::R13: return {13, 64};
        case RegisterName::R14: return {14, 64};
        case RegisterName::R15: return {15, 64};
        
        // 32-bit
        case RegisterName::EAX: return {0, 32};
        case RegisterName::EBX: return {3, 32};
        case RegisterName::ECX: return {1, 32};
        case RegisterName::EDX: return {2, 32};
        case RegisterName::ESI: return {6, 32};
        case RegisterName::EDI: return {7, 32};
        case RegisterName::ESP: return {4, 32};
        case RegisterName::EBP: return {5, 32};
        case RegisterName::R8D: return {8, 32};
        case RegisterName::R9D: return {9, 32};
        case RegisterName::R10D: return {10, 32};
        case RegisterName::R11D: return {11, 32};
        case RegisterName::R12D: return {12, 32};
        case RegisterName::R13D: return {13, 32};
        case RegisterName::R14D: return {14, 32};
        case RegisterName::R15D: return {15, 32};
        
        // 16-bit
        case RegisterName::AX: return {0, 16};
        case RegisterName::BX: return {3, 16};
        case RegisterName::CX: return {1, 16};
        case RegisterName::DX: return {2, 16};
        case RegisterName::SI: return {6, 16};
        case RegisterName::DI: return {7, 16};
        case RegisterName::SP: return {4, 16};
        case RegisterName::BP: return {5, 16};
        case RegisterName::R8W: return {8, 16};
        case RegisterName::R9W: return {9, 16};
        case RegisterName::R10W: return {10, 16};
        case RegisterName::R11W: return {11, 16};
        case RegisterName::R12W: return {12, 16};
        case RegisterName::R13W: return {13, 16};
        case RegisterName::R14W: return {14, 16};
        case RegisterName::R15W: return {15, 16};
        
        // 8-bit
        case RegisterName::AL: return {0, 8};
        case RegisterName::AH: return {4, 8};
        case RegisterName::BL: return {3, 8};
        case RegisterName::BH: return {7, 8};
        case RegisterName::CL: return {1, 8};
        case RegisterName::CH: return {5, 8};
        case RegisterName::DL: return {2, 8};
        case RegisterName::DH: return {6, 8};
        case RegisterName::SIL: return {6, 8};
        case RegisterName::DIL: return {7, 8};
        case RegisterName::SPL: return {4, 8};
        case RegisterName::BPL: return {5, 8};
        case RegisterName::R8B: return {8, 8};
        case RegisterName::R9B: return {9, 8};
        case RegisterName::R10B: return {10, 8};
        case RegisterName::R11B: return {11, 8};
        case RegisterName::R12B: return {12, 8};
        case RegisterName::R13B: return {13, 8};
        case RegisterName::R14B: return {14, 8};
        case RegisterName::R15B: return {15, 8};
    }
    return {0, 0};  // Should never reach here
}

std::optional<RegisterName> string_to_register(const std::string& s) {
    std::string lower = s;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    
    // 64-bit
    if (lower == "rax") return RegisterName::RAX;
    if (lower == "rbx") return RegisterName::RBX;
    if (lower == "rcx") return RegisterName::RCX;
    if (lower == "rdx") return RegisterName::RDX;
    if (lower == "rsi") return RegisterName::RSI;
    if (lower == "rdi") return RegisterName::RDI;
    if (lower == "rsp") return RegisterName::RSP;
    if (lower == "rbp") return RegisterName::RBP;
    if (lower == "r8") return RegisterName::R8;
    if (lower == "r9") return RegisterName::R9;
    if (lower == "r10") return RegisterName::R10;
    if (lower == "r11") return RegisterName::R11;
    if (lower == "r12") return RegisterName::R12;
    if (lower == "r13") return RegisterName::R13;
    if (lower == "r14") return RegisterName::R14;
    if (lower == "r15") return RegisterName::R15;
    
    // 32-bit
    if (lower == "eax") return RegisterName::EAX;
    if (lower == "ebx") return RegisterName::EBX;
    if (lower == "ecx") return RegisterName::ECX;
    if (lower == "edx") return RegisterName::EDX;
    if (lower == "esi") return RegisterName::ESI;
    if (lower == "edi") return RegisterName::EDI;
    if (lower == "esp") return RegisterName::ESP;
    if (lower == "ebp") return RegisterName::EBP;
    if (lower == "r8d") return RegisterName::R8D;
    if (lower == "r9d") return RegisterName::R9D;
    if (lower == "r10d") return RegisterName::R10D;
    if (lower == "r11d") return RegisterName::R11D;
    if (lower == "r12d") return RegisterName::R12D;
    if (lower == "r13d") return RegisterName::R13D;
    if (lower == "r14d") return RegisterName::R14D;
    if (lower == "r15d") return RegisterName::R15D;
    
    // 16-bit
    if (lower == "ax") return RegisterName::AX;
    if (lower == "bx") return RegisterName::BX;
    if (lower == "cx") return RegisterName::CX;
    if (lower == "dx") return RegisterName::DX;
    if (lower == "si") return RegisterName::SI;
    if (lower == "di") return RegisterName::DI;
    if (lower == "sp") return RegisterName::SP;
    if (lower == "bp") return RegisterName::BP;
    if (lower == "r8w") return RegisterName::R8W;
    if (lower == "r9w") return RegisterName::R9W;
    if (lower == "r10w") return RegisterName::R10W;
    if (lower == "r11w") return RegisterName::R11W;
    if (lower == "r12w") return RegisterName::R12W;
    if (lower == "r13w") return RegisterName::R13W;
    if (lower == "r14w") return RegisterName::R14W;
    if (lower == "r15w") return RegisterName::R15W;
    
    // 8-bit
    if (lower == "al") return RegisterName::AL;
    if (lower == "ah") return RegisterName::AH;
    if (lower == "bl") return RegisterName::BL;
    if (lower == "bh") return RegisterName::BH;
    if (lower == "cl") return RegisterName::CL;
    if (lower == "ch") return RegisterName::CH;
    if (lower == "dl") return RegisterName::DL;
    if (lower == "dh") return RegisterName::DH;
    if (lower == "sil") return RegisterName::SIL;
    if (lower == "dil") return RegisterName::DIL;
    if (lower == "spl") return RegisterName::SPL;
    if (lower == "bpl") return RegisterName::BPL;
    if (lower == "r8b") return RegisterName::R8B;
    if (lower == "r9b") return RegisterName::R9B;
    if (lower == "r10b") return RegisterName::R10B;
    if (lower == "r11b") return RegisterName::R11B;
    if (lower == "r12b") return RegisterName::R12B;
    if (lower == "r13b") return RegisterName::R13B;
    if (lower == "r14b") return RegisterName::R14B;
    if (lower == "r15b") return RegisterName::R15B;
    
    return std::nullopt;
}

std::string register_to_string(RegisterName reg) {
    switch (reg) {
        case RegisterName::RAX: return "rax";
        case RegisterName::RBX: return "rbx";
        case RegisterName::RCX: return "rcx";
        case RegisterName::RDX: return "rdx";
        case RegisterName::RSI: return "rsi";
        case RegisterName::RDI: return "rdi";
        case RegisterName::RSP: return "rsp";
        case RegisterName::RBP: return "rbp";
        case RegisterName::R8: return "r8";
        case RegisterName::R9: return "r9";
        case RegisterName::R10: return "r10";
        case RegisterName::R11: return "r11";
        case RegisterName::R12: return "r12";
        case RegisterName::R13: return "r13";
        case RegisterName::R14: return "r14";
        case RegisterName::R15: return "r15";
        case RegisterName::EAX: return "eax";
        case RegisterName::EBX: return "ebx";
        case RegisterName::ECX: return "ecx";
        case RegisterName::EDX: return "edx";
        case RegisterName::ESI: return "esi";
        case RegisterName::EDI: return "edi";
        case RegisterName::ESP: return "esp";
        case RegisterName::EBP: return "ebp";
        case RegisterName::R8D: return "r8d";
        case RegisterName::R9D: return "r9d";
        case RegisterName::R10D: return "r10d";
        case RegisterName::R11D: return "r11d";
        case RegisterName::R12D: return "r12d";
        case RegisterName::R13D: return "r13d";
        case RegisterName::R14D: return "r14d";
        case RegisterName::R15D: return "r15d";
        case RegisterName::AX: return "ax";
        case RegisterName::BX: return "bx";
        case RegisterName::CX: return "cx";
        case RegisterName::DX: return "dx";
        case RegisterName::SI: return "si";
        case RegisterName::DI: return "di";
        case RegisterName::SP: return "sp";
        case RegisterName::BP: return "bp";
        case RegisterName::R8W: return "r8w";
        case RegisterName::R9W: return "r9w";
        case RegisterName::R10W: return "r10w";
        case RegisterName::R11W: return "r11w";
        case RegisterName::R12W: return "r12w";
        case RegisterName::R13W: return "r13w";
        case RegisterName::R14W: return "r14w";
        case RegisterName::R15W: return "r15w";
        case RegisterName::AL: return "al";
        case RegisterName::AH: return "ah";
        case RegisterName::BL: return "bl";
        case RegisterName::BH: return "bh";
        case RegisterName::CL: return "cl";
        case RegisterName::CH: return "ch";
        case RegisterName::DL: return "dl";
        case RegisterName::DH: return "dh";
        case RegisterName::SIL: return "sil";
        case RegisterName::DIL: return "dil";
        case RegisterName::SPL: return "spl";
        case RegisterName::BPL: return "bpl";
        case RegisterName::R8B: return "r8b";
        case RegisterName::R9B: return "r9b";
        case RegisterName::R10B: return "r10b";
        case RegisterName::R11B: return "r11b";
        case RegisterName::R12B: return "r12b";
        case RegisterName::R13B: return "r13b";
        case RegisterName::R14B: return "r14b";
        case RegisterName::R15B: return "r15b";
    }
    return "";
}
