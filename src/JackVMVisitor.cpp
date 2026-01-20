#include <fstream>

#include "JackVMVisitor.hpp"
#include "parser.tab.hpp"

JackVMVisitor::JackVMVisitor(std::ofstream &o) : outFile(o) {
    globalIndexes = {0, 0, 0, 0};
    localIndexes = {0, 0, 0, 0};
    labelIndexes = {0, 0};
}

std::unique_ptr<SymbolInfo> &JackVMVisitor::lookup(const std::string &name) {
    if (localSymTable.contains(name)) {
        return localSymTable[name];
    }
    return globalSymTable[name];
}

void JackVMVisitor::visit(ClassAST &cls) {
    className = cls.name;

    for (const auto &var: cls.classVars) {
        var->accept(*this);
    }
    for (const auto &sub: cls.subroutines) {
        sub->accept(*this);
    }

    outFile.close();
}

void JackVMVisitor::visit(VarDecAST &varDec) {
    const auto global = varDec.kind == T_STATIC || varDec.kind == T_FIELD;
    auto &table = global ? globalSymTable : localSymTable;
    auto &indexes = global ? globalIndexes : localIndexes;
    for (const auto &name: varDec.names) {
        table[name] = std::make_unique<SymbolInfo>(varDec.type, varDec.kind, indexes[KIND_IDX(varDec.kind)]);
        indexes[KIND_IDX(varDec.kind)]++;
    }
}

void JackVMVisitor::visit(SubroutineAST &sub) {
    localSymTable.clear();
    localIndexes = {0, 0, 0, 0};

    if (sub.kind == T_METHOD) {
        localSymTable["this"] = std::make_unique<SymbolInfo>(className, T_ARG, localIndexes[KIND_IDX(T_ARG)]);
        localIndexes[KIND_IDX(T_ARG)]++;
    }

    for (const auto &param: sub.params) {
        param->accept(*this);
    }

    size_t nLocals = 0;
    for (const auto &var: sub.locals) {
        nLocals += var->names.size();
        var->accept(*this);
    }

    outFile << "function " << className << "." << sub.name << " " << nLocals << std::endl;

    if (sub.kind == T_CONSTRUCTOR) {
        outFile << "push constant " << globalIndexes[KIND_IDX(T_FIELD)] << std::endl;
        outFile << "call Memory.alloc 1" << std::endl;
        outFile << "pop pointer 0" << std::endl;
    } else if (sub.kind == T_METHOD) {
        outFile << "push argument 0" << std::endl;
        outFile << "pop pointer 0" << std::endl;
    }

    for (const auto &stmt: sub.body) {
        stmt->accept(*this);
    }
}

void JackVMVisitor::visit(ParamAST &param) {
    localSymTable[param.name] = std::make_unique<SymbolInfo>(param.type, T_ARG,
                                                             localIndexes[KIND_IDX(T_ARG)]);
    localIndexes[KIND_IDX(T_ARG)]++;
}

void JackVMVisitor::visit(LetStmtAST &stmt) {
    const auto &info = lookup(stmt.varName);
    if (stmt.index) {
        outFile << "push " << SEGMENT_NAME(info->kind) << " " << info->index << std::endl;
        stmt.index->accept(*this);
        outFile << "add" << std::endl;
        stmt.value->accept(*this);
        outFile << "pop temp 0" << std::endl;
        outFile << "pop pointer 1" << std::endl;
        outFile << "push temp 0" << std::endl;
        outFile << "pop that 0" << std::endl;
    } else {
        stmt.value->accept(*this);
        outFile << "pop " << SEGMENT_NAME(info->kind) << " " << info->index << std::endl;
    }
}

void JackVMVisitor::visit(IfStmtAST &stmt) {
    const auto labelNo = labelIndexes[0]++;
    stmt.condition->accept(*this);
    outFile << "if-goto " << "IF_TRUE_" << labelNo << std::endl;
    outFile << "goto " << "IF_FALSE_" << labelNo << std::endl;
    outFile << "label " << "IF_TRUE_" << labelNo << std::endl;
    for (const auto &thenS: stmt.thenStmts) {
        thenS->accept(*this);
    }
    if (stmt.elseStmts.empty()) {
        outFile << "label " << "IF_FALSE_" << labelNo << std::endl;
    } else {
        outFile << "goto " << "IF_END_" << labelNo << std::endl;
        outFile << "label " << "IF_FALSE_" << labelNo << std::endl;
        for (const auto &elseS: stmt.elseStmts) {
            elseS->accept(*this);
        }
        outFile << "label " << "IF_END_" << labelNo << std::endl;
    }
}

void JackVMVisitor::visit(WhileStmtAST &stmt) {
    const auto labelNo = labelIndexes[1]++;
    outFile << "label " << "WHILE_START_" << labelNo << std::endl;
    stmt.condition->accept(*this);
    outFile << "not" << std::endl;
    outFile << "if-goto " << "WHILE_END_" << labelNo << std::endl;
    for (const auto &bodyS: stmt.body) {
        bodyS->accept(*this);
    }
    outFile << "goto " << "WHILE_START_" << labelNo << std::endl;
    outFile << "label " << "WHILE_END_" << labelNo << std::endl;
}

void JackVMVisitor::visit(DoStmtAST &stmt) {
    stmt.call->accept(*this);
    outFile << "pop temp 0" << std::endl;
}

void JackVMVisitor::visit(ReturnStmtAST &stmt) {
    if (stmt.val) {
        stmt.val->accept(*this);
    } else {
        outFile << "push constant 0" << std::endl;
    }
    outFile << "return" << std::endl;
}

void JackVMVisitor::visit(IntExprAST &expr) {
    outFile << "push constant " << expr.val << std::endl;
}

void JackVMVisitor::visit(StringExprAST &expr) {
    outFile << "push constant " << expr.val.length() - 2 << std::endl;
    outFile << "call String.new 1" << std::endl;
    for (size_t i = 1; i < expr.val.length() - 1; i++) {
        outFile << "push constant " << static_cast<int>(expr.val[i]) << std::endl;
        outFile << "call String.appendChar 2" << std::endl;
    }
}

void JackVMVisitor::visit(KeywordExprAST &expr) {
    if (expr.keyword == T_THIS) {
        outFile << "push pointer 0" << std::endl;
        return;
    }
    outFile << "push constant 0" << std::endl;
    if (expr.keyword == T_TRUE) {
        outFile << "not" << std::endl;
    }
}

void JackVMVisitor::visit(VariableExprAST &expr) {
    const auto &info = lookup(expr.name);
    outFile << "push " << SEGMENT_NAME(info->kind) << " " << info->index << std::endl;
    if (expr.index) {
        expr.index->accept(*this);
        outFile << "add" << std::endl;
        outFile << "pop pointer 1" << std::endl;
        outFile << "push that 0" << std::endl;
    }
}

void JackVMVisitor::visit(BinaryExprAST &expr) {
    expr.lhs->accept(*this);
    expr.rhs->accept(*this);
    outFile << BINARY_OPERATOR_NAME(expr.op) << std::endl;
}

void JackVMVisitor::visit(UnaryExprAST &expr) {
    expr.operand->accept(*this);
    outFile << UNARY_OPERATOR_NAME(expr.op) << std::endl;
}

void JackVMVisitor::visit(CallExprAST &expr) {
    if (expr.target == "this") {
        outFile << "push pointer 0" << std::endl;
        for (const auto &arg: expr.args) {
            arg->accept(*this);
        }
        outFile << "call " << className << "." << expr.method << " " << expr.args.size() + 1 << std::endl;
    } else {
        auto targetClass = expr.target;
        auto nArgs = 0;
        if (localSymTable.contains(expr.target) || globalSymTable.contains(expr.target)) {
            // method call
            const auto &info = lookup(expr.target);
            outFile << "push " << SEGMENT_NAME(info->kind) << " " << info->index << std::endl;
            targetClass = info->type;
            nArgs++;
        }
        for (const auto &arg: expr.args) {
            arg->accept(*this);
            nArgs++;
        }
        outFile << "call " << targetClass << "." << expr.method << " " << nArgs << std::endl;
    }
}
