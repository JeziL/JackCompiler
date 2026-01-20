%{
#include <cstdlib>
#include <string>
#include <iostream>

#include "parser.tab.hpp"

using namespace std;
%}

%option noyywrap
%option nounput
%option noinput
%option yylineno

/* -------- DEFINITIONS -------- */

DIGIT           [0-9]
LETTER          [A-Za-z_]
IDENTIFIER      {LETTER}({LETTER}|{DIGIT})*
INTEGER         {DIGIT}+
STRING          \"([^\\\"\n]|\\.)*\"
OPERATOR        [\+\-\*\/&\|<>=~]
SYMBOL          [\{\}\(\)\[\]\.,;]

/* -------- RULES -------- */
%%

"class"                     { return T_CLASS; }
"constructor"               { return T_CONSTRUCTOR; }
"function"                  { return T_FUNCTION; }
"method"                    { return T_METHOD; }
"field"                     { return T_FIELD; }
"static"                    { return T_STATIC; }
"var"                       { return T_VAR; }
"int"                       { return T_INT; }
"char"                      { return T_CHAR; }
"boolean"                   { return T_BOOLEAN; }
"void"                      { return T_VOID; }
"true"                      { return T_TRUE; }
"false"                     { return T_FALSE; }
"null"                      { return T_NULL; }
"this"                      { return T_THIS; }
"let"                       { return T_LET; }
"do"                        { return T_DO; }
"if"                        { return T_IF; }
"else"                      { return T_ELSE; }
"while"                     { return T_WHILE; }
"return"                    { return T_RETURN; }

{INTEGER}                   { yylval.ival = strtol(yytext, nullptr, 0); return T_INTEGER_CONSTANT; }
{STRING}                    { yylval.sval = new string(yytext); return T_STRING_CONSTANT; }

{IDENTIFIER}                { yylval.sval = new string(yytext); return T_IDENTIFIER; }
{OPERATOR}                  { yylval.sval = new string(yytext); return T_OPERATOR; }

{SYMBOL}                    { return yytext[0]; }

"//".*                      { /* skip single-line comment */ }
"/*"([^*]|\*+[^*/])*\*+"/"  { /* skip multi-line comment */ }

[ \t\r\n]+                  { /* skip whitespace */ }

. {
    cerr << "Unknown character " << yytext << "at line " << yylineno << endl;
}
