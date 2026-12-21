#ifndef  IR_H
#define IR_H
#include <string>
#include <vector>
#include <iostream>


enum IROp {
    IR_ADD,
    IR_SUB,
    IR_MUL,
    IR_DIV,
    IR_ASSIGN,
    IR_RETURN
};


struct IRInstruction {
    IROp op;
    std::string arg1;
    std::string arg2;
    std::string result;
};


struct IRContext {
    std::vector <IRInstruction> instructions;
    int tempCount = 0;        
    std::string newTemp() {return "t" + std::to_string(tempCount++);
}
void emit(IROp op, std::string arg1, std::string arg2, std::string result) {
    instructions.push_back ({op, arg1, arg2, result});
}
void print()const {
    for (const auto& instr : instructions) {
        std::cout << instr.op << instr.arg1 << instr.arg2 << instr.result <<"\n";
    }
}
};

   
#endif

