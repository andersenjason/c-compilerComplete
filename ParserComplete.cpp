#include <iostream>
#include <cstdlib>
#include <memory>
#include <vector>
#include "Common.hpp"
#include "IR.hpp"
#include <unordered_map>
#include "VM.hpp"
#include "CodeGen.hpp"


using namespace std;

Token currentToken;
Token nextToken;

extern Token getNextTokenFromLexer();

void advance() {
    currentToken = nextToken;
    nextToken = getNextTokenFromLexer();
}
void match(TokenType expectedType) {
    if (currentToken.type == expectedType) {
        advance();
    } else {
        cerr <<"Syntax Error on line" << currentToken.line
             <<": Unexpected Token '" << currentToken.lexeme <<"'";
        exit(1);
   }
}
symbolTable symTable;

enum Precedence {
    PREC_NONE,
    PREC_ASSIGNMENT,
    PREC_TERM,
    PREC_FACTOR,
    PREC_PRIMARY
};
Precedence get_token_precedence(TokenType type) {
    if (type == TOKEN_ASSIGN_OP) {
        return PREC_ASSIGNMENT;
    } else if (type == TOKEN_ADDITION || type ==TOKEN_SUBTRACTION) {
        return PREC_TERM;
    } else if (type == TOKEN_MULTIPLICATION || type == TOKEN_DIVISION) {
        return PREC_FACTOR;
    } else {
        return PREC_NONE;
    }
}
unique_ptr<ASTNode> parse_expression(Precedence minimum_binding_power);

unique_ptr<ASTNode> parse_primary() {
    if (currentToken.type == TOKEN_NUMBER) {
        string val = currentToken.lexeme;
        advance();
        return make_unique<LiteralNode>(val, "int");
    }
    if(currentToken.type == TOKEN_IDENTIFIER) {
        string val = currentToken.lexeme;
        advance();
        return make_unique<VariableAccessNode>(val);
    }
    if(currentToken.type == TOKEN_LEFT_PARENTHESIS) {
        match(TOKEN_LEFT_PARENTHESIS);
        auto expr = parse_expression(PREC_NONE);
        match(TOKEN_RIGHT_PARENTHESIS);
        return expr;
    }
    cerr << "Syntax Error on Line" <<currentToken.line
         << "Expected Number, Identifier, or Left Parenthesis"<< currentToken.lexeme <<"'"<< endl;
         exit(1);
}
unique_ptr<ASTNode> parse_expression(Precedence minimum_binding_power) {
    auto left = parse_primary();
    while(minimum_binding_power < get_token_precedence(currentToken.type)) {
        Token op_token = currentToken;
        advance();
        Precedence op_precedence = get_token_precedence(op_token.type);
        auto right = parse_expression(op_precedence);
        left = make_unique<BinaryOpNode>(op_token.lexeme, move(left), move(right));
    }
    return left;
}
unique_ptr<ASTNode> parse_statement();
unique_ptr<ASTNode> parse_block() {
    auto root = make_unique<BlockNode>();
    match(TOKEN_LEFT_CURLYBRACE);
    while(currentToken.type != TOKEN_RIGHT_CURLYBRACE) { 
        root -> statements.push_back(parse_statement());
    }
    match(TOKEN_RIGHT_CURLYBRACE);
    return root;
}    

unique_ptr<ASTNode> parse_if_statement() {
    advance();
    match(TOKEN_LEFT_PARENTHESIS);
    auto expr = parse_expression(PREC_NONE);
    match(TOKEN_RIGHT_PARENTHESIS);
    auto ifBody = parse_block();
    unique_ptr<ASTNode> elseBody = nullptr;
    if (currentToken.type == KEYWORD_ELSE) { 
    advance();
    elseBody = parse_block();
    }
    return make_unique<ifNode>(move(expr), move(ifBody), move(elseBody));
}
unique_ptr<ASTNode> parse_while_statement() {
    advance();
    match(TOKEN_LEFT_PARENTHESIS);
    auto condition = parse_expression(PREC_NONE);
    match(TOKEN_RIGHT_PARENTHESIS);
    auto body = parse_block();
    return make_unique<whileNode>(move(condition), move(body));
}
unique_ptr<ASTNode> parse_for_statement() {
    advance();
    match(TOKEN_LEFT_PARENTHESIS);
    auto init = parse_statement();
    auto condition = parse_expression(PREC_NONE);
    match(TOKEN_SEMICOLON);
    auto increment = parse_expression(PREC_NONE);
    match(TOKEN_RIGHT_PARENTHESIS);
    auto body = parse_block();
    return make_unique<forNode> (move(init), move(condition), move(increment), move(body));
}

unique_ptr<ASTNode> parse_switch_statement() {
    advance();
    match(TOKEN_LEFT_PARENTHESIS);
    auto expr = parse_expression(PREC_NONE);
    match(TOKEN_RIGHT_PARENTHESIS);
    auto body = parse_block();
    return make_unique<switchNode>(move(expr), move(body));
}

unique_ptr<ASTNode> parse_case_statement() {
    advance();
    auto expr = parse_expression(PREC_NONE);
    match(TOKEN_COLON);
    auto stmt = parse_statement();
    return make_unique<caseNode>(move(expr), move(stmt));
}

unique_ptr<ASTNode> parse_default_statement() {
    advance();
    match(TOKEN_COLON);
    auto stmt = parse_statement();
    return make_unique<defaultNode>(move(stmt));
}

unique_ptr<ASTNode> parse_dowhile_statement() {
    advance();
    auto body = parse_block();
    match(KEYWORD_WHILE);
    match(TOKEN_LEFT_PARENTHESIS);
    auto expr = parse_expression(PREC_NONE);
    match(TOKEN_RIGHT_PARENTHESIS);
    match(TOKEN_SEMICOLON);
    return make_unique<DoWhileNode>(move(body), move(expr));
}

unique_ptr<ASTNode> parse_break_statement() {
    advance();
    match(TOKEN_SEMICOLON);
    return make_unique<BreakNode>();
}

unique_ptr<ASTNode> parse_continue_statement() {
    advance();
    match(TOKEN_SEMICOLON);
    return make_unique<ContinueNode>();
}

unique_ptr<ASTNode> parse_goto_statement() {
    if (currentToken.type == KEYWORD_GOTO)
    string name = curentToken.lesxeme
    advance();
    match(TOKEN_IDENTIFIER);
    match(TOKEN_SEMICOLON);
    return make_unique<GotoNode>();
}

unique_ptr<ASTNode> parse_Label_statement() {
    currenToken.type == TOKEN_IDENTIFIER;
    string name = currentToken.lexeme;
    advance();
    match(TOKEN_COLON);
    auto stmt = parse_statement();
    return make_unique<LabelNode>(name, move(stmt));
}

unique_ptr<ASTNode> parse_statement() {
    if (currentToken.type == TOKEN_KEYWORD && string(currentToken.lexeme) == "int") {
    string type = currentToken.lexeme;
    advance();
    string name = currentToken.lexeme;
    match(TOKEN_IDENTIFIER);
    if (currentToken.type == TOKEN_LEFT_PARENTHESIS) {
    advance();
    vector<pair<string, string>>params;
    if (currentToken.type != TOKEN_RIGHT_PARENTHESIS) {
    string paramType =       
    currentToken.lexeme;
    advance();
    string paramName = currentToken.lexeme;
    match(TOKEN_IDENTIFIER);
    params.push_back({paramType, paramName});
    while (currentToken.type == TOKEN_COMMA) {
    advance();
    string paramType = currentToken.lexeme;
    advance();
    string paramName = currentToken.lexeme;
    match(TOKEN_IDENTIFIER);
    param.push_back({paramType, paramName});
    match(TOKEN_RIGHT_PARENTHESIS);
    auto body = parse_block();
    }
    }        
    return make_unique<functDeclNode>(type, name, params, body);
    }
    }


unique_ptr<ASTNode> init = nullptr;
    if (currentToken.type == TOKEN_ASSIGN_OP) {
    advance();
    init = parse_expression(PREC_NONE);
    }
    match(TOKEN_LEFT_PARENTHESIS)
 
   match(TOKEN_SEMICOLON);
    // type, name, move(init); from Common.hpp
    return make_unique<VarDeclNode>(type, name, move(init));
    }
    if (currentToken.type == KEYWORD_RETURN) {
    advance();
    auto expr = parse_expression(PREC_NONE);
    match(TOKEN_SEMICOLON);
    return make_unique<ReturnNode>(move(expr));
    }
    if (currentToken.type == KEYWORD_IF) {
        return parse_if_statement();
    }
    if (currentToken.type == KEYWORD_WHILE) {
        return parse_while_statement();
    }
    if (currentToken.type == KEYWORD_FOR) {
        return parse_for_statement();
    }
    if (currentToken.type == KEYWORD_SWITCH) {
        return parse_switch_statement();
    }    
    if (currentToken.type == KEYWORD_CASE) {
        return parse_case_statement();
    }    
    if (currentToken.type == KEYWORD_DEFAULT) {
        return parse_default_statement();
    }    
    if (currentToken.type == KEYWORD_DO) {
        return parse_do_statement();
    }
    if (currentToken.type == KEYWOR_BREAK) {
        return parse_break_statement();
    }
    if (currentToken.type == KEYWORD_CONTINUE) {
        return parse_continue_statement();
    }
    if (currentToken.type == KEYWORD_GOTO) {
        return parse_goto_statement();
    }                                
    auto expr = parse_expression(PREC_NONE);
    match(TOKEN_SEMICOLON);
    return expr;



    unique_ptr<BlockNode> parse_program() {
        auto root = make_unique<BlockNode>();
        while (currentToken.type != TOKEN_EOF) {
            root -> statements.push_back(parse_statement());
        }
        return root;
    }                
            


void printSymbolTable() {
    std::cout << "\n=== SYMBOL TABLE ===\n";
    for (const auto& [name, type] : symTable) {
        std::cout << " " << name << " : " << type << "\n";
    }
}


int main() {
    initLexer("int x = 2 + 3 + 4;\nreturn x;");
    advance();
    advance();
    auto ast = parse_program();
    cout << "Parsed " << ast->statements.size() << " statements successfully!" << endl;
    ast -> print();
    try {ast -> analyze(symTable);}
    catch (const std::exception& e) {
        std::cerr <<e.what() << "\n";
        return 1;
    }
    printSymbolTable();
    IRContext irctx;
    ast -> generateIR(irctx);
    irctx.print();
    CodeGen cg;
    cg.generate(irctx, "out.s");
    IRVM vm;
    std::cout << vm.execute(irctx) << "\n";
    return 0;
}

