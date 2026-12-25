#ifndef COMMON_H
#define COMMON_H
#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include <unordered_map>
#include <stdexcept>
#include "IR.hpp"



enum TokenType {
    // Structural & Literals
    TOKEN_EOF, TOKEN_IDENTIFIER, TOKEN_INT_LITERAL, TOKEN_FLOAT_LITERAL, TOKEN_STRING_LITERAL,
    TOKEN_CHAR_LITERAL,

    // Keywords (C89/C90 Core 32)
    KEYWORD_AUTO, KEYWORD_BREAK, KEYWORD_CASE, KEYWORD_CHAR, KEYWORD_CONST, KEYWORD_CONTINUE, KEYWORD_DEFAULT,
    KEYWORD_DO, KEYWORD_DOUBLE, KEYWORD_ELSE, KEYWORD_ENUM, KEYWORD_EXTERN, KEYWORD_FLOAT, KEYWORD_FOR,
    KEYWORD_GOTO, KEYWORD_IF, KEYWORD_INT, KEYWORD_LONG, KEYWORD_REGISTER, KEYWORD_RETURN, KEYWORD_SHORT,
    KEYWORD_SIGNED, KEYWORD_SIZEOF, KEYWORD_STATIC, KEYWORD_STRUCT, KEYWORD_SWITCH, KEYWORD_TYPEDEF,
    KEYWORD_UNION,KEYWORD_UNSIGNED, KEYWORD_VOID, KEYWORD_VOLATILE, KEYWORD_WHILE,

    // Keywords (Modern Extensions: C99 / C11)
    KEYWORD_INLINE, KEYWORD_RESTRICT, KEYWORD_BOOL, KEYWORD_COMPLEX, KEYWORD_IMAGINARY,
    KEYWORD_ATOMIC, KEYWORD_THREAD_LOCAL, KEYWORD_ALIGNAS, KEYWORD_ALIGNOF, KEYWORD_GENERIC, 
    KEYWORD_STATIC_ASSERT,

    // Basic Punctuators & Accessors
    TOKEN_LEFT_PARENTHESIS, TOKEN_RIGHT_PARENTHESIS,     // ( )
    TOKEN_LEFT_CURLYBRACE, TOKEN_RIGHT_CURLYBRACE,     // { }
    TOKEN_LEFT_BRACKET, TOKEN_RIGHT_BRACKET,     // [ ]
    TOKEN_SEMICOLON, TOKEN_COMMA,   // ; ,
    TOKEN_DOT, TOKEN_ARROW,         // . ->
    TOKEN_QUESTION, TOKEN_COLON,    // ? :
    TOKEN_ELLIPSIS,               // ...

    // Mathematical Operators
    TOKEN_ASSIGN_OP,                 // =
    TOKEN_ADDITION, TOKEN_SUBTRACTION,        // + -
    TOKEN_MULTIPLICATION, TOKEN_DIVISION,        // * /
    TOKEN_MODULO,                    // %
    TOKEN_INCREMENT, TOKEN_DECREMENT, // ++ --

    // Logical & Comparison Operators
    TOKEN_EQUAL, TOKEN_NOT_EQUAL,            // == !=
    TOKEN_LESS_THAN, TOKEN_GREATER_THAN,             // < >
    TOKEN_LESS_THAN_EQUAL, TOKEN_GREATER_THAN_EQUAL,           // <= >=
    TOKEN_AND, TOKEN_OR, TOKEN_NOT,   // && || !

    // Bitwise Operators
    TOKEN_AMP, TOKEN_PIPE,          // & |
    TOKEN_CARET, TOKEN_TILDE,       // ^ ~
    TOKEN_LEFT_SHIFT, TOKEN_RIGHT_SHIFT,     // << >>

    // All Compound Assignment Operators
    TOKEN_ADDITION_ASSIGN, TOKEN_SUBTRACTION_ASSIGN, // += -=
    TOKEN_MULTIPLY_ASSIGN, TOKEN_DIVISION_ASSIGN, // *= /=
    TOKEN_MODULO_ASSIGN,                 // %=
    TOKEN_AND_ASSIGN, TOKEN_OR_ASSIGN,  // &= |=
    TOKEN_XOR_ASSIGN,                 // ^=
    TOKEN_LEFT_SHIFT_ASSIGN, TOKEN_RIGHT_SHIFT_ASSIGN // <<= >>=
};




struct Token {
    TokenType type;
    std::string lexeme;
    int line = 0;
};

void initLexer(const std::string& source);
Token getNextTokenFromLexer();

using symbolTable = std::unordered_map<std::string, std::string>;

struct ASTNode {
    virtual ~ASTNode() = default;
    virtual void print(int indent = 0) const = 0;
    virtual std::string analyze(symbolTable& table) = 0;
    virtual std::string generateIR(IRContext& ctx) = 0;
};

struct StatementNode : ASTNode {};

struct ExpressionNode : ASTNode {};
   
struct LiteralNode : ASTNode {
    std::string value;
    std::string type;
       LiteralNode(std::string val, std::string type) : value(val), type(type) {}
    std::string analyze(symbolTable& table) override {return type;}
    std::string generateIR(IRContext& ctx) override {return value;}
    void print(int indent = 0)const override {
        std::cout << std::string(indent, ' ') << "Literal(" << value <<")\n";
    }
    
};

struct VariableAccessNode : ASTNode {
    std::string name;
    VariableAccessNode(std::string n) : name(n) {}
    std::string analyze(symbolTable& table) override {if (table.find(name) == table.end()) {
        throw std::runtime_error("Semantic Error: Undeclared variable'" + name +"'");
    }   
    return table[name];
    }
    std::string generateIR(IRContext& ctx) override {return name;}
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "VarAccess(" << name <<")\n";
    }
     
};

struct BinaryOpNode : ASTNode {
    std::string op;
    std::unique_ptr<ASTNode> left;
    std::unique_ptr<ASTNode> right;
    BinaryOpNode(std::string o, std::unique_ptr<ASTNode> l, std::unique_ptr<ASTNode> r)
        : op(o), left(std::move(l)), right(std::move(r)) {}
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "BinaryOp(" << op <<")\n";
        left -> print(indent + 2);
        right -> print(indent + 2);
    }
    std::string analyze(symbolTable& table) override {
        std::string leftType = left -> analyze(table);
        std::string rightType = right -> analyze(table);
        if (leftType != rightType) {
            throw std::runtime_error("Type mismatch in Binary operation");
        }
        return leftType;
    }
    std::string generateIR(IRContext& ctx) override {
        std::string leftVal = left -> generateIR(ctx);
        std::string rightVal = right -> generateIR(ctx);
        if (op == "=") {
            ctx.emit(IR_ASSIGN, rightVal, "", leftVal);
            return leftVal;
        }
        static const std::unordered_map<std::string, IROp> opMap = {
            {"+", IR_ADD},
            {"-", IR_SUB},
            {"*", IR_MUL},
            {"/", IR_DIV},
        };
        auto it = opMap.find(op);
        if (it == opMap.end()) {throw std::runtime_error("Unsupported binary operator:" + op);}
        std::string temp = ctx.newTemp();
        ctx.emit(it -> second, leftVal, rightVal, temp);
        return temp;
    }
};


struct BlockNode : ASTNode {
    std::vector<std::unique_ptr<ASTNode>> statements;
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "Block\n";
        for (const auto& stmt : statements) {
            if (stmt) stmt->print(indent + 2);
        }
    }
    std::string analyze(symbolTable& table) override {
        for(const auto& stmt : statements) {
            if(stmt) {
                stmt -> analyze(table);
            }
        }
        return "void";
    }
    std::string generateIR(IRContext& ctx) override {
        for (const auto& stmt : statements) {
            if (stmt) {
                stmt -> generateIR(ctx);
            }
        }
        return ""; 
    }
};


struct IfNode : ASTNode {
    std::unique_ptr<ASTNode> expr;
    std::unique_ptr<ASTNode> ifBody;
    std::unique_ptr<ASTNode> elseBody;
    IfNode (std::unique_ptr<ASTNode> expr, std::unique_ptr<ASTNode> ifBody, std::unique_ptr<ASTNode> elseBody)
        : expr(std::move(expr)), ifBody(std::move(ifBody)), elseBody(std::move(elseBody)) {
    }
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "If\n";
        if (expr != nullptr) {
            expr -> print(indent + 2);
        }
        if (ifBody != nullptr) {
            ifBody -> print(indent + 2);
        }
        if (elseBody != nullptr) {
            elseBody -> print(indent + 2);
        }
    }
    std::string analyze(symbolTable& table) override {
        if (expr != nullptr) {
            expr -> analyze(table);
        }
        if (ifBody != nullptr) {
            ifBody -> analyze(table);
        }
        if (elseBody != nullptr) {
            elseBody -> analyze(table);
        }
        return "void";
    }
    std::string generateIR(IRContext& ctx) override {
        if (expr != nullptr) {
            expr -> generateIR(ctx);
        }
        if (ifBody != nullptr) {
            ifBody -> generateIR(ctx);
        }
        if (elseBody != nullptr) {
            elseBody -> generateIR(ctx);
        }
        return "";
    }
};
            
struct WhileNode : ASTNode {
    std::unique_ptr<ASTNode> condition;
    std::unique_ptr<ASTNode> body;
    WhileNode (std::unique_ptr<ASTNode> condition, std::unique_ptr<ASTNode> body)
        : condition(std::move(condition)), body(std::move(body)) {}
    void print(int indent = 0) const override {
        std::cout << std::string(indent,' ') << "while\n";
        if (condition != nullptr) {
            condition -> print(indent + 2);
        }
        if (body != nullptr) {
            body -> print(indent + 2);
        }
    }
    std::string analyze(symbolTable& table) override {
        if (condition != nullptr) {
            condition -> analyze(table);
        }
        if (body != nullptr) {
            body -> analyze(table);
        }
        return "void";
    }
    std::string generateIR(IRContext& ctx) override {
        if (condition != nullptr) {
            condition -> generateIR(ctx);
        }
        if (body != nullptr) {
            body -> generateIR(ctx);
        }
        return "";
    }
};        

struct ForNode : ASTNode {
    std::unique_ptr<ASTNode> init;
    std::unique_ptr<ASTNode> condition;
    std::unique_ptr<ASTNode> increment;
    std::unique_ptr<ASTNode> body;
    ForNode (std::unique_ptr<ASTNode>init, std::unique_ptr<ASTNode>condition, std::unique_ptr<ASTNode>increment,
            std::unique_ptr<ASTNode>body) 
            : init(std::move(init)), condition(std::move(condition)), increment(std::move(increment)), 
            body(std::move(body)) {}
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "for\n";
        if (init != nullptr) {
            init -> print(indent + 2);
        }
        if (condition != nullptr) {
            condition -> print(indent + 2);
        }
        if (increment != nullptr) {
            increment -> print(indent + 2);
        }
        if (body != nullptr) {
            body -> print(indent + 2);
        }
    }
    std::string analyze(symbolTable& table) override {
        if (init != nullptr) {
            init -> analyze(table);
        }
        if (condition != nullptr) {
            condition -> analyze(table);
        }
        if (increment != nullptr) {
            increment -> analyze(table);
        }
        if (body != nullptr) {
            body -> analyze(table);
        }
        return "void";
    }
    std::string generateIR(IRContext& ctx) override {
        if (init != nullptr) {
            init -> generateIR(ctx);
        }
        if (condition != nullptr) {
            condition -> generateIR(ctx);
        }
        if (increment != nullptr) {
            increment -> generateIR(ctx);
        }
        if (body != nullptr) {
            body -> generateIR(ctx);
        }
        return " ";
    }
};

struct SwitchNode : ASTNode {
    std::unique_ptr<ASTNode> expr;
    std::unique_ptr<ASTNode> body;
    SwitchNode (std::unique_ptr<ASTNode> expr, std::unique_ptr<ASTNode> body)
        : expr(std::move(expr)), body(std::move(body)) {}
    void print(int indent = 0)const override {
        std::cout << std::string(indent, ' ') << "switch\n";
        if (expr != nullptr) {
            expr -> print(indent + 2);
        }
        if (body != nullptr) {
            body -> print(indent + 2);
        }
    }
    std::string analyze(symbolTable& table) override {
        if (expr != nullptr) {
            expr -> analyze(table);
        }
        if (body != nullptr) {
            body -> analyze(table);
        }
        return "void";
    }
    std::string generateIR(IRContext& ctx) override {
        if (expr != nullptr) {
            expr -> generateIR(ctx);
        }
        if (body != nullptr) {
            body -> generateIR(ctx);
        }
        return " ";
    }
};

struct CaseNode : ASTNode {
    std::unique_ptr<ASTNode> expr;
    std::unique_ptr<ASTNode> stmt;
    CaseNode (std::unique_ptr<ASTNode> expr, std::unique_ptr<ASTNode> stmt)
        : expr(std::move(expr)), stmt(std::move(stmt)) {}
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "case\n";
        if (expr != nullptr) {
            expr -> print(indent + 2);
        }
        if (stmt != nullptr) {
            stmt -> print(indent + 2);
        }
    }
    std::string analyze(symbolTable& table) override {
        if (expr != nullptr) {
            expr -> analyze(table);
        }
        if (stmt != nullptr) {
            stmt -> analyze(table);
        }
        return "void";
    }
    std::string generateIR(IRContext& ctx) override {
        if (expr != nullptr) {
            expr -> generateIR(ctx);
        }
        if (stmt != nullptr) {
            stmt -> generateIR(ctx);
        }
        return " ";
    }
};

struct DefaultNode : ASTNode {
    std::unique_ptr<ASTNode> stmt;
    DefaultNode (std::unique_ptr<ASTNode> stmt)
        : stmt(std::move(stmt)) {}
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "default\n";
        if (stmt != nullptr) {
            stmt -> print(indent + 2);
        }
    }
    std::string analyze(symbolTable& table) override {
        if (stmt != nullptr) {
            stmt -> analyze(table);
        }
        return "void";
    }
    std::string generateIR(IRContext& ctx) override {
        if (stmt != nullptr) {
            stmt -> generateIR(ctx);
        }
        return " ";
    }
};

struct DoWhileNode : ASTNode {
    std::unique_ptr<ASTNode> body;
    std::unique_ptr<ASTNode> expr;
    DoWhileNode (std::unique_ptr<ASTNode> body, std::unique_ptr<ASTNode> expr)
        : body(std::move(body)), expr(std::move(expr)) {}
    void print(int indent = 0)const override {
        std::cout << std::string(indent, ' ') << "do\n";
        if (body != nullptr) {
            body -> print(indent + 2);
        }
        if (expr != nullptr) {
            expr -> print(indent + 2);
        }
    }
    std::string analyze(symbolTable& table) override {
        if (body != nullptr) {
            body -> analyze(table);
        }
        if (expr != nullptr) {
            expr -> analyze(table);
        }
        return "void";
    }
    std::string generateIR(IRContext& ctx) override {
        if (body != nullptr) {
            body -> generateIR(ctx);
        }
        if (expr != nullptr) {
            expr -> generateIR(ctx);
        }
        return " ";
    }
};

struct BreakNode : ASTNode {
    std::unique_ptr<ASTNode> stmt;
    BreakNode (std::unique_ptr<ASTNode> stmt)
        :stmt(std::move(stmt)) {}
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "break\n";
        if (stmt != nullptr) {
            stmt -> print(indent + 2);
        }
    }
    std::string analyze(symbolTable& table) override {
        if (stmt != nullptr) {
            stmt -> analyze(table);
        }
        return "void";
    }
    std::string generateIR(IRContext& ctx) override {
        if (stmt != nullptr) {
            stmt -> generateIR(ctx);
        }
        return " ";
    }
};

struct ContinueNode : ASTNode {
    std::unique_ptr<ASTNode> stmt;
    ContinueNode (std::unique_ptr<ASTNode> stmt)
        : stmt(std::move(stmt)) {}
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "continue\n";
        if (stmt != nullptr) {
            stmt -> print(indent + 2);
        }
    }    
    std::string analyze(symbolTable& table) override {
        if (stmt != nullptr) {
            stmt -> analyze(table);
        }    
        return "void";
    }    
    std::string generateIR(IRContext& ctx) override {
        if (stmt != nullptr) {
            stmt -> generateIR(ctx);
        }
        return " ";
    }
};

struct GotoNode : ASTNode {
    std::unique_ptr<ASTNode> stmt;
    GotoNode (std::unique_ptr<ASTNode> stmt)
        : stmt(std::move(stmt)) {}
    void print (int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "goto\n";
        if (stmt != nullptr) {
            stmt -> print(indent + 2);
        }
    }    
    std::string analyze(symbolTable& table) override {
        if (stmt != nullptr) {
            stmt -> analyze(table);
        }    
        return "void";
    }    
    std::string generateIR(IRContext& ctx) override {
        if (stmt != nullptr) {
            stmt -> generateIR(ctx);
        }
        return " ";
    }
};

struct LabelNode : ASTNode {
    std::unique_ptr<ASTNode> stmt;
    LabelNode(std::unique_ptr<ASTNode> stmt)
        : stmt(std::move(stmt)) {}
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "Label\n";
        if (stmt != nullptr) {
            stmt -> print(indent + 2);
        }
    }    
    std::string analyze(symbolTable& table) override {
        if (stmt != nullptr) {
            stmt -> analyze(table);
        }    
        return "void";
    }    
    std::string generateIR(IRContext& ctx) override {
        if (stmt != nullptr) {
            stmt -> generateIR(ctx);
        }
        return " ";
    }
};

struct VarDeclNode : ASTNode {
    std::string type;
    std::string name;
    std::unique_ptr<ASTNode> initializer;
    VarDeclNode(std::string t, std::string n, std::unique_ptr<ASTNode> init)
        : type(t), name(n), initializer(std::move(init)) {}
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "VarDecl(" << type << " " << name <<")\n";
        if (initializer) {
            initializer -> print(indent + 2);
        }
    }
    std::string analyze(symbolTable& table) override {
        if (table.find(name) != table.end()) {
           throw std::runtime_error("Variable already declared:" + name);
        }
        if (initializer) {
            std::string initType = initializer -> analyze(table);    
        if (initType != type) {
            throw std::runtime_error ("Type mismatch in variable initialization");    
        }
        }
        table[name] = type;
        return type;
    }
    std::string generateIR(IRContext& ctx) override {
        if (initializer) {
            std::string initVal = initializer -> generateIR(ctx);
            ctx.emit(IR_ASSIGN, initVal, "", name);
        }
        return name;
    }        
};
struct FunctionDeclNode : ASTNode {
    std::string type;
    std::string name;
    std::unique_ptr<ASTNode> body;
    FunctionDeclNode(std::string t, std::string n, std::unique_ptr<ASTNode> body)
        : type(t), name(n), body(std::move(body)) {}
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "FunctionDecl(" << type << " " << name << ")\n";
        if (body) {
            body -> print(indent + 2);
        }
    }
    std::string analyze(symbolTable& table) override {
        if (body) {
            body -> analyze(table);
        }
        return "void";
    }
    std::string generateIR(IRContext& ctx) override {
        if (body) {
            body -> generateIR(ctx);
        }
        return " ";
    }
};             

struct ReturnNode : ASTNode {
    std::unique_ptr<ASTNode> expression;
    ReturnNode(std::unique_ptr<ASTNode> expr)
        : expression(std::move(expr)) {}
    void print (int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "Return() \n"; 
        if (expression) {
            expression -> print(indent + 2);
        }
    }    
    std::string analyze(symbolTable& table) override {
        if (expression) {
           return expression -> analyze(table);
        }
        return "void";        
    }
    std::string generateIR(IRContext& ctx) override {
        if (expression) {
            std::string exprVal = expression -> generateIR(ctx);
            ctx.emit(IR_RETURN, exprVal, "", "");
        }else{
             ctx.emit(IR_RETURN, "", "", ""); 
         }
         return "";
     }      
};


    
                     

#endif

