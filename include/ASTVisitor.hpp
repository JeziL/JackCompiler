#pragma once

#include "ast.hpp"

class ASTVisitor {
public:
    virtual ~ASTVisitor() = default;

    virtual void visit(ClassAST &) = 0;

    virtual void visit(VarDecAST &) = 0;

    virtual void visit(SubroutineAST &) = 0;

    virtual void visit(ParamAST &) = 0;

    virtual void visit(LetStmtAST &) = 0;

    virtual void visit(IfStmtAST &) = 0;

    virtual void visit(WhileStmtAST &) = 0;

    virtual void visit(DoStmtAST &) = 0;

    virtual void visit(ReturnStmtAST &) = 0;

    virtual void visit(IntExprAST &) = 0;

    virtual void visit(StringExprAST &) = 0;

    virtual void visit(KeywordExprAST &) = 0;

    virtual void visit(VariableExprAST &) = 0;

    virtual void visit(BinaryExprAST &) = 0;

    virtual void visit(UnaryExprAST &) = 0;

    virtual void visit(CallExprAST &) = 0;
};
