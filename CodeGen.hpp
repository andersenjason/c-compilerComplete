#ifndef CODEGEN_H
#define CODEGEN_H



#include <string>
#include <unordered_map>
#include <fstream>
#include <cctype>
#include "IR.hpp"

struct CodeGen {
    std::unordered_map<std::string, int> stackOffsets;
    int nextOffset = 0;
    std::string getLocation(const std::string& arg) {
    if (!arg.empty() && std::isdigit(static_cast<unsigned char>(arg[0]))) {
        return"$" + arg;
    }
    if (stackOffsets.find(arg) == stackOffsets.end()) {
        nextOffset -= 8; stackOffsets[arg] = nextOffset;
    }
    return std::to_string(stackOffsets[arg]) + "(%rbp)";
    }
    void generate(const IRContext& ctx, const std::string& filename) {
    std::ofstream out(filename);
    out <<(".globl main\nmain:\n pushq %rbp\n movq %rsp, %rbp\n subq $64, %rsp\n");
        for (const auto& instr : ctx.instructions) {
            switch(instr.op) {
                case IR_ASSIGN:
                    out << " movq " << getLocation(instr.arg1) << ", %rax\n";
                    out << " movq %rax, " << getLocation(instr.result) << "\n";
                    break;
                case IR_ADD:
                    out << " movq " << getLocation(instr.arg1) << ", %rax\n";
                    out << " addq " << getLocation(instr.arg2) << ", %rax\n";
                    out <<" movq %rax, " << getLocation(instr.result) << "\n";
                    break;
                case IR_SUB:
                    out << " movq " << getLocation(instr.arg1) << ", %rax\n";
                    out << " subq " << getLocation(instr.arg2) << ", %rax\n";
                    out << " movq %rax, " << getLocation(instr.result) << "\n";
                    break;
                case IR_MUL:
                    out << " movq " << getLocation(instr.arg1) << ", %rax\n";
                    out << " imulq " << getLocation(instr.arg2) << ", %rax\n";
                    out << " movq %rax, " << getLocation(instr.result) << "\n";
                    break;        
                case IR_DIV:
                    out << " movq " << getLocation(instr.arg1) << ", %rax\n";
                    out << " cqto\n";
                    out << " movq " << getLocation(instr.arg2) << ", %rcx\n";
                    out << " idivq %rcx\n";
                    out <<" movq %rax, " << getLocation(instr.result) << "\n";
                    break;
                case IR_RETURN:
                    if (!instr.arg1.empty()) {
                        out << " movq " << getLocation(instr.arg1) << ", %rax\n";
                    }
                    out << " movq %rbp, %rsp\n popq %rbp\n ret\n";
                    break;            
            }        
        }    
    }        
};

#endif
