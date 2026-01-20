%code requires {
#include "ast.hpp"

#define KIND_IDX(x) ((x) - T_FIELD)
}

%{
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "ast.hpp"

int yylex();
void yyerror(std::unique_ptr<ClassAST> &ast, const char *s);
extern int yylineno;

using namespace std;
%}

%parse-param { std::unique_ptr<ClassAST> &ast }

%union {
    std::string                 *sval;
    int                         ival;
    BaseAST                     *ast;
    ExprAST                     *expr;
    StmtAST                     *stmt;
    VarDecAST                   *var_dec;
    ParamAST                    *param;
    SubroutineAST               *sub_dec;
    std::vector<StmtAST*>       *stmt_list;
    std::vector<VarDecAST*>     *var_list;
    std::vector<ParamAST*>      *param_list;
    std::vector<SubroutineAST*> *sub_list;
    std::vector<std::string>    *str_list;
    std::vector<ExprAST*>       *expr_list;
}

%token <sval> T_STRING_CONSTANT T_IDENTIFIER T_OPERATOR
%token <ival> T_CLASS T_CONSTRUCTOR T_FUNCTION T_METHOD
%token <ival> T_FIELD T_STATIC T_VAR T_ARG T_INT T_CHAR T_BOOLEAN T_VOID
%token <ival> T_TRUE T_FALSE T_NULL T_THIS
%token <ival> T_LET T_DO T_IF T_ELSE T_WHILE T_RETURN T_INTEGER_CONSTANT

%type <ival> class_var_kind subroutine_kind
%type <sval> type return_type
%type <ast> program class
%type <var_list> class_var_decs var_decs
%type <var_dec> class_var_dec var_dec
%type <str_list> var_name_list
%type <sub_list> subroutine_decs
%type <sub_dec> subroutine_dec
%type <param_list> parameter_list parameter_list_non_empty
%type <stmt_list> statements
%type <stmt> statement let_statement if_statement while_statement do_statement return_statement
%type <expr> expression term subroutine_call
%type <expr_list> expression_list expression_list_non_empty

%nonassoc IFX
%nonassoc T_ELSE

%%

program
    : class
    ;

class
    : T_CLASS T_IDENTIFIER '{' class_var_decs subroutine_decs '}'
        {
            vector<unique_ptr<VarDecAST>> var_decs;
            for (auto v : *$4) {
                var_decs.push_back(unique_ptr<VarDecAST>(v));
            }

            vector<unique_ptr<SubroutineAST>> subroutines;
            for (auto s : *$5) {
                subroutines.push_back(unique_ptr<SubroutineAST>(s));
            }

            ast = make_unique<ClassAST>(*$2, move(var_decs), move(subroutines));
            delete $2; delete $4; //delete $5;
        }
    ;

class_var_decs
    : /* empty */ { $$ = new vector<VarDecAST*>(); }
    | class_var_decs class_var_dec
        {
            $1->push_back($2);
            $$ = $1;
        }
    ;

class_var_dec
    : class_var_kind type var_name_list ';'
        {
            $$ = new VarDecAST($1, *$2, *$3);
            delete $2; delete $3;
        }
    ;

class_var_kind
    : T_STATIC  { $$ = T_STATIC; }
    | T_FIELD   { $$ = T_FIELD; }
    ;

type
    : T_INT         { $$ = new string("int"); }
    | T_CHAR        { $$ = new string("char"); }
    | T_BOOLEAN     { $$ = new string("boolean"); }
    | T_IDENTIFIER  { $$ = $1; }
    ;

var_name_list
    : T_IDENTIFIER
        {
            $$ = new vector<string>();
            $$->push_back(*$1);
            delete $1;
        }
    | var_name_list ',' T_IDENTIFIER
        {
            $1->push_back(*$3);
            delete $3;
            $$ = $1;
        }
    ;

subroutine_decs
    : /* empty */ {  $$ = new vector<SubroutineAST*>(); }
    | subroutine_decs subroutine_dec
        {
            $1->push_back($2);
            $$ = $1;
        }
    ;

subroutine_dec
    : subroutine_kind return_type T_IDENTIFIER '(' parameter_list ')' '{' var_decs statements '}'
        {
            vector<unique_ptr<ParamAST>> params;
            for (auto p : *$5) {
                params.push_back(unique_ptr<ParamAST>(p));
            }
            vector<unique_ptr<VarDecAST>> var_decs;
            for (auto v : *$8) {
                var_decs.push_back(unique_ptr<VarDecAST>(v));
            }
            vector<unique_ptr<StmtAST>> stmts;
            for (auto s : *$9) {
                stmts.push_back(unique_ptr<StmtAST>(s));
            }
            $$ = new SubroutineAST($1, *$2, *$3, move(params), move(var_decs), move(stmts));
            delete $2; delete $3; delete $5; delete $8; delete $9;
        }
    ;

subroutine_kind
    : T_CONSTRUCTOR  { $$ = T_CONSTRUCTOR; }
    | T_FUNCTION     { $$ = T_FUNCTION; }
    | T_METHOD       { $$ = T_METHOD; }
    ;

return_type
    : type          { $$ = $1; }
    | T_VOID        { $$ = new string("void"); }
    ;

parameter_list
    : /* empty */ {  $$ = new vector<ParamAST*>(); }
    | parameter_list_non_empty { $$ = $1; }
    ;

parameter_list_non_empty
    : type T_IDENTIFIER
        {
            $$ = new vector<ParamAST*>();
            $$->push_back(new ParamAST(*$1, *$2));
            delete $1; delete $2;
        }
    | parameter_list_non_empty ',' type T_IDENTIFIER
        {
            $1->push_back(new ParamAST(*$3, *$4));
            delete $3; delete $4;
            $$ = $1;
        }
    ;

var_decs
    : /* empty */ { $$ = new vector<VarDecAST*>(); }
    | var_decs var_dec
        {
            $1->push_back($2);
            $$ = $1;
        }
    ;

var_dec
    : T_VAR type var_name_list ';'
        {
            $$ = new VarDecAST(T_VAR, *$2, *$3);
            delete $2; delete $3;
        }
    ;

statements
    : /* empty */ { $$ = new vector<StmtAST*>(); }
    | statements statement
        {
            $1->push_back($2);
            $$ = $1;
        }
    ;

statement
    : let_statement
    | if_statement
    | while_statement
    | do_statement
    | return_statement
    ;

let_statement
    : T_LET T_IDENTIFIER T_OPERATOR expression ';'
        {
            if (*$3 != "=") {
                yyerror(ast, "Expected '=' in let statement");
            }
            $$ = new LetStmtAST(*$2, nullptr, unique_ptr<ExprAST>($4));
            delete $2; delete $3;
        }
    | T_LET T_IDENTIFIER '[' expression ']' T_OPERATOR expression ';'
        {
            if (*$6 != "=") {
                yyerror(ast, "Expected '=' in let statement");
            }
            $$ = new LetStmtAST(*$2, unique_ptr<ExprAST>($4), unique_ptr<ExprAST>($7));
            delete $2; delete $6;
        }
    ;

if_statement
    : T_IF '(' expression ')' '{' statements '}' %prec IFX
        {
            vector<unique_ptr<StmtAST>> then_stmts;
            for (auto s : *$6) {
                then_stmts.push_back(unique_ptr<StmtAST>(s));
            }
            $$ = new IfStmtAST(unique_ptr<ExprAST>($3), move(then_stmts), {});
            delete $6;
        }
    | T_IF '(' expression ')' '{' statements '}' T_ELSE '{' statements '}'
        {
            vector<unique_ptr<StmtAST>> then_stmts;
            for (auto s : *$6) {
                then_stmts.push_back(unique_ptr<StmtAST>(s));
            }
            vector<unique_ptr<StmtAST>> else_stmts;
            for (auto s : *$10) {
                else_stmts.push_back(unique_ptr<StmtAST>(s));
            }
            $$ = new IfStmtAST(unique_ptr<ExprAST>($3), move(then_stmts), move(else_stmts));
            delete $6; delete $10;
        }
    ;

while_statement
    : T_WHILE '(' expression ')' '{' statements '}'
        {
            vector<unique_ptr<StmtAST>> stmts;
            for (auto s : *$6) {
                stmts.push_back(unique_ptr<StmtAST>(s));
            }
            $$ = new WhileStmtAST(unique_ptr<ExprAST>($3), move(stmts));
            delete $6;
        }
    ;

do_statement
    : T_DO subroutine_call ';'
        {
            $$ = new DoStmtAST(unique_ptr<ExprAST>($2));
        }
    ;

return_statement
    : T_RETURN expression ';'
        {
            $$ = new ReturnStmtAST(unique_ptr<ExprAST>($2));
        }
    | T_RETURN ';' { $$ = new ReturnStmtAST(nullptr); }
    ;

expression
    : term { $$ = $1; }
    | expression T_OPERATOR term
        {
            $$ = new BinaryExprAST(unique_ptr<ExprAST>($1), *$2, unique_ptr<ExprAST>($3));
            delete $2;
        }
    ;

term
    : T_INTEGER_CONSTANT { $$ = new IntExprAST($1); }
    | T_STRING_CONSTANT { $$ = new StringExprAST(*$1); delete $1; }
    | T_TRUE { $$ = new KeywordExprAST(T_TRUE); }
    | T_FALSE { $$ = new KeywordExprAST(T_FALSE); }
    | T_NULL { $$ = new KeywordExprAST(T_NULL); }
    | T_THIS { $$ = new KeywordExprAST(T_THIS); }
    | T_IDENTIFIER { $$ = new VariableExprAST(*$1); delete $1; }
    | T_IDENTIFIER '[' expression ']' { $$ = new VariableExprAST(*$1, unique_ptr<ExprAST>($3)); delete $1; }
    | '(' expression ')' { $$ = $2; }
    | T_OPERATOR term { $$ = new UnaryExprAST(*$1, unique_ptr<ExprAST>($2)); delete $1; }
    | subroutine_call { $$ = $1; }
    ;

subroutine_call
    : T_IDENTIFIER '(' expression_list ')'
        {
            vector<unique_ptr<ExprAST>> args;
            for (auto e : *$3) {
                args.push_back(unique_ptr<ExprAST>(e));
            }
            $$ = new CallExprAST("this", *$1, move(args));
            delete $1; delete $3;
        }
    | T_IDENTIFIER '.' T_IDENTIFIER '(' expression_list ')'
        {
            vector<unique_ptr<ExprAST>> args;
            for (auto e : *$5) {
                args.push_back(unique_ptr<ExprAST>(e));
            }
            $$ = new CallExprAST(*$1, *$3, move(args));
            delete $1; delete $3; delete $5;
        }
    ;

expression_list
    : /* empty */ { $$ = new vector<ExprAST*>(); }
    | expression_list_non_empty { $$ = $1; }
    ;

expression_list_non_empty
    : expression
        {
            $$ = new vector<ExprAST*>();
            $$->push_back($1);
        }
    | expression_list_non_empty ',' expression
        {
            $1->push_back($3);
            $$ = $1;
        }
    ;

%%

void yyerror(std::unique_ptr<ClassAST> &ast, const char *s) {
    cerr << "Parser error: " << s << " in line " << yylineno << "." << endl;
}
