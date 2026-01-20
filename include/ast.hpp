#pragma once

#include <memory>
#include <string>
#include <utility>
#include <vector>

class ASTVisitor;

// Base class for all AST nodes
class BaseAST {
public:
    virtual ~BaseAST() = default;

    virtual void accept(ASTVisitor &v) = 0;
};

// --- Expressions ---

class ExprAST : public BaseAST {
};

class IntExprAST : public ExprAST {
public:
    int val;

    explicit IntExprAST(const int v) : val(v) {
    }

    void accept(ASTVisitor &v) override;
};

class StringExprAST : public ExprAST {
public:
    std::string val;

    explicit StringExprAST(std::string v) : val(std::move(v)) {
    }

    void accept(ASTVisitor &v) override;
};

class KeywordExprAST : public ExprAST {
public:
    int keyword; // T_TRUE, T_FALSE, T_NULL, T_THIS

    explicit KeywordExprAST(const int k) : keyword(k) {
    }

    void accept(ASTVisitor &v) override;
};

class VariableExprAST : public ExprAST {
public:
    std::string name;
    std::unique_ptr<ExprAST> index; // For array access: name[index]

    explicit VariableExprAST(std::string n, std::unique_ptr<ExprAST> idx = nullptr)
        : name(std::move(n)), index(std::move(idx)) {
    }

    void accept(ASTVisitor &v) override;
};

class BinaryExprAST : public ExprAST {
public:
    std::string op;
    std::unique_ptr<ExprAST> lhs, rhs;

    BinaryExprAST(std::unique_ptr<ExprAST> l, std::string o, std::unique_ptr<ExprAST> r)
        : op(std::move(o)), lhs(std::move(l)), rhs(std::move(r)) {
    }

    void accept(ASTVisitor &v) override;
};

class UnaryExprAST : public ExprAST {
public:
    std::string op;
    std::unique_ptr<ExprAST> operand;

    UnaryExprAST(std::string o, std::unique_ptr<ExprAST> opnd)
        : op(std::move(o)), operand(std::move(opnd)) {
    }

    void accept(ASTVisitor &v) override;
};

class CallExprAST : public ExprAST {
public:
    std::string target; // Identifier or Class.Method
    std::string method;
    std::vector<std::unique_ptr<ExprAST> > args;

    CallExprAST(std::string t, std::string m, std::vector<std::unique_ptr<ExprAST> > a)
        : target(std::move(t)), method(std::move(m)), args(std::move(a)) {
    }

    void accept(ASTVisitor &v) override;
};

// --- Statements ---

class StmtAST : public BaseAST {
};

class LetStmtAST : public StmtAST {
public:
    std::string varName;
    std::unique_ptr<ExprAST> index; // For array: let x[i] = ...
    std::unique_ptr<ExprAST> value;

    LetStmtAST(std::string name, std::unique_ptr<ExprAST> idx, std::unique_ptr<ExprAST> val)
        : varName(std::move(name)), index(std::move(idx)), value(std::move(val)) {
    }

    void accept(ASTVisitor &v) override;
};

class IfStmtAST : public StmtAST {
public:
    std::unique_ptr<ExprAST> condition;
    std::vector<std::unique_ptr<StmtAST> > thenStmts;
    std::vector<std::unique_ptr<StmtAST> > elseStmts;

    IfStmtAST(std::unique_ptr<ExprAST> cond, std::vector<std::unique_ptr<StmtAST> > thenS,
              std::vector<std::unique_ptr<StmtAST> > elseS)
        : condition(std::move(cond)), thenStmts(std::move(thenS)), elseStmts(std::move(elseS)) {
    }

    void accept(ASTVisitor &v) override;
};

class WhileStmtAST : public StmtAST {
public:
    std::unique_ptr<ExprAST> condition;
    std::vector<std::unique_ptr<StmtAST> > body;

    WhileStmtAST(std::unique_ptr<ExprAST> cond, std::vector<std::unique_ptr<StmtAST> > b)
        : condition(std::move(cond)), body(std::move(b)) {
    }

    void accept(ASTVisitor &v) override;
};

class DoStmtAST : public StmtAST {
public:
    std::unique_ptr<ExprAST> call;

    explicit DoStmtAST(std::unique_ptr<ExprAST> c) : call(std::move(c)) {
    }

    void accept(ASTVisitor &v) override;
};

class ReturnStmtAST : public StmtAST {
public:
    std::unique_ptr<ExprAST> val;

    explicit ReturnStmtAST(std::unique_ptr<ExprAST> v = nullptr) : val(std::move(v)) {
    }

    void accept(ASTVisitor &v) override;
};

// --- Declarations ---

class VarDecAST : public BaseAST {
public:
    int kind; // T_STATIC, T_FIELD, or T_VAR
    std::string type;
    std::vector<std::string> names;

    VarDecAST(const int k, std::string t, std::vector<std::string> ns)
        : kind(k), type(std::move(t)), names(std::move(ns)) {
    }

    void accept(ASTVisitor &v) override;
};

class ParamAST : public BaseAST {
public:
    std::string type;
    std::string name;

    ParamAST(std::string t, std::string n) : type(std::move(t)), name(std::move(n)) {
    }

    void accept(ASTVisitor &v) override;
};

class SubroutineAST : public BaseAST {
public:
    int kind; // T_CONSTRUCTOR, T_FUNCTION, T_METHOD
    std::string returnType;
    std::string name;
    std::vector<std::unique_ptr<ParamAST> > params;
    std::vector<std::unique_ptr<VarDecAST> > locals;
    std::vector<std::unique_ptr<StmtAST> > body;

    SubroutineAST(int k, std::string ret, std::string n,
                  std::vector<std::unique_ptr<ParamAST> > p,
                  std::vector<std::unique_ptr<VarDecAST> > v,
                  std::vector<std::unique_ptr<StmtAST> > b)
        : kind(k), returnType(std::move(ret)), name(std::move(n)), params(std::move(p)),
          locals(std::move(v)), body(std::move(b)) {
    }

    void accept(ASTVisitor &v) override;
};

class ClassAST : public BaseAST {
public:
    std::string name;
    std::vector<std::unique_ptr<VarDecAST> > classVars;
    std::vector<std::unique_ptr<SubroutineAST> > subroutines;

    ClassAST(std::string n, std::vector<std::unique_ptr<VarDecAST> > vars,
             std::vector<std::unique_ptr<SubroutineAST> > subs)
        : name(std::move(n)), classVars(std::move(vars)), subroutines(std::move(subs)) {
    }

    void accept(ASTVisitor &v) override;
};
