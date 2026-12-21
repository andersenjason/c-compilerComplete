#ifndef VM_H
#define VM_H
#include <iostream>
#include <string>
#include <unordered_map>
#include "IR.hpp"
#include <stdexcept>


struct IRVM {
    std::unordered_map <std::string, int> memory;
    int resolve(const std::string& val) {
        if (memory.count(val)) {
            return memory[val];
        }else{
            return std::stoi(val);
        }
    }
    int execute(const IRContext& ctx) {
        for (const auto&instr : ctx.instructions) {
            switch (instr.op) {
                case IR_ADD: memory[instr.result] = resolve(instr.arg1) + resolve(instr.arg2); break;
                case IR_SUB: memory[instr.result] = resolve(instr.arg1) - resolve(instr.arg2); break;
                case IR_MUL: memory[instr.result] = resolve(instr.arg1) * resolve(instr.arg2); break;
                case IR_DIV: {
                    int divisor = resolve(instr.arg2);
                    if (divisor == 0) {
                        throw std::runtime_error("Cannot divide by zero");
                    }
                    memory[instr.result] = resolve(instr.arg1) / resolve(instr.arg2); break;
                    }    
                case IR_ASSIGN: memory[instr.result] = resolve(instr.arg1); break;
                case IR_RETURN: return resolve(instr.arg1); break;
            }
        }
        return 0;
    }
};
#endif                                
