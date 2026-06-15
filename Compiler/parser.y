%{
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:4996)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Ast.h"
#include "Semantic.h"
#include "Interpreter.h"
#include "Optimizer.h"

#define strdup _strdup

extern FILE* yyin;
FILE* parse_log;

int yylex();
void yyerror(const char *s);

ASTNode* new_node(NodeType type) {
    ASTNode* n = (ASTNode*) calloc(1, sizeof(ASTNode));
    n->type = type;
    return n;
}

ASTNode* new_id_node(char* name) {
    ASTNode* n = new_node(NODE_ID);
    n->name = name;
    return n;
}

ASTNode* new_int_node(int val) {
    ASTNode* n = new_node(NODE_INT);
    n->int_val = val;
    return n;
}

ASTNode* new_str_node(char* s) {
    ASTNode* n = new_node(NODE_STR);
    n->name = s;
    return n;
}

ASTNode* new_bool_node(char* s) {
    ASTNode* n = new_node(NODE_BOOL);
    n->name = s;
    return n;
}

ASTNode* append_stmt(ASTNode* list, ASTNode* stmt) {
    if (!list) return stmt;
    ASTNode* p = list;
    while (p->next) p = p->next;
    p->next = stmt;
    return list;
}

ASTNode* ast_root = NULL;

void print_indent(int level) {
    for (int i=0; i<level; i++) fprintf(parse_log, "  ");
}

void print_ast(ASTNode* node, int level);
void print_ast_list(ASTNode* list, int level) {
    ASTNode* p = list;
    while (p) {
        print_ast(p, level);
        p = p->next;
    }
}

void print_ast(ASTNode* node, int level) {
    if (!node) return;
    print_indent(level);
    switch(node->type) {
        case NODE_PROGRAM:
            fprintf(parse_log, "Program\n");
            print_ast_list(node->next, level+1);
            break;
        case NODE_VAR_DECL:
            fprintf(parse_log, "VarDecl: %s : %s", node->name, node->type_name);
            if (node->array_size > 0) fprintf(parse_log, "[%d]", node->array_size);
            if (node->init) {
                fprintf(parse_log, " =\n");
                print_ast(node->init, level+1);
            } else fprintf(parse_log, "\n");
            break;
        case NODE_ASSIGN:
            fprintf(parse_log, "Assign:\n");
            print_indent(level+1); fprintf(parse_log, "lhs:\n");
            print_ast(node->left, level+2);
            print_indent(level+1); fprintf(parse_log, "rhs:\n");
            print_ast(node->right, level+2);
            break;
        case NODE_IF:
            fprintf(parse_log, "If:\n");
            print_indent(level+1); fprintf(parse_log, "cond:\n");
            print_ast(node->cond, level+2);
            print_indent(level+1); fprintf(parse_log, "then:\n");
            print_ast(node->body, level+2);
            if (node->else_body) {
                print_indent(level+1); fprintf(parse_log, "else:\n");
                print_ast(node->else_body, level+2);
            }
            break;
        case NODE_WHILE:
            fprintf(parse_log, "While:\n");
            print_indent(level+1); fprintf(parse_log, "cond:\n");
            print_ast(node->cond, level+2);
            print_indent(level+1); fprintf(parse_log, "body:\n");
            print_ast(node->body, level+2);
            break;
        case NODE_BREAK:
            fprintf(parse_log, "Break\n"); break;
        case NODE_CONTINUE:
            fprintf(parse_log, "Continue\n"); break;
        case NODE_BLOCK:
            fprintf(parse_log, "Block\n");
            print_ast_list(node->body, level+1);
            break;
        case NODE_EXPR_STMT:
            fprintf(parse_log, "ExprStmt:\n");
            print_ast(node->left, level+1);
            break;
        case NODE_BINARY:
            fprintf(parse_log, "BinaryOp: '%c'\n", node->name ? node->name[0] : '?');
            print_ast(node->left, level+1);
            print_ast(node->right, level+1);
            break;
        case NODE_UNARY:
            fprintf(parse_log, "UnaryOp: '%c'\n", node->name ? node->name[0] : '?');
            print_ast(node->left, level+1);
            break;
        case NODE_CALL:
            fprintf(parse_log, "Call: %s\n", node->name);
            print_ast_list(node->args, level+1);
            break;
        case NODE_INDEX:
            fprintf(parse_log, "Index:\n");
            print_ast(node->left, level+1);
            print_ast(node->right, level+1);
            break;
        case NODE_ID:
            fprintf(parse_log, "Id: %s\n", node->name); break;
        case NODE_INT:
            fprintf(parse_log, "Int: %d\n", node->int_val); break;
        case NODE_STR:
            fprintf(parse_log, "String: \"%s\"\n", node->name); break;
        case NODE_BOOL:
            fprintf(parse_log, "Bool: %s\n", node->name); break;
        case NODE_FN_DEF:
            fprintf(parse_log, "FnDef: %s\n", node->name);
            print_indent(level+1); fprintf(parse_log, "params:\n");
            print_ast_list(node->params, level+2);
            print_indent(level+1); fprintf(parse_log, "return_type: %s\n", node->type_name);
            print_indent(level+1); fprintf(parse_log, "body:\n");
            print_ast(node->body, level+2);
            break;
        case NODE_RETURN:
            fprintf(parse_log, "Return:\n");
            if (node->left) print_ast(node->left, level+1);
            break;
        case NODE_PRINT:
            fprintf(parse_log, "Print:\n");
            print_ast(node->left, level+1);
            break;
    }
}

void open_lex_log();
void close_lex_log();

%}

%union {
    int int_val;
    char* str;
    struct ASTNode* node;
}

%token LET FN IF ELSE WHILE BREAK CONTINUE PRINT RETURN
%token T_I32 T_I16 T_STR T_BOOL
%token AND OR LSHIFT RSHIFT EQ LE GE NE
%token <str> ID STR_LIT BOOL_LIT
%token <int_val> INT_LIT

%type <node> program stmt_list stmt block var_decl assign_stmt if_stmt while_stmt
%type <node> break_stmt cont_stmt expr_stmt ret_stmt print_stmt fn_def param_list
%type <node> expr primary_expr binary_expr unary_expr call_expr index_expr
%type <node> type expr_list array_lit

%left '|'
%left '^'
%left '&'
%left LSHIFT RSHIFT
%left EQ NE '<' '>' LE GE
%left AND OR
%left '+' '-'
%left '*' '/' '%'
%right '!' NEG
%left '[' '('

%%

program
    : stmt_list {
        ast_root = new_node(NODE_PROGRAM);
        ast_root->next = $1;
    }
    ;

stmt_list
    : stmt { $$ = $1; }
    | stmt_list stmt { $$ = append_stmt($1, $2); }
    ;

stmt
    : var_decl
    | assign_stmt
    | if_stmt
    | while_stmt
    | break_stmt
    | cont_stmt
    | ret_stmt
    | print_stmt
    | expr_stmt
    | fn_def
    | block
    | ';'   { $$ = NULL; }
    ;

var_decl
    : LET ID ':' type ';' {
        ASTNode* n = new_node(NODE_VAR_DECL);
        n->name = $2;
        n->type_name = $4->name;
        n->array_size = $4->array_size;
        n->init = NULL;
        $$ = n;
    }
    | LET ID ':' type '=' expr ';' {
        ASTNode* n = new_node(NODE_VAR_DECL);
        n->name = $2;
        n->type_name = $4->name;
        n->array_size = $4->array_size;
        n->init = $6;
        $$ = n;
    }
    ;

type
    : T_I32     { $$ = new_node(NODE_ID); $$->name = strdup("i32"); $$->array_size = 0; }
    | T_I16     { $$ = new_node(NODE_ID); $$->name = strdup("i16"); $$->array_size = 0; }
    | T_STR     { $$ = new_node(NODE_ID); $$->name = strdup("str"); $$->array_size = 0; }
    | T_BOOL    { $$ = new_node(NODE_ID); $$->name = strdup("bool"); $$->array_size = 0; }
    | type '[' INT_LIT ']' { $1->array_size = $3; $$ = $1; }
    ;

assign_stmt
    : ID '=' expr ';' {
        ASTNode* n = new_node(NODE_ASSIGN);
        n->left = new_id_node($1);
        n->right = $3;
        $$ = n;
    }
    | index_expr '=' expr ';' {
        ASTNode* n = new_node(NODE_ASSIGN);
        n->left = $1;
        n->right = $3;
        $$ = n;
    }
    ;

if_stmt
    : IF '(' expr ')' block {
        ASTNode* n = new_node(NODE_IF);
        n->cond = $3;
        n->body = $5;
        n->else_body = NULL;
        $$ = n;
    }
    | IF '(' expr ')' block ELSE block {
        ASTNode* n = new_node(NODE_IF);
        n->cond = $3;
        n->body = $5;
        n->else_body = $7;
        $$ = n;
    }
    ;

while_stmt
    : WHILE '(' expr ')' block {
        ASTNode* n = new_node(NODE_WHILE);
        n->cond = $3;
        n->body = $5;
        $$ = n;
    }
    ;

break_stmt
    : BREAK ';' { $$ = new_node(NODE_BREAK); }
    ;

cont_stmt
    : CONTINUE ';' { $$ = new_node(NODE_CONTINUE); }
    ;

ret_stmt
    : RETURN expr ';' {
        ASTNode* n = new_node(NODE_RETURN);
        n->left = $2;
        $$ = n;
    }
    ;

print_stmt
    : PRINT '(' expr ')' ';' {
        ASTNode* n = new_node(NODE_PRINT);
        n->left = $3;
        $$ = n;
    }
    ;

expr_stmt
    : expr ';' {
        ASTNode* n = new_node(NODE_EXPR_STMT);
        n->left = $1;
        $$ = n;
    }
    ;

block
    : '{' stmt_list '}' {
        ASTNode* n = new_node(NODE_BLOCK);
        n->body = $2;   /* изменено: используем body */
        $$ = n;
    }
    ;

fn_def
    : FN ID '(' param_list ')' ':' type block {
        ASTNode* n = new_node(NODE_FN_DEF);
        n->name = $2;
        n->params = $4;
        n->type_name = $7->name;
        n->body = $8;
        $$ = n;
    }
    | FN ID '(' ')' ':' type block {
        ASTNode* n = new_node(NODE_FN_DEF);
        n->name = $2;
        n->params = NULL;
        n->type_name = $6->name;
        n->body = $7;
        $$ = n;
    }
    ;

param_list
    : ID ':' type {
        ASTNode* n = new_node(NODE_VAR_DECL);
        n->name = $1;
        n->type_name = $3->name;
        n->array_size = $3->array_size;
        n->init = NULL;
        $$ = n;
    }
    | param_list ',' ID ':' type {
        ASTNode* n = new_node(NODE_VAR_DECL);
        n->name = $3;
        n->type_name = $5->name;
        n->array_size = $5->array_size;
        n->init = NULL;
        $$ = append_stmt($1, n);
    }
    ;

expr : binary_expr ;

binary_expr
    : unary_expr
    | binary_expr '+' binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("+"); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr '-' binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("-"); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr '*' binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("*"); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr '/' binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("/"); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr '%' binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("%"); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr '<' binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("<"); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr '>' binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup(">"); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr EQ binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("=="); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr NE binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("!="); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr LE binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("<="); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr GE binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup(">="); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr AND binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("&&"); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr OR binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("||"); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr '&' binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("&"); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr '|' binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("|"); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr '^' binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("^"); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr LSHIFT binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("<<"); n->left = $1; n->right = $3; $$ = n;
    }
    | binary_expr RSHIFT binary_expr {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup(">>"); n->left = $1; n->right = $3; $$ = n;
    }
    ;

unary_expr
    : primary_expr
    | '-' unary_expr %prec NEG {
        ASTNode* n = new_node(NODE_UNARY); n->name = strdup("-"); n->left = $2; $$ = n;
    }
    | '!' unary_expr {
        ASTNode* n = new_node(NODE_UNARY); n->name = strdup("!"); n->left = $2; $$ = n;
    }
    ;

primary_expr
    : INT_LIT          { $$ = new_int_node($1); }
    | STR_LIT          { $$ = new_str_node($1); }
    | BOOL_LIT         { $$ = new_bool_node($1); }
    | ID               { $$ = new_id_node($1); }
    | call_expr
    | index_expr
    | '(' expr ')'     { $$ = $2; }
    | array_lit
    ;

call_expr
    : ID '(' ')' {
        ASTNode* n = new_node(NODE_CALL); n->name = $1; n->args = NULL; $$ = n;
    }
    | ID '(' expr_list ')' {
        ASTNode* n = new_node(NODE_CALL); n->name = $1; n->args = $3; $$ = n;
    }
    ;

expr_list
    : expr { $$ = $1; }
    | expr_list ',' expr { $$ = append_stmt($1, $3); }
    ;

index_expr
    : primary_expr '[' expr ']' {
        ASTNode* n = new_node(NODE_INDEX); n->left = $1; n->right = $3; $$ = n;
    }
    ;

array_lit
    : '[' ']' {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("[]"); $$ = n;
    }
    | '[' expr_list ']' {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("[]"); n->left = $2; $$ = n;
    }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Syntax error: %s\n", s);
    exit(1);
}

int main(int argc, char** argv) {
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            perror("Cannot open source file");
            return 1;
        }
    } else {
        yyin = stdin;
    }

    open_lex_log();
    if (yyparse() == 0) {
        printf("Parsing completed successfully.\n");
        parse_log = fopen("log_parse.txt", "w");
        if (parse_log) {
            print_ast(ast_root, 0);
            fclose(parse_log);
        } else {
            fprintf(stderr, "Cannot create log_parse.txt\n");
        }
        if (SemanticAnalyzer::analyze(ast_root)) {

			ast_root = Optimizer::optimize(ast_root);
			print_optimized_ast("log_optim.txt", ast_root);

            Interpreter::interpret(ast_root);
        }
    } else {
        printf("Errors detected during parsing.\n");
    }
    close_lex_log();
    return 0;
}