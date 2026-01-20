#pragma once

#include <array>
#include <map>
#include <memory>

#include "ASTVisitor.hpp"

#define SEGMENT_NAME(x) ( \
    (x) == T_FIELD ? "this" : \
    (x) == T_STATIC ? "static" : \
    (x) == T_VAR ? "local" : "argument" \
)

#define BINARY_OPERATOR_NAME(x) ( \
    (x) == "+" ? "add" : \
    (x) == "-" ? "sub" : \
    (x) == "&" ? "and" : \
    (x) == "|" ? "or" : \
    (x) == "<" ? "lt" : \
    (x) == ">" ? "gt" : \
    (x) == "=" ? "eq" : \
    (x) == "*" ? "call Math.multiply 2" : "call Math.divide 2" \
)

#define UNARY_OPERATOR_NAME(x) ((x) == "~" ? "not" : "neg")

class SymbolInfo {
public:
    std::string type;
    int kind;
    uint16_t index;

    SymbolInfo(std::string t, const int k, const uint16_t i) : type(std::move(t)), kind(k), index(i) {
    }
};

class JackVMVisitor : public ASTVisitor {
    std::ofstream &outFile;
    std::array<uint16_t, 4> globalIndexes{};
    std::array<uint16_t, 4> localIndexes{};
    std::map<std::string, std::unique_ptr<SymbolInfo> > globalSymTable;
    std::map<std::string, std::unique_ptr<SymbolInfo> > localSymTable;
    std::array<uint16_t, 2> labelIndexes{};
    std::string className;

    std::unique_ptr<SymbolInfo> &lookup(const std::string &name);

public:
    explicit JackVMVisitor(std::ofstream &o);

    void visit(ClassAST &) override;

    void visit(VarDecAST &) override;

    void visit(SubroutineAST &) override;

    void visit(ParamAST &) override;

    void visit(LetStmtAST &) override;

    void visit(IfStmtAST &) override;

    void visit(WhileStmtAST &) override;

    void visit(DoStmtAST &) override;

    void visit(ReturnStmtAST &) override;

    void visit(IntExprAST &) override;

    void visit(StringExprAST &) override;

    void visit(KeywordExprAST &) override;

    void visit(VariableExprAST &) override;

    void visit(BinaryExprAST &) override;

    void visit(UnaryExprAST &) override;

    void visit(CallExprAST &) override;
};
