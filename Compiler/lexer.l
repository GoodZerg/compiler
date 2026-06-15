%{
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:4996)

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "parser.tab.hpp"

#define strdup _strdup

int lineno = 1;
extern FILE* yyin;
FILE* lex_log;

void log_token(const char* token_name, const char* text) {
    fprintf(lex_log, "Token: %-12s Lexeme: '%-20s' Line: %d\n",
            token_name, text, lineno);
}
%}

%option noyywrap
%option nounistd
%option never-interactive

%x COMMENT

digit       [0-9]
int_lit     {digit}+
letter      [a-zA-Z_]
id          {letter}({letter}|{digit})*
string_lit  \"([^"\\]|\\.)*\"
whitespace  [ \t\r]+
newline     \n

%%

"//"          { BEGIN(COMMENT); }
<COMMENT>.    { /* skip */ }
<COMMENT>\n   { lineno++; BEGIN(INITIAL); }

"let"         { log_token("LET", yytext); return LET; }
"fn"          { log_token("FN", yytext); return FN; }
"if"          { log_token("IF", yytext); return IF; }
"else"        { log_token("ELSE", yytext); return ELSE; }
"while"       { log_token("WHILE", yytext); return WHILE; }
"break"       { log_token("BREAK", yytext); return BREAK; }
"continue"    { log_token("CONTINUE", yytext); return CONTINUE; }
"print"       { log_token("PRINT", yytext); return PRINT; }
"return"      { log_token("RETURN", yytext); return RETURN; }
"i32"         { log_token("TYPE_I32", yytext); return T_I32; }
"i16"         { log_token("TYPE_I16", yytext); return T_I16; }
"str"         { log_token("TYPE_STR", yytext); return T_STR; }
"bool"        { log_token("TYPE_BOOL", yytext); return T_BOOL; }
"true"        { log_token("BOOL_LIT", yytext); yylval.str = strdup(yytext); return BOOL_LIT; }
"false"       { log_token("BOOL_LIT", yytext); yylval.str = strdup(yytext); return BOOL_LIT; }

"&&"          { log_token("AND", yytext); return AND; }
"||"          { log_token("OR", yytext); return OR; }
"<<"          { log_token("LSHIFT", yytext); return LSHIFT; }
">>"          { log_token("RSHIFT", yytext); return RSHIFT; }
"=="          { log_token("EQ", yytext); return EQ; }
"<="          { log_token("LE", yytext); return LE; }
">="          { log_token("GE", yytext); return GE; }
"!="          { log_token("NE", yytext); return NE; }
"<"           { log_token("LT", yytext); return '<'; }
">"           { log_token("GT", yytext); return '>'; }
"!"           { log_token("NOT", yytext); return '!'; }
"+"           { log_token("PLUS", yytext); return '+'; }
"-"           { log_token("MINUS", yytext); return '-'; }
"*"           { log_token("MUL", yytext); return '*'; }
"/"           { log_token("DIV", yytext); return '/'; }
"%"           { log_token("MOD", yytext); return '%'; }
"^"           { log_token("BITXOR", yytext); return '^'; }
"&"           { log_token("BITAND", yytext); return '&'; }
"|"           { log_token("BITOR", yytext); return '|'; }
"="           { log_token("ASSIGN", yytext); return '='; }
"["           { log_token("LBRACKET", yytext); return '['; }
"]"           { log_token("RBRACKET", yytext); return ']'; }
"{"           { log_token("LBRACE", yytext); return '{'; }
"}"           { log_token("RBRACE", yytext); return '}'; }
"("           { log_token("LPAREN", yytext); return '('; }
")"           { log_token("RPAREN", yytext); return ')'; }
":"           { log_token("COLON", yytext); return ':'; }
";"           { log_token("SEMICOLON", yytext); return ';'; }
","           { log_token("COMMA", yytext); return ','; }

{int_lit}     {
                log_token("INT_LIT", yytext);
                yylval.int_val = atoi(yytext);
                return INT_LIT;
             }

{string_lit}  {
                log_token("STR_LIT", yytext);
                int len = strlen(yytext);
                char* s = (char*) malloc(len-1);
                strncpy(s, yytext+1, len-2);
                s[len-2] = '\0';
                yylval.str = s;
                return STR_LIT;
             }

{id}          {
                log_token("ID", yytext);
                yylval.str = strdup(yytext);
                return ID;
             }

{newline}     { lineno++; }
{whitespace}  { /* ignore */ }

.             {
                fprintf(stderr, "Lexical error at line %d: unexpected character '%s'\n", lineno, yytext);
                exit(1);
             }

%%

void open_lex_log() {
    lex_log = fopen("log_lex.txt", "w");
    if (!lex_log) {
        perror("Cannot open log_lex.txt");
        exit(1);
    }
}

void close_lex_log() {
    if (lex_log) fclose(lex_log);
}