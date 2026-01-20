#include "ast.hpp"
#include "ASTVisitor.hpp"

void ClassAST::accept(ASTVisitor &v) {
    v.visit(*this);
}

void VarDecAST::accept(ASTVisitor &v) {
    v.visit(*this);
}

void SubroutineAST::accept(ASTVisitor &v) {
    v.visit(*this);
}

void ParamAST::accept(ASTVisitor &v) {
    v.visit(*this);
}

void LetStmtAST::accept(ASTVisitor &v) {
    v.visit(*this);
}

void IfStmtAST::accept(ASTVisitor &v) {
    v.visit(*this);
}

void WhileStmtAST::accept(ASTVisitor &v) {
    v.visit(*this);
}

void DoStmtAST::accept(ASTVisitor &v) {
    v.visit(*this);
}

void ReturnStmtAST::accept(ASTVisitor &v) {
    v.visit(*this);
}

void IntExprAST::accept(ASTVisitor &v) {
    v.visit(*this);
}

void StringExprAST::accept(ASTVisitor &v) {
    v.visit(*this);
}

void KeywordExprAST::accept(ASTVisitor &v) {
    v.visit(*this);
}

void VariableExprAST::accept(ASTVisitor &v) {
    v.visit(*this);
}

void BinaryExprAST::accept(ASTVisitor &v) {
    v.visit(*this);
}

void UnaryExprAST::accept(ASTVisitor &v) {
    v.visit(*this);
}

void CallExprAST::accept(ASTVisitor &v) {
    v.visit(*this);
}
