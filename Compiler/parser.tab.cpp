/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "parser.y"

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


#line 248 "parser.tab.cpp"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.hpp"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_LET = 3,                        /* LET  */
  YYSYMBOL_FN = 4,                         /* FN  */
  YYSYMBOL_IF = 5,                         /* IF  */
  YYSYMBOL_ELSE = 6,                       /* ELSE  */
  YYSYMBOL_WHILE = 7,                      /* WHILE  */
  YYSYMBOL_BREAK = 8,                      /* BREAK  */
  YYSYMBOL_CONTINUE = 9,                   /* CONTINUE  */
  YYSYMBOL_PRINT = 10,                     /* PRINT  */
  YYSYMBOL_RETURN = 11,                    /* RETURN  */
  YYSYMBOL_T_I32 = 12,                     /* T_I32  */
  YYSYMBOL_T_I16 = 13,                     /* T_I16  */
  YYSYMBOL_T_STR = 14,                     /* T_STR  */
  YYSYMBOL_T_BOOL = 15,                    /* T_BOOL  */
  YYSYMBOL_AND = 16,                       /* AND  */
  YYSYMBOL_OR = 17,                        /* OR  */
  YYSYMBOL_LSHIFT = 18,                    /* LSHIFT  */
  YYSYMBOL_RSHIFT = 19,                    /* RSHIFT  */
  YYSYMBOL_EQ = 20,                        /* EQ  */
  YYSYMBOL_LE = 21,                        /* LE  */
  YYSYMBOL_GE = 22,                        /* GE  */
  YYSYMBOL_NE = 23,                        /* NE  */
  YYSYMBOL_ID = 24,                        /* ID  */
  YYSYMBOL_STR_LIT = 25,                   /* STR_LIT  */
  YYSYMBOL_BOOL_LIT = 26,                  /* BOOL_LIT  */
  YYSYMBOL_INT_LIT = 27,                   /* INT_LIT  */
  YYSYMBOL_28_ = 28,                       /* '|'  */
  YYSYMBOL_29_ = 29,                       /* '^'  */
  YYSYMBOL_30_ = 30,                       /* '&'  */
  YYSYMBOL_31_ = 31,                       /* '<'  */
  YYSYMBOL_32_ = 32,                       /* '>'  */
  YYSYMBOL_33_ = 33,                       /* '+'  */
  YYSYMBOL_34_ = 34,                       /* '-'  */
  YYSYMBOL_35_ = 35,                       /* '*'  */
  YYSYMBOL_36_ = 36,                       /* '/'  */
  YYSYMBOL_37_ = 37,                       /* '%'  */
  YYSYMBOL_38_ = 38,                       /* '!'  */
  YYSYMBOL_NEG = 39,                       /* NEG  */
  YYSYMBOL_40_ = 40,                       /* '['  */
  YYSYMBOL_41_ = 41,                       /* '('  */
  YYSYMBOL_42_ = 42,                       /* ';'  */
  YYSYMBOL_43_ = 43,                       /* ':'  */
  YYSYMBOL_44_ = 44,                       /* '='  */
  YYSYMBOL_45_ = 45,                       /* ']'  */
  YYSYMBOL_46_ = 46,                       /* ')'  */
  YYSYMBOL_47_ = 47,                       /* '{'  */
  YYSYMBOL_48_ = 48,                       /* '}'  */
  YYSYMBOL_49_ = 49,                       /* ','  */
  YYSYMBOL_YYACCEPT = 50,                  /* $accept  */
  YYSYMBOL_program = 51,                   /* program  */
  YYSYMBOL_stmt_list = 52,                 /* stmt_list  */
  YYSYMBOL_stmt = 53,                      /* stmt  */
  YYSYMBOL_var_decl = 54,                  /* var_decl  */
  YYSYMBOL_type = 55,                      /* type  */
  YYSYMBOL_assign_stmt = 56,               /* assign_stmt  */
  YYSYMBOL_if_stmt = 57,                   /* if_stmt  */
  YYSYMBOL_while_stmt = 58,                /* while_stmt  */
  YYSYMBOL_break_stmt = 59,                /* break_stmt  */
  YYSYMBOL_cont_stmt = 60,                 /* cont_stmt  */
  YYSYMBOL_ret_stmt = 61,                  /* ret_stmt  */
  YYSYMBOL_print_stmt = 62,                /* print_stmt  */
  YYSYMBOL_expr_stmt = 63,                 /* expr_stmt  */
  YYSYMBOL_block = 64,                     /* block  */
  YYSYMBOL_fn_def = 65,                    /* fn_def  */
  YYSYMBOL_param_list = 66,                /* param_list  */
  YYSYMBOL_expr = 67,                      /* expr  */
  YYSYMBOL_binary_expr = 68,               /* binary_expr  */
  YYSYMBOL_unary_expr = 69,                /* unary_expr  */
  YYSYMBOL_primary_expr = 70,              /* primary_expr  */
  YYSYMBOL_call_expr = 71,                 /* call_expr  */
  YYSYMBOL_expr_list = 72,                 /* expr_list  */
  YYSYMBOL_index_expr = 73,                /* index_expr  */
  YYSYMBOL_array_lit = 74                  /* array_lit  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  59
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   293

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  50
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  25
/* YYNRULES -- Number of rules.  */
#define YYNRULES  76
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  156

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   283


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    38,     2,     2,     2,    37,    30,     2,
      41,    46,    35,    33,    49,    34,     2,    36,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    43,    42,
      31,    44,    32,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    40,     2,    45,    29,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    47,    28,    48,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    39
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   209,   209,   216,   217,   221,   222,   223,   224,   225,
     226,   227,   228,   229,   230,   231,   232,   236,   244,   255,
     256,   257,   258,   259,   263,   269,   278,   285,   295,   304,
     308,   312,   320,   328,   336,   344,   352,   363,   371,   381,
     384,   385,   388,   391,   394,   397,   400,   403,   406,   409,
     412,   415,   418,   421,   424,   427,   430,   433,   436,   442,
     443,   446,   452,   453,   454,   455,   456,   457,   458,   459,
     463,   466,   472,   473,   477,   483,   486
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "LET", "FN", "IF",
  "ELSE", "WHILE", "BREAK", "CONTINUE", "PRINT", "RETURN", "T_I32",
  "T_I16", "T_STR", "T_BOOL", "AND", "OR", "LSHIFT", "RSHIFT", "EQ", "LE",
  "GE", "NE", "ID", "STR_LIT", "BOOL_LIT", "INT_LIT", "'|'", "'^'", "'&'",
  "'<'", "'>'", "'+'", "'-'", "'*'", "'/'", "'%'", "'!'", "NEG", "'['",
  "'('", "';'", "':'", "'='", "']'", "')'", "'{'", "'}'", "','", "$accept",
  "program", "stmt_list", "stmt", "var_decl", "type", "assign_stmt",
  "if_stmt", "while_stmt", "break_stmt", "cont_stmt", "ret_stmt",
  "print_stmt", "expr_stmt", "block", "fn_def", "param_list", "expr",
  "binary_expr", "unary_expr", "primary_expr", "call_expr", "expr_list",
  "index_expr", "array_lit", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-70)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      53,   -20,   -18,   -13,    -4,   -16,     3,    14,   252,   -21,
     -70,   -70,   -70,   252,   252,   212,   252,   -70,    53,    71,
      53,   -70,   -70,   -70,   -70,   -70,   -70,   -70,   -70,   -70,
     -70,   -70,   -70,    39,   110,   -70,    42,   -70,    41,   -70,
      43,    47,   252,   252,   -70,   -70,   252,    49,    68,   -70,
      77,   252,   -70,   -70,   -70,   -70,   -27,    66,     6,   -70,
     -70,   -70,   252,   252,   252,   252,   252,   252,   252,   252,
     252,   252,   252,   252,   252,   252,   252,   252,   252,   252,
     252,   252,    37,   -22,    67,    70,    73,   -70,   -70,   -10,
      78,   -70,   252,   -70,   -70,    72,    72,   198,   198,   189,
     189,   189,   189,   132,   154,   176,   189,   189,    62,    62,
     -70,   -70,   -70,    69,    79,   -70,   -70,   -70,   -70,   -15,
      81,    91,    21,    75,    75,    93,   -70,   -70,   -70,   -70,
     -70,   109,   -70,   252,    37,    37,    94,   133,   150,   -70,
     -70,   113,   117,   120,   -35,    37,   135,    75,   -70,   -70,
     -70,   -35,    37,   -70,   -70,   120
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     0,     0,     0,     0,     0,    65,
      63,    64,    62,     0,     0,     0,     0,    16,     0,     0,
       2,     3,     5,     6,     7,     8,     9,    10,    11,    12,
      13,    15,    14,     0,    39,    40,    59,    66,    67,    69,
       0,     0,     0,     0,    29,    30,     0,    65,     0,    67,
       0,     0,    60,    61,    75,    72,     0,     0,     0,     1,
       4,    33,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    31,    70,     0,
       0,    76,     0,    68,    34,    52,    53,    57,    58,    48,
      50,    51,    49,    55,    56,    54,    46,    47,    41,    42,
      43,    44,    45,     0,     0,    19,    20,    21,    22,     0,
       0,     0,     0,     0,     0,     0,    71,    24,    73,    74,
      25,     0,    17,     0,     0,     0,     0,     0,    26,    28,
      32,     0,     0,    37,     0,     0,     0,     0,    23,    18,
      36,     0,     0,    27,    35,    38
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -70,   -70,   161,   -17,   -70,   -69,   -70,   -70,   -70,   -70,
     -70,   -70,   -70,   -70,   -55,   -70,   -70,    -8,   196,    61,
     -70,   -70,   130,     1,   -70
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,    19,    20,    21,    22,   119,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,   122,    33,    34,    35,
      36,    37,    56,    49,    39
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      48,    38,   120,    60,    40,   131,    41,    55,    57,     1,
       2,     3,    18,     4,     5,     6,     7,     8,    91,    38,
      50,    38,    92,    51,   121,   131,    44,   132,    42,   133,
       9,    10,    11,    12,    84,    85,   126,    43,    86,    92,
      13,    60,    55,    90,    14,    45,    15,    16,    17,   115,
     116,   117,   118,    18,    94,    46,     1,     2,     3,    38,
       4,     5,     6,     7,     8,   143,   144,   136,   138,   139,
     137,    59,   113,   114,    52,    53,   151,     9,    10,    11,
      12,    61,    80,   155,   128,    81,    82,    13,    83,   150,
      50,    14,   153,    15,    16,    17,   154,    77,    78,    79,
      18,    47,    10,    11,    12,    75,    76,    77,    78,    79,
      87,    13,    93,   123,   129,    14,   124,    15,    16,   125,
     127,   130,    18,    88,   134,   142,    62,    63,    64,    65,
      66,    67,    68,    69,   135,   140,   141,   145,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    62,    63,
      64,    65,    66,    67,    68,    69,   147,   146,   148,   149,
     131,    71,    72,    73,    74,    75,    76,    77,    78,    79,
      62,    63,    64,    65,    66,    67,    68,    69,   152,    58,
      89,     0,     0,     0,    72,    73,    74,    75,    76,    77,
      78,    79,    62,    63,    64,    65,    66,    67,    68,    69,
       0,     0,     0,     0,     0,    62,    63,    73,    74,    75,
      76,    77,    78,    79,    62,    63,     0,     0,    66,    67,
      68,    69,    75,    76,    77,    78,    79,     0,     0,    73,
      74,    75,    76,    77,    78,    79,    47,    10,    11,    12,
       0,     0,     0,     0,     0,     0,    13,     0,     0,     0,
      14,     0,    15,    16,     0,     0,     0,    54,    95,    96,
      97,    98,    99,   100,   101,   102,   103,   104,   105,   106,
     107,   108,   109,   110,   111,   112,    47,    10,    11,    12,
       0,     0,     0,     0,     0,     0,    13,     0,     0,     0,
      14,     0,    15,    16
};

static const yytype_int16 yycheck[] =
{
       8,     0,    24,    20,    24,    40,    24,    15,    16,     3,
       4,     5,    47,     7,     8,     9,    10,    11,    45,    18,
      41,    20,    49,    44,    46,    40,    42,    42,    41,    44,
      24,    25,    26,    27,    42,    43,    46,    41,    46,    49,
      34,    58,    50,    51,    38,    42,    40,    41,    42,    12,
      13,    14,    15,    47,    48,    41,     3,     4,     5,    58,
       7,     8,     9,    10,    11,   134,   135,    46,   123,   124,
      49,     0,    80,    81,    13,    14,   145,    24,    25,    26,
      27,    42,    40,   152,    92,    44,    43,    34,    41,   144,
      41,    38,   147,    40,    41,    42,   151,    35,    36,    37,
      47,    24,    25,    26,    27,    33,    34,    35,    36,    37,
      42,    34,    46,    46,    45,    38,    46,    40,    41,    46,
      42,    42,    47,    46,    43,   133,    16,    17,    18,    19,
      20,    21,    22,    23,    43,    42,    27,    43,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    16,    17,
      18,    19,    20,    21,    22,    23,     6,    24,    45,    42,
      40,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      16,    17,    18,    19,    20,    21,    22,    23,    43,    18,
      50,    -1,    -1,    -1,    30,    31,    32,    33,    34,    35,
      36,    37,    16,    17,    18,    19,    20,    21,    22,    23,
      -1,    -1,    -1,    -1,    -1,    16,    17,    31,    32,    33,
      34,    35,    36,    37,    16,    17,    -1,    -1,    20,    21,
      22,    23,    33,    34,    35,    36,    37,    -1,    -1,    31,
      32,    33,    34,    35,    36,    37,    24,    25,    26,    27,
      -1,    -1,    -1,    -1,    -1,    -1,    34,    -1,    -1,    -1,
      38,    -1,    40,    41,    -1,    -1,    -1,    45,    62,    63,
      64,    65,    66,    67,    68,    69,    70,    71,    72,    73,
      74,    75,    76,    77,    78,    79,    24,    25,    26,    27,
      -1,    -1,    -1,    -1,    -1,    -1,    34,    -1,    -1,    -1,
      38,    -1,    40,    41
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,     4,     5,     7,     8,     9,    10,    11,    24,
      25,    26,    27,    34,    38,    40,    41,    42,    47,    51,
      52,    53,    54,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    67,    68,    69,    70,    71,    73,    74,
      24,    24,    41,    41,    42,    42,    41,    24,    67,    73,
      41,    44,    69,    69,    45,    67,    72,    67,    52,     0,
      53,    42,    16,    17,    18,    19,    20,    21,    22,    23,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      40,    44,    43,    41,    67,    67,    67,    42,    46,    72,
      67,    45,    49,    46,    48,    68,    68,    68,    68,    68,
      68,    68,    68,    68,    68,    68,    68,    68,    68,    68,
      68,    68,    68,    67,    67,    12,    13,    14,    15,    55,
      24,    46,    66,    46,    46,    46,    46,    42,    67,    45,
      42,    40,    42,    44,    43,    43,    46,    49,    64,    64,
      42,    27,    67,    55,    55,    43,    24,     6,    45,    42,
      64,    55,    43,    64,    64,    55
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    50,    51,    52,    52,    53,    53,    53,    53,    53,
      53,    53,    53,    53,    53,    53,    53,    54,    54,    55,
      55,    55,    55,    55,    56,    56,    57,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    65,    66,    66,    67,
      68,    68,    68,    68,    68,    68,    68,    68,    68,    68,
      68,    68,    68,    68,    68,    68,    68,    68,    68,    69,
      69,    69,    70,    70,    70,    70,    70,    70,    70,    70,
      71,    71,    72,    72,    73,    74,    74
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     5,     7,     1,
       1,     1,     1,     4,     4,     4,     5,     7,     5,     2,
       2,     3,     5,     2,     3,     8,     7,     3,     5,     1,
       1,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     1,
       2,     2,     1,     1,     1,     1,     1,     1,     3,     1,
       3,     4,     1,     3,     4,     2,     3
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: stmt_list  */
#line 209 "parser.y"
                {
        ast_root = new_node(NODE_PROGRAM);
        ast_root->next = (yyvsp[0].node);
    }
#line 1438 "parser.tab.cpp"
    break;

  case 3: /* stmt_list: stmt  */
#line 216 "parser.y"
           { (yyval.node) = (yyvsp[0].node); }
#line 1444 "parser.tab.cpp"
    break;

  case 4: /* stmt_list: stmt_list stmt  */
#line 217 "parser.y"
                     { (yyval.node) = append_stmt((yyvsp[-1].node), (yyvsp[0].node)); }
#line 1450 "parser.tab.cpp"
    break;

  case 16: /* stmt: ';'  */
#line 232 "parser.y"
            { (yyval.node) = NULL; }
#line 1456 "parser.tab.cpp"
    break;

  case 17: /* var_decl: LET ID ':' type ';'  */
#line 236 "parser.y"
                          {
        ASTNode* n = new_node(NODE_VAR_DECL);
        n->name = (yyvsp[-3].str);
        n->type_name = (yyvsp[-1].node)->name;
        n->array_size = (yyvsp[-1].node)->array_size;
        n->init = NULL;
        (yyval.node) = n;
    }
#line 1469 "parser.tab.cpp"
    break;

  case 18: /* var_decl: LET ID ':' type '=' expr ';'  */
#line 244 "parser.y"
                                   {
        ASTNode* n = new_node(NODE_VAR_DECL);
        n->name = (yyvsp[-5].str);
        n->type_name = (yyvsp[-3].node)->name;
        n->array_size = (yyvsp[-3].node)->array_size;
        n->init = (yyvsp[-1].node);
        (yyval.node) = n;
    }
#line 1482 "parser.tab.cpp"
    break;

  case 19: /* type: T_I32  */
#line 255 "parser.y"
                { (yyval.node) = new_node(NODE_ID); (yyval.node)->name = strdup("i32"); (yyval.node)->array_size = 0; }
#line 1488 "parser.tab.cpp"
    break;

  case 20: /* type: T_I16  */
#line 256 "parser.y"
                { (yyval.node) = new_node(NODE_ID); (yyval.node)->name = strdup("i16"); (yyval.node)->array_size = 0; }
#line 1494 "parser.tab.cpp"
    break;

  case 21: /* type: T_STR  */
#line 257 "parser.y"
                { (yyval.node) = new_node(NODE_ID); (yyval.node)->name = strdup("str"); (yyval.node)->array_size = 0; }
#line 1500 "parser.tab.cpp"
    break;

  case 22: /* type: T_BOOL  */
#line 258 "parser.y"
                { (yyval.node) = new_node(NODE_ID); (yyval.node)->name = strdup("bool"); (yyval.node)->array_size = 0; }
#line 1506 "parser.tab.cpp"
    break;

  case 23: /* type: type '[' INT_LIT ']'  */
#line 259 "parser.y"
                           { (yyvsp[-3].node)->array_size = (yyvsp[-1].int_val); (yyval.node) = (yyvsp[-3].node); }
#line 1512 "parser.tab.cpp"
    break;

  case 24: /* assign_stmt: ID '=' expr ';'  */
#line 263 "parser.y"
                      {
        ASTNode* n = new_node(NODE_ASSIGN);
        n->left = new_id_node((yyvsp[-3].str));
        n->right = (yyvsp[-1].node);
        (yyval.node) = n;
    }
#line 1523 "parser.tab.cpp"
    break;

  case 25: /* assign_stmt: index_expr '=' expr ';'  */
#line 269 "parser.y"
                              {
        ASTNode* n = new_node(NODE_ASSIGN);
        n->left = (yyvsp[-3].node);
        n->right = (yyvsp[-1].node);
        (yyval.node) = n;
    }
#line 1534 "parser.tab.cpp"
    break;

  case 26: /* if_stmt: IF '(' expr ')' block  */
#line 278 "parser.y"
                            {
        ASTNode* n = new_node(NODE_IF);
        n->cond = (yyvsp[-2].node);
        n->body = (yyvsp[0].node);
        n->else_body = NULL;
        (yyval.node) = n;
    }
#line 1546 "parser.tab.cpp"
    break;

  case 27: /* if_stmt: IF '(' expr ')' block ELSE block  */
#line 285 "parser.y"
                                       {
        ASTNode* n = new_node(NODE_IF);
        n->cond = (yyvsp[-4].node);
        n->body = (yyvsp[-2].node);
        n->else_body = (yyvsp[0].node);
        (yyval.node) = n;
    }
#line 1558 "parser.tab.cpp"
    break;

  case 28: /* while_stmt: WHILE '(' expr ')' block  */
#line 295 "parser.y"
                               {
        ASTNode* n = new_node(NODE_WHILE);
        n->cond = (yyvsp[-2].node);
        n->body = (yyvsp[0].node);
        (yyval.node) = n;
    }
#line 1569 "parser.tab.cpp"
    break;

  case 29: /* break_stmt: BREAK ';'  */
#line 304 "parser.y"
                { (yyval.node) = new_node(NODE_BREAK); }
#line 1575 "parser.tab.cpp"
    break;

  case 30: /* cont_stmt: CONTINUE ';'  */
#line 308 "parser.y"
                   { (yyval.node) = new_node(NODE_CONTINUE); }
#line 1581 "parser.tab.cpp"
    break;

  case 31: /* ret_stmt: RETURN expr ';'  */
#line 312 "parser.y"
                      {
        ASTNode* n = new_node(NODE_RETURN);
        n->left = (yyvsp[-1].node);
        (yyval.node) = n;
    }
#line 1591 "parser.tab.cpp"
    break;

  case 32: /* print_stmt: PRINT '(' expr ')' ';'  */
#line 320 "parser.y"
                             {
        ASTNode* n = new_node(NODE_PRINT);
        n->left = (yyvsp[-2].node);
        (yyval.node) = n;
    }
#line 1601 "parser.tab.cpp"
    break;

  case 33: /* expr_stmt: expr ';'  */
#line 328 "parser.y"
               {
        ASTNode* n = new_node(NODE_EXPR_STMT);
        n->left = (yyvsp[-1].node);
        (yyval.node) = n;
    }
#line 1611 "parser.tab.cpp"
    break;

  case 34: /* block: '{' stmt_list '}'  */
#line 336 "parser.y"
                        {
        ASTNode* n = new_node(NODE_BLOCK);
        n->body = (yyvsp[-1].node);   /* изменено: используем body */
        (yyval.node) = n;
    }
#line 1621 "parser.tab.cpp"
    break;

  case 35: /* fn_def: FN ID '(' param_list ')' ':' type block  */
#line 344 "parser.y"
                                              {
        ASTNode* n = new_node(NODE_FN_DEF);
        n->name = (yyvsp[-6].str);
        n->params = (yyvsp[-4].node);
        n->type_name = (yyvsp[-1].node)->name;
        n->body = (yyvsp[0].node);
        (yyval.node) = n;
    }
#line 1634 "parser.tab.cpp"
    break;

  case 36: /* fn_def: FN ID '(' ')' ':' type block  */
#line 352 "parser.y"
                                   {
        ASTNode* n = new_node(NODE_FN_DEF);
        n->name = (yyvsp[-5].str);
        n->params = NULL;
        n->type_name = (yyvsp[-1].node)->name;
        n->body = (yyvsp[0].node);
        (yyval.node) = n;
    }
#line 1647 "parser.tab.cpp"
    break;

  case 37: /* param_list: ID ':' type  */
#line 363 "parser.y"
                  {
        ASTNode* n = new_node(NODE_VAR_DECL);
        n->name = (yyvsp[-2].str);
        n->type_name = (yyvsp[0].node)->name;
        n->array_size = (yyvsp[0].node)->array_size;
        n->init = NULL;
        (yyval.node) = n;
    }
#line 1660 "parser.tab.cpp"
    break;

  case 38: /* param_list: param_list ',' ID ':' type  */
#line 371 "parser.y"
                                 {
        ASTNode* n = new_node(NODE_VAR_DECL);
        n->name = (yyvsp[-2].str);
        n->type_name = (yyvsp[0].node)->name;
        n->array_size = (yyvsp[0].node)->array_size;
        n->init = NULL;
        (yyval.node) = append_stmt((yyvsp[-4].node), n);
    }
#line 1673 "parser.tab.cpp"
    break;

  case 41: /* binary_expr: binary_expr '+' binary_expr  */
#line 385 "parser.y"
                                  {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("+"); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1681 "parser.tab.cpp"
    break;

  case 42: /* binary_expr: binary_expr '-' binary_expr  */
#line 388 "parser.y"
                                  {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("-"); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1689 "parser.tab.cpp"
    break;

  case 43: /* binary_expr: binary_expr '*' binary_expr  */
#line 391 "parser.y"
                                  {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("*"); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1697 "parser.tab.cpp"
    break;

  case 44: /* binary_expr: binary_expr '/' binary_expr  */
#line 394 "parser.y"
                                  {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("/"); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1705 "parser.tab.cpp"
    break;

  case 45: /* binary_expr: binary_expr '%' binary_expr  */
#line 397 "parser.y"
                                  {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("%"); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1713 "parser.tab.cpp"
    break;

  case 46: /* binary_expr: binary_expr '<' binary_expr  */
#line 400 "parser.y"
                                  {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("<"); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1721 "parser.tab.cpp"
    break;

  case 47: /* binary_expr: binary_expr '>' binary_expr  */
#line 403 "parser.y"
                                  {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup(">"); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1729 "parser.tab.cpp"
    break;

  case 48: /* binary_expr: binary_expr EQ binary_expr  */
#line 406 "parser.y"
                                 {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("=="); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1737 "parser.tab.cpp"
    break;

  case 49: /* binary_expr: binary_expr NE binary_expr  */
#line 409 "parser.y"
                                 {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("!="); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1745 "parser.tab.cpp"
    break;

  case 50: /* binary_expr: binary_expr LE binary_expr  */
#line 412 "parser.y"
                                 {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("<="); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1753 "parser.tab.cpp"
    break;

  case 51: /* binary_expr: binary_expr GE binary_expr  */
#line 415 "parser.y"
                                 {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup(">="); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1761 "parser.tab.cpp"
    break;

  case 52: /* binary_expr: binary_expr AND binary_expr  */
#line 418 "parser.y"
                                  {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("&&"); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1769 "parser.tab.cpp"
    break;

  case 53: /* binary_expr: binary_expr OR binary_expr  */
#line 421 "parser.y"
                                 {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("||"); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1777 "parser.tab.cpp"
    break;

  case 54: /* binary_expr: binary_expr '&' binary_expr  */
#line 424 "parser.y"
                                  {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("&"); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1785 "parser.tab.cpp"
    break;

  case 55: /* binary_expr: binary_expr '|' binary_expr  */
#line 427 "parser.y"
                                  {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("|"); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1793 "parser.tab.cpp"
    break;

  case 56: /* binary_expr: binary_expr '^' binary_expr  */
#line 430 "parser.y"
                                  {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("^"); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1801 "parser.tab.cpp"
    break;

  case 57: /* binary_expr: binary_expr LSHIFT binary_expr  */
#line 433 "parser.y"
                                     {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("<<"); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1809 "parser.tab.cpp"
    break;

  case 58: /* binary_expr: binary_expr RSHIFT binary_expr  */
#line 436 "parser.y"
                                     {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup(">>"); n->left = (yyvsp[-2].node); n->right = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1817 "parser.tab.cpp"
    break;

  case 60: /* unary_expr: '-' unary_expr  */
#line 443 "parser.y"
                               {
        ASTNode* n = new_node(NODE_UNARY); n->name = strdup("-"); n->left = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1825 "parser.tab.cpp"
    break;

  case 61: /* unary_expr: '!' unary_expr  */
#line 446 "parser.y"
                     {
        ASTNode* n = new_node(NODE_UNARY); n->name = strdup("!"); n->left = (yyvsp[0].node); (yyval.node) = n;
    }
#line 1833 "parser.tab.cpp"
    break;

  case 62: /* primary_expr: INT_LIT  */
#line 452 "parser.y"
                       { (yyval.node) = new_int_node((yyvsp[0].int_val)); }
#line 1839 "parser.tab.cpp"
    break;

  case 63: /* primary_expr: STR_LIT  */
#line 453 "parser.y"
                       { (yyval.node) = new_str_node((yyvsp[0].str)); }
#line 1845 "parser.tab.cpp"
    break;

  case 64: /* primary_expr: BOOL_LIT  */
#line 454 "parser.y"
                       { (yyval.node) = new_bool_node((yyvsp[0].str)); }
#line 1851 "parser.tab.cpp"
    break;

  case 65: /* primary_expr: ID  */
#line 455 "parser.y"
                       { (yyval.node) = new_id_node((yyvsp[0].str)); }
#line 1857 "parser.tab.cpp"
    break;

  case 68: /* primary_expr: '(' expr ')'  */
#line 458 "parser.y"
                       { (yyval.node) = (yyvsp[-1].node); }
#line 1863 "parser.tab.cpp"
    break;

  case 70: /* call_expr: ID '(' ')'  */
#line 463 "parser.y"
                 {
        ASTNode* n = new_node(NODE_CALL); n->name = (yyvsp[-2].str); n->args = NULL; (yyval.node) = n;
    }
#line 1871 "parser.tab.cpp"
    break;

  case 71: /* call_expr: ID '(' expr_list ')'  */
#line 466 "parser.y"
                           {
        ASTNode* n = new_node(NODE_CALL); n->name = (yyvsp[-3].str); n->args = (yyvsp[-1].node); (yyval.node) = n;
    }
#line 1879 "parser.tab.cpp"
    break;

  case 72: /* expr_list: expr  */
#line 472 "parser.y"
           { (yyval.node) = (yyvsp[0].node); }
#line 1885 "parser.tab.cpp"
    break;

  case 73: /* expr_list: expr_list ',' expr  */
#line 473 "parser.y"
                         { (yyval.node) = append_stmt((yyvsp[-2].node), (yyvsp[0].node)); }
#line 1891 "parser.tab.cpp"
    break;

  case 74: /* index_expr: primary_expr '[' expr ']'  */
#line 477 "parser.y"
                                {
        ASTNode* n = new_node(NODE_INDEX); n->left = (yyvsp[-3].node); n->right = (yyvsp[-1].node); (yyval.node) = n;
    }
#line 1899 "parser.tab.cpp"
    break;

  case 75: /* array_lit: '[' ']'  */
#line 483 "parser.y"
              {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("[]"); (yyval.node) = n;
    }
#line 1907 "parser.tab.cpp"
    break;

  case 76: /* array_lit: '[' expr_list ']'  */
#line 486 "parser.y"
                        {
        ASTNode* n = new_node(NODE_BINARY); n->name = strdup("[]"); n->left = (yyvsp[-1].node); (yyval.node) = n;
    }
#line 1915 "parser.tab.cpp"
    break;


#line 1919 "parser.tab.cpp"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 491 "parser.y"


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
