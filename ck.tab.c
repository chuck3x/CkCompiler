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
#line 1 "ck.y"

    /* C 代码区 (顶部) */
    #include "def.h"
    #include "semantic.h"
    #include "ircode.h"
    #include "mips.h"

    int yyerror(const char *s);
    extern int yylex();
    extern int yylineno;
    extern FILE *yyin;

    AstNode *root = NULL;

    const char* nodeTypeToString(NodeType type);

    /* 编译选项 */
    int showAST = 1;            /* 默认显示AST */
    int doSemanticAnalysis = 0; /* 默认不做语义分析 */
    int showSymbolTable = 0;    /* 默认不显示符号表 */
    int generateIR = 0;         /* 默认不生成中间代码 */
    int showIR = 0;             /* 默认不显示中间代码 */
    int generateMIPS = 0;       /* 默认不生成MIPS代码 */
    int optimizeCode = 0;       /* 默认不优化代码 */
    char* outputFile = NULL;    /* 输出文件名 */

#line 98 "ck.tab.c"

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

#include "ck.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_ID = 3,                         /* ID  */
  YYSYMBOL_INT_LITERAL = 4,                /* INT_LITERAL  */
  YYSYMBOL_FLOAT_LITERAL = 5,              /* FLOAT_LITERAL  */
  YYSYMBOL_CHAR_LITERAL = 6,               /* CHAR_LITERAL  */
  YYSYMBOL_STRING_LITERAL = 7,             /* STRING_LITERAL  */
  YYSYMBOL_INT = 8,                        /* INT  */
  YYSYMBOL_FLOAT_TYPE = 9,                 /* FLOAT_TYPE  */
  YYSYMBOL_CHAR_TYPE = 10,                 /* CHAR_TYPE  */
  YYSYMBOL_IF = 11,                        /* IF  */
  YYSYMBOL_ELSE = 12,                      /* ELSE  */
  YYSYMBOL_WHILE = 13,                     /* WHILE  */
  YYSYMBOL_FOR = 14,                       /* FOR  */
  YYSYMBOL_BREAK = 15,                     /* BREAK  */
  YYSYMBOL_CONTINUE = 16,                  /* CONTINUE  */
  YYSYMBOL_SWITCH = 17,                    /* SWITCH  */
  YYSYMBOL_CASE = 18,                      /* CASE  */
  YYSYMBOL_DEFAULT = 19,                   /* DEFAULT  */
  YYSYMBOL_STRUCT = 20,                    /* STRUCT  */
  YYSYMBOL_INC = 21,                       /* INC  */
  YYSYMBOL_DEC = 22,                       /* DEC  */
  YYSYMBOL_ADD_ASSIGN = 23,                /* ADD_ASSIGN  */
  YYSYMBOL_SUB_ASSIGN = 24,                /* SUB_ASSIGN  */
  YYSYMBOL_MUL_ASSIGN = 25,                /* MUL_ASSIGN  */
  YYSYMBOL_DIV_ASSIGN = 26,                /* DIV_ASSIGN  */
  YYSYMBOL_EQ = 27,                        /* EQ  */
  YYSYMBOL_NEQ = 28,                       /* NEQ  */
  YYSYMBOL_GE = 29,                        /* GE  */
  YYSYMBOL_LE = 30,                        /* LE  */
  YYSYMBOL_31_ = 31,                       /* '='  */
  YYSYMBOL_32_ = 32,                       /* '<'  */
  YYSYMBOL_33_ = 33,                       /* '>'  */
  YYSYMBOL_34_ = 34,                       /* '+'  */
  YYSYMBOL_35_ = 35,                       /* '-'  */
  YYSYMBOL_36_ = 36,                       /* '*'  */
  YYSYMBOL_37_ = 37,                       /* '/'  */
  YYSYMBOL_38_ = 38,                       /* '!'  */
  YYSYMBOL_UMINUS = 39,                    /* UMINUS  */
  YYSYMBOL_PRE_INC = 40,                   /* PRE_INC  */
  YYSYMBOL_PRE_DEC = 41,                   /* PRE_DEC  */
  YYSYMBOL_42_ = 42,                       /* '['  */
  YYSYMBOL_43_ = 43,                       /* ']'  */
  YYSYMBOL_44_ = 44,                       /* '('  */
  YYSYMBOL_45_ = 45,                       /* ')'  */
  YYSYMBOL_IFX = 46,                       /* IFX  */
  YYSYMBOL_47_ = 47,                       /* ';'  */
  YYSYMBOL_48_ = 48,                       /* '{'  */
  YYSYMBOL_49_ = 49,                       /* '}'  */
  YYSYMBOL_50_ = 50,                       /* ','  */
  YYSYMBOL_51_ = 51,                       /* ':'  */
  YYSYMBOL_52_ = 52,                       /* '.'  */
  YYSYMBOL_YYACCEPT = 53,                  /* $accept  */
  YYSYMBOL_program = 54,                   /* program  */
  YYSYMBOL_translation_unit = 55,          /* translation_unit  */
  YYSYMBOL_external_declaration = 56,      /* external_declaration  */
  YYSYMBOL_function_definition = 57,       /* function_definition  */
  YYSYMBOL_statement_list = 58,            /* statement_list  */
  YYSYMBOL_statement = 59,                 /* statement  */
  YYSYMBOL_block = 60,                     /* block  */
  YYSYMBOL_declaration = 61,               /* declaration  */
  YYSYMBOL_type_specifier = 62,            /* type_specifier  */
  YYSYMBOL_struct_declarator = 63,         /* struct_declarator  */
  YYSYMBOL_struct_member_list = 64,        /* struct_member_list  */
  YYSYMBOL_struct_member = 65,             /* struct_member  */
  YYSYMBOL_declaration_list = 66,          /* declaration_list  */
  YYSYMBOL_declarator = 67,                /* declarator  */
  YYSYMBOL_array_declarator = 68,          /* array_declarator  */
  YYSYMBOL_array_dimensions = 69,          /* array_dimensions  */
  YYSYMBOL_if_statement = 70,              /* if_statement  */
  YYSYMBOL_while_statement = 71,           /* while_statement  */
  YYSYMBOL_for_statement = 72,             /* for_statement  */
  YYSYMBOL_optional_expression = 73,       /* optional_expression  */
  YYSYMBOL_expression_statement = 74,      /* expression_statement  */
  YYSYMBOL_break_statement = 75,           /* break_statement  */
  YYSYMBOL_continue_statement = 76,        /* continue_statement  */
  YYSYMBOL_switch_statement = 77,          /* switch_statement  */
  YYSYMBOL_case_list = 78,                 /* case_list  */
  YYSYMBOL_case_statement = 79,            /* case_statement  */
  YYSYMBOL_expression = 80,                /* expression  */
  YYSYMBOL_binary_expression = 81,         /* binary_expression  */
  YYSYMBOL_unary_expression = 82,          /* unary_expression  */
  YYSYMBOL_postfix_expression = 83,        /* postfix_expression  */
  YYSYMBOL_factor = 84                     /* factor  */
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
#define YYFINAL  13
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   228

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  53
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  32
/* YYNRULES -- Number of rules.  */
#define YYNRULES  86
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  162

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   289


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
       2,     2,     2,    38,     2,     2,     2,     2,     2,     2,
      44,    45,    36,    34,    50,    35,    52,    37,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    51,    47,
      32,    31,    33,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    42,     2,    43,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    48,     2,    49,     2,     2,     2,     2,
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
      25,    26,    27,    28,    29,    30,    39,    40,    41,    46
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    68,    68,    76,    81,    89,    90,    91,    98,   108,
     113,   121,   122,   123,   124,   125,   126,   127,   128,   129,
     130,   134,   139,   147,   163,   164,   165,   166,   171,   176,
     183,   188,   196,   205,   210,   218,   219,   223,   232,   234,
     240,   246,   256,   265,   276,   277,   282,   287,   291,   296,
     305,   310,   318,   324,   343,   345,   347,   349,   351,   353,
     362,   364,   366,   368,   370,   372,   374,   376,   378,   380,
     382,   388,   390,   392,   394,   396,   402,   404,   410,   416,
     418,   424,   426,   428,   430,   432,   434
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
  "\"end of file\"", "error", "\"invalid token\"", "ID", "INT_LITERAL",
  "FLOAT_LITERAL", "CHAR_LITERAL", "STRING_LITERAL", "INT", "FLOAT_TYPE",
  "CHAR_TYPE", "IF", "ELSE", "WHILE", "FOR", "BREAK", "CONTINUE", "SWITCH",
  "CASE", "DEFAULT", "STRUCT", "INC", "DEC", "ADD_ASSIGN", "SUB_ASSIGN",
  "MUL_ASSIGN", "DIV_ASSIGN", "EQ", "NEQ", "GE", "LE", "'='", "'<'", "'>'",
  "'+'", "'-'", "'*'", "'/'", "'!'", "UMINUS", "PRE_INC", "PRE_DEC", "'['",
  "']'", "'('", "')'", "IFX", "';'", "'{'", "'}'", "','", "':'", "'.'",
  "$accept", "program", "translation_unit", "external_declaration",
  "function_definition", "statement_list", "statement", "block",
  "declaration", "type_specifier", "struct_declarator",
  "struct_member_list", "struct_member", "declaration_list", "declarator",
  "array_declarator", "array_dimensions", "if_statement",
  "while_statement", "for_statement", "optional_expression",
  "expression_statement", "break_statement", "continue_statement",
  "switch_statement", "case_list", "case_statement", "expression",
  "binary_expression", "unary_expression", "postfix_expression", "factor", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-133)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      11,  -133,  -133,  -133,     8,    39,    11,  -133,  -133,  -133,
      41,    16,    10,  -133,  -133,   -32,     9,  -133,  -133,  -133,
      11,     2,    35,    53,  -133,    95,    98,  -133,    -7,  -133,
    -133,  -133,  -133,  -133,  -133,     2,     2,     2,     2,     2,
      54,   121,     4,   100,  -133,    58,     2,    75,  -133,    76,
    -133,  -133,  -133,  -133,  -133,  -133,    91,  -133,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,  -133,  -133,     2,   140,    61,  -133,    81,
    -133,  -133,   191,  -133,   191,    77,    77,    77,    77,    79,
      79,  -133,  -133,  -133,  -133,  -133,  -133,  -133,   104,  -133,
     116,   117,   119,   118,   120,   122,  -133,  -133,   124,  -133,
    -133,  -133,    95,  -133,  -133,  -133,  -133,  -133,  -133,  -133,
     123,  -133,  -133,     2,     2,     2,  -133,  -133,     2,  -133,
    -133,  -133,   138,   144,   143,  -133,   159,   171,   171,     2,
     157,   152,  -133,   160,   101,   171,     2,     2,   161,    -4,
    -133,  -133,   163,   162,   171,  -133,  -133,   171,   171,   171,
    -133,   171
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,    24,    25,    26,     0,     0,     2,     3,     6,     5,
       0,    27,    29,     1,     4,    35,     0,    33,    36,     7,
       0,     0,     0,    37,    23,     0,     0,    27,     0,    30,
      82,    83,    84,    85,    86,     0,     0,     0,     0,     0,
       0,    54,    60,    71,    76,     0,     0,    35,    34,     0,
      28,    31,    72,    73,    74,    75,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    79,    80,     0,     0,     0,     8,     0,
      32,    81,    69,    60,    70,    68,    67,    65,    66,    61,
      62,    63,    64,    56,    57,    58,    59,    55,     0,    78,
       0,     0,     0,     0,     0,     0,    20,    22,     0,     9,
      19,    11,     0,    12,    13,    14,    16,    17,    18,    15,
       0,    39,    77,     0,     0,    44,    47,    48,     0,    21,
      10,    46,     0,     0,     0,    45,     0,     0,     0,    44,
       0,    40,    42,     0,     0,     0,    44,     0,     0,     0,
      50,    41,     0,     0,     0,    49,    51,     0,     0,    53,
      43,    52
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -133,  -133,  -133,   204,  -133,  -132,  -104,   166,    73,    32,
      94,  -133,   141,  -133,   189,  -133,  -133,  -133,  -133,  -133,
    -103,  -133,  -133,  -133,  -133,  -133,    67,   -21,   136,    26,
    -133,  -133
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     5,     6,     7,     8,   108,   109,   110,   111,   112,
      27,    28,    29,    16,    17,    18,    23,   113,   114,   115,
     134,   116,   117,   118,   119,   149,   150,   120,    41,    42,
      43,    44
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      40,     1,     2,     3,   130,    30,    31,    32,    33,    34,
      21,    12,    22,     4,   147,   148,    54,    55,    56,     1,
       2,     3,   159,    35,    36,    79,   161,    68,    69,    70,
      71,     4,    10,   141,   142,    72,   143,    37,    10,    13,
      38,   151,    50,   152,    15,   155,    39,    93,    94,    95,
      96,    97,    26,   160,    98,   130,    24,   130,    20,    25,
      26,    52,    53,    19,    30,    31,    32,    33,    34,     1,
       2,     3,   100,     9,   101,   102,   103,   104,   105,     9,
      45,     4,    35,    36,    83,    83,    83,    83,    83,    83,
      83,    83,    83,    83,    11,    46,    37,    57,    47,    38,
      11,    49,   132,   133,   135,    39,    77,   136,   106,    77,
     107,    64,    65,    66,    67,    66,    67,    21,   135,   147,
     148,    73,    74,    80,   121,   135,   153,    30,    31,    32,
      33,    34,     1,     2,     3,   100,    81,   101,   102,   103,
     104,   105,    75,    99,     4,    35,    36,   122,    58,    59,
      60,    61,    76,    62,    63,    64,    65,    66,    67,    37,
     123,   124,    38,   125,   145,   126,   128,   127,    39,    51,
     131,   106,    77,   129,    30,    31,    32,    33,    34,     1,
       2,     3,   100,   137,   101,   102,   103,   104,   105,   138,
     139,     4,    35,    36,    82,    84,    85,    86,    87,    88,
      89,    90,    91,    92,   140,   144,    37,   146,   157,    38,
      14,    78,   154,   158,    48,    39,   156,     0,   106,    77,
      60,    61,     0,    62,    63,    64,    65,    66,    67
};

static const yytype_int16 yycheck[] =
{
      21,     8,     9,    10,   108,     3,     4,     5,     6,     7,
      42,     3,    44,    20,    18,    19,    37,    38,    39,     8,
       9,    10,   154,    21,    22,    46,   158,    23,    24,    25,
      26,    20,     0,   137,   138,    31,   139,    35,     6,     0,
      38,   145,    49,   146,     3,    49,    44,    68,    69,    70,
      71,    72,    20,   157,    75,   159,    47,   161,    48,    50,
      28,    35,    36,    47,     3,     4,     5,     6,     7,     8,
       9,    10,    11,     0,    13,    14,    15,    16,    17,     6,
      45,    20,    21,    22,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,     0,    42,    35,    43,     3,    38,
       6,     3,   123,   124,   125,    44,    48,   128,    47,    48,
      49,    34,    35,    36,    37,    36,    37,    42,   139,    18,
      19,    21,    22,    47,    43,   146,   147,     3,     4,     5,
       6,     7,     8,     9,    10,    11,    45,    13,    14,    15,
      16,    17,    42,     3,    20,    21,    22,    43,    27,    28,
      29,    30,    52,    32,    33,    34,    35,    36,    37,    35,
      44,    44,    38,    44,    12,    47,    44,    47,    44,    28,
      47,    47,    48,    49,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    45,    13,    14,    15,    16,    17,    45,
      47,    20,    21,    22,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    45,    48,    35,    47,    45,    38,
       6,    45,    51,    51,    25,    44,   149,    -1,    47,    48,
      29,    30,    -1,    32,    33,    34,    35,    36,    37
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     8,     9,    10,    20,    54,    55,    56,    57,    61,
      62,    63,     3,     0,    56,     3,    66,    67,    68,    47,
      48,    42,    44,    69,    47,    50,    62,    63,    64,    65,
       3,     4,     5,     6,     7,    21,    22,    35,    38,    44,
      80,    81,    82,    83,    84,    45,    42,     3,    67,     3,
      49,    65,    82,    82,    80,    80,    80,    43,    27,    28,
      29,    30,    32,    33,    34,    35,    36,    37,    23,    24,
      25,    26,    31,    21,    22,    42,    52,    48,    60,    80,
      47,    45,    81,    82,    81,    81,    81,    81,    81,    81,
      81,    81,    81,    80,    80,    80,    80,    80,    80,     3,
      11,    13,    14,    15,    16,    17,    47,    49,    58,    59,
      60,    61,    62,    70,    71,    72,    74,    75,    76,    77,
      80,    43,    43,    44,    44,    44,    47,    47,    44,    49,
      59,    47,    80,    80,    73,    80,    80,    45,    45,    47,
      45,    59,    59,    73,    48,    12,    47,    18,    19,    78,
      79,    59,    73,    80,    51,    49,    79,    45,    51,    58,
      59,    58
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    53,    54,    55,    55,    56,    56,    56,    57,    58,
      58,    59,    59,    59,    59,    59,    59,    59,    59,    59,
      59,    60,    60,    61,    62,    62,    62,    62,    63,    63,
      64,    64,    65,    66,    66,    67,    67,    68,    69,    69,
      70,    70,    71,    72,    73,    73,    74,    75,    76,    77,
      78,    78,    79,    79,    80,    80,    80,    80,    80,    80,
      81,    81,    81,    81,    81,    81,    81,    81,    81,    81,
      81,    82,    82,    82,    82,    82,    83,    83,    83,    83,
      83,    84,    84,    84,    84,    84,    84
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     2,     1,     1,     2,     5,     1,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     3,     2,     3,     1,     1,     1,     1,     5,     2,
       1,     2,     3,     1,     3,     1,     1,     2,     3,     4,
       5,     7,     5,     9,     0,     1,     2,     2,     2,     7,
       1,     2,     4,     3,     1,     3,     3,     3,     3,     3,
       1,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     1,     2,     2,     2,     2,     1,     4,     3,     2,
       2,     3,     1,     1,     1,     1,     1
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
  case 2: /* program: translation_unit  */
#line 69 "ck.y"
    { 
        root = (yyvsp[0].node); 
        (yyval.node) = (yyvsp[0].node); 
    }
#line 1297 "ck.tab.c"
    break;

  case 3: /* translation_unit: external_declaration  */
#line 77 "ck.y"
    {
        (yyval.node) = newNode(NODE_PROGRAM, 0, NULL);
        linkNodes((yyval.node), (yyvsp[0].node));
    }
#line 1306 "ck.tab.c"
    break;

  case 4: /* translation_unit: translation_unit external_declaration  */
#line 82 "ck.y"
    {
        linkNodes((yyvsp[-1].node), (yyvsp[0].node)); 
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1315 "ck.tab.c"
    break;

  case 5: /* external_declaration: declaration  */
#line 89 "ck.y"
                        { (yyval.node) = (yyvsp[0].node); }
#line 1321 "ck.tab.c"
    break;

  case 6: /* external_declaration: function_definition  */
#line 90 "ck.y"
                          { (yyval.node) = (yyvsp[0].node); }
#line 1327 "ck.tab.c"
    break;

  case 7: /* external_declaration: struct_declarator ';'  */
#line 92 "ck.y"
    {
        (yyval.node) = (yyvsp[-1].node);  /* 结构体定义 */
    }
#line 1335 "ck.tab.c"
    break;

  case 8: /* function_definition: type_specifier ID '(' ')' block  */
#line 99 "ck.y"
    {
        (yyval.node) = newNode(NODE_FUNC_DECL, (yyvsp[-4].node)->line, NULL);
        linkNodes((yyval.node), (yyvsp[-4].node)); 
        linkNodes((yyval.node), newNode(NODE_ID, yylineno, (yyvsp[-3].strVal))); 
        linkNodes((yyval.node), (yyvsp[0].node)); 
    }
#line 1346 "ck.tab.c"
    break;

  case 9: /* statement_list: statement  */
#line 109 "ck.y"
    {
        (yyval.node) = newNode(NODE_STATEMENT_LIST, (yyvsp[0].node) ? (yyvsp[0].node)->line : yylineno, NULL);
        linkNodes((yyval.node), (yyvsp[0].node));
    }
#line 1355 "ck.tab.c"
    break;

  case 10: /* statement_list: statement_list statement  */
#line 114 "ck.y"
    {
        linkNodes((yyvsp[-1].node), (yyvsp[0].node));
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1364 "ck.tab.c"
    break;

  case 11: /* statement: declaration  */
#line 121 "ck.y"
                        { (yyval.node) = (yyvsp[0].node); }
#line 1370 "ck.tab.c"
    break;

  case 12: /* statement: if_statement  */
#line 122 "ck.y"
                        { (yyval.node) = (yyvsp[0].node); }
#line 1376 "ck.tab.c"
    break;

  case 13: /* statement: while_statement  */
#line 123 "ck.y"
                        { (yyval.node) = (yyvsp[0].node); }
#line 1382 "ck.tab.c"
    break;

  case 14: /* statement: for_statement  */
#line 124 "ck.y"
                        { (yyval.node) = (yyvsp[0].node); }
#line 1388 "ck.tab.c"
    break;

  case 15: /* statement: switch_statement  */
#line 125 "ck.y"
                        { (yyval.node) = (yyvsp[0].node); }
#line 1394 "ck.tab.c"
    break;

  case 16: /* statement: expression_statement  */
#line 126 "ck.y"
                           { (yyval.node) = (yyvsp[0].node); }
#line 1400 "ck.tab.c"
    break;

  case 17: /* statement: break_statement  */
#line 127 "ck.y"
                        { (yyval.node) = (yyvsp[0].node); }
#line 1406 "ck.tab.c"
    break;

  case 18: /* statement: continue_statement  */
#line 128 "ck.y"
                        { (yyval.node) = (yyvsp[0].node); }
#line 1412 "ck.tab.c"
    break;

  case 19: /* statement: block  */
#line 129 "ck.y"
                        { (yyval.node) = (yyvsp[0].node); }
#line 1418 "ck.tab.c"
    break;

  case 20: /* statement: ';'  */
#line 130 "ck.y"
                        { (yyval.node) = NULL; }
#line 1424 "ck.tab.c"
    break;

  case 21: /* block: '{' statement_list '}'  */
#line 135 "ck.y"
    {
        (yyval.node) = newNode(NODE_BLOCK, yylineno, NULL);
        linkNodes((yyval.node), (yyvsp[-1].node));
    }
#line 1433 "ck.tab.c"
    break;

  case 22: /* block: '{' '}'  */
#line 140 "ck.y"
    {
        (yyval.node) = newNode(NODE_BLOCK, yylineno, NULL);
    }
#line 1441 "ck.tab.c"
    break;

  case 23: /* declaration: type_specifier declaration_list ';'  */
#line 148 "ck.y"
    {
        (yyval.node) = (yyvsp[-1].node); 
        AstNode* p = (yyvsp[-1].node)->child;
        while (p) {
            AstNode* typeNode = newNode((yyvsp[-2].node)->type, (yyvsp[-2].node)->line, strdup((yyvsp[-2].node)->value)); 
            typeNode->sibling = p->child;
            p->child = typeNode;
            p = p->sibling;
        }
        free((yyvsp[-2].node)->value); 
        free((yyvsp[-2].node));
    }
#line 1458 "ck.tab.c"
    break;

  case 24: /* type_specifier: INT  */
#line 163 "ck.y"
               { (yyval.node) = newNode(NODE_TYPE, yylineno, strdup("int")); }
#line 1464 "ck.tab.c"
    break;

  case 25: /* type_specifier: FLOAT_TYPE  */
#line 164 "ck.y"
                 { (yyval.node) = newNode(NODE_TYPE, yylineno, strdup("float")); }
#line 1470 "ck.tab.c"
    break;

  case 26: /* type_specifier: CHAR_TYPE  */
#line 165 "ck.y"
                 { (yyval.node) = newNode(NODE_TYPE, yylineno, strdup("char")); }
#line 1476 "ck.tab.c"
    break;

  case 27: /* type_specifier: struct_declarator  */
#line 166 "ck.y"
                        { (yyval.node) = (yyvsp[0].node); }
#line 1482 "ck.tab.c"
    break;

  case 28: /* struct_declarator: STRUCT ID '{' struct_member_list '}'  */
#line 172 "ck.y"
    {
        (yyval.node) = newNode(NODE_STRUCT_DEF, yylineno, (yyvsp[-3].strVal));
        linkNodes((yyval.node), (yyvsp[-1].node));  /* 成员列表 */
    }
#line 1491 "ck.tab.c"
    break;

  case 29: /* struct_declarator: STRUCT ID  */
#line 177 "ck.y"
    {
        (yyval.node) = newNode(NODE_STRUCT_DECL, yylineno, (yyvsp[0].strVal));
    }
#line 1499 "ck.tab.c"
    break;

  case 30: /* struct_member_list: struct_member  */
#line 184 "ck.y"
    {
        (yyval.node) = newNode(NODE_STATEMENT_LIST, (yyvsp[0].node)->line, NULL);
        linkNodes((yyval.node), (yyvsp[0].node));
    }
#line 1508 "ck.tab.c"
    break;

  case 31: /* struct_member_list: struct_member_list struct_member  */
#line 189 "ck.y"
    {
        linkNodes((yyvsp[-1].node), (yyvsp[0].node));
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1517 "ck.tab.c"
    break;

  case 32: /* struct_member: type_specifier ID ';'  */
#line 197 "ck.y"
    {
        (yyval.node) = newNode(NODE_MEMBER_DECL, yylineno, NULL);
        linkNodes((yyval.node), (yyvsp[-2].node));  /* 成员类型 */
        linkNodes((yyval.node), newNode(NODE_ID, yylineno, (yyvsp[-1].strVal)));  /* 成员名 */
    }
#line 1527 "ck.tab.c"
    break;

  case 33: /* declaration_list: declarator  */
#line 206 "ck.y"
    {
        (yyval.node) = newNode(NODE_DECLARATION_LIST, (yyvsp[0].node)->line, NULL);
        linkNodes((yyval.node), (yyvsp[0].node));
    }
#line 1536 "ck.tab.c"
    break;

  case 34: /* declaration_list: declaration_list ',' declarator  */
#line 211 "ck.y"
    {
        linkNodes((yyvsp[-2].node), (yyvsp[0].node)); 
        (yyval.node) = (yyvsp[-2].node);
    }
#line 1545 "ck.tab.c"
    break;

  case 35: /* declarator: ID  */
#line 218 "ck.y"
       { (yyval.node) = newNode(NODE_VAR_DECL, yylineno, NULL); linkNodes((yyval.node), newNode(NODE_ID, yylineno, (yyvsp[0].strVal))); }
#line 1551 "ck.tab.c"
    break;

  case 36: /* declarator: array_declarator  */
#line 219 "ck.y"
                       { (yyval.node) = (yyvsp[0].node); }
#line 1557 "ck.tab.c"
    break;

  case 37: /* array_declarator: ID array_dimensions  */
#line 224 "ck.y"
    {
        (yyval.node) = newNode(NODE_ARRAY_DECL, yylineno, NULL);
        linkNodes((yyval.node), newNode(NODE_ID, yylineno, (yyvsp[-1].strVal))); 
        linkNodes((yyval.node), (yyvsp[0].node)); 
    }
#line 1567 "ck.tab.c"
    break;

  case 38: /* array_dimensions: '[' expression ']'  */
#line 233 "ck.y"
    { (yyval.node) = (yyvsp[-1].node); }
#line 1573 "ck.tab.c"
    break;

  case 39: /* array_dimensions: array_dimensions '[' expression ']'  */
#line 235 "ck.y"
    { linkNodes((yyvsp[-3].node), (yyvsp[-1].node)); (yyval.node) = (yyvsp[-3].node); }
#line 1579 "ck.tab.c"
    break;

  case 40: /* if_statement: IF '(' expression ')' statement  */
#line 241 "ck.y"
    {
        (yyval.node) = newNode(NODE_IF_STMT, yylineno, NULL);
        linkNodes((yyval.node), (yyvsp[-2].node)); 
        linkNodes((yyval.node), (yyvsp[0].node)); 
    }
#line 1589 "ck.tab.c"
    break;

  case 41: /* if_statement: IF '(' expression ')' statement ELSE statement  */
#line 247 "ck.y"
    {
        (yyval.node) = newNode(NODE_IF_STMT, yylineno, NULL);
        linkNodes((yyval.node), (yyvsp[-4].node)); 
        linkNodes((yyval.node), (yyvsp[-2].node)); 
        linkNodes((yyval.node), (yyvsp[0].node)); 
    }
#line 1600 "ck.tab.c"
    break;

  case 42: /* while_statement: WHILE '(' expression ')' statement  */
#line 257 "ck.y"
    {
        (yyval.node) = newNode(NODE_WHILE_STMT, yylineno, NULL);
        linkNodes((yyval.node), (yyvsp[-2].node)); 
        linkNodes((yyval.node), (yyvsp[0].node)); 
    }
#line 1610 "ck.tab.c"
    break;

  case 43: /* for_statement: FOR '(' optional_expression ';' optional_expression ';' optional_expression ')' statement  */
#line 266 "ck.y"
    {
        (yyval.node) = newNode(NODE_FOR_STMT, yylineno, NULL);
        linkNodes((yyval.node), (yyvsp[-6].node)); 
        linkNodes((yyval.node), (yyvsp[-4].node)); 
        linkNodes((yyval.node), (yyvsp[-2].node)); 
        linkNodes((yyval.node), (yyvsp[0].node)); 
    }
#line 1622 "ck.tab.c"
    break;

  case 44: /* optional_expression: %empty  */
#line 276 "ck.y"
    { (yyval.node) = NULL; }
#line 1628 "ck.tab.c"
    break;

  case 45: /* optional_expression: expression  */
#line 278 "ck.y"
    { (yyval.node) = (yyvsp[0].node); }
#line 1634 "ck.tab.c"
    break;

  case 46: /* expression_statement: expression ';'  */
#line 283 "ck.y"
    { (yyval.node) = (yyvsp[-1].node); }
#line 1640 "ck.tab.c"
    break;

  case 47: /* break_statement: BREAK ';'  */
#line 287 "ck.y"
              { (yyval.node) = newNode(NODE_BREAK, yylineno, NULL); }
#line 1646 "ck.tab.c"
    break;

  case 48: /* continue_statement: CONTINUE ';'  */
#line 291 "ck.y"
                 { (yyval.node) = newNode(NODE_CONTINUE, yylineno, NULL); }
#line 1652 "ck.tab.c"
    break;

  case 49: /* switch_statement: SWITCH '(' expression ')' '{' case_list '}'  */
#line 297 "ck.y"
    {
        (yyval.node) = newNode(NODE_SWITCH_STMT, yylineno, NULL);
        linkNodes((yyval.node), (yyvsp[-4].node));  /* switch表达式 */
        linkNodes((yyval.node), (yyvsp[-1].node));  /* case列表 */
    }
#line 1662 "ck.tab.c"
    break;

  case 50: /* case_list: case_statement  */
#line 306 "ck.y"
    {
        (yyval.node) = newNode(NODE_STATEMENT_LIST, (yyvsp[0].node) ? (yyvsp[0].node)->line : yylineno, NULL);
        linkNodes((yyval.node), (yyvsp[0].node));
    }
#line 1671 "ck.tab.c"
    break;

  case 51: /* case_list: case_list case_statement  */
#line 311 "ck.y"
    {
        linkNodes((yyvsp[-1].node), (yyvsp[0].node));
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1680 "ck.tab.c"
    break;

  case 52: /* case_statement: CASE expression ':' statement_list  */
#line 319 "ck.y"
    {
        (yyval.node) = newNode(NODE_CASE_STMT, yylineno, NULL);
        linkNodes((yyval.node), (yyvsp[-2].node));  /* case值 */
        linkNodes((yyval.node), (yyvsp[0].node));  /* case语句列表 */
    }
#line 1690 "ck.tab.c"
    break;

  case 53: /* case_statement: DEFAULT ':' statement_list  */
#line 325 "ck.y"
    {
        (yyval.node) = newNode(NODE_DEFAULT_STMT, yylineno, NULL);
        linkNodes((yyval.node), (yyvsp[0].node));  /* default语句列表 */
    }
#line 1699 "ck.tab.c"
    break;

  case 54: /* expression: binary_expression  */
#line 344 "ck.y"
    { (yyval.node) = (yyvsp[0].node); }
#line 1705 "ck.tab.c"
    break;

  case 55: /* expression: unary_expression '=' expression  */
#line 346 "ck.y"
    { (yyval.node) = newNode(NODE_ASSIGN_STMT, (yyvsp[-2].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-2].node)); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1711 "ck.tab.c"
    break;

  case 56: /* expression: unary_expression ADD_ASSIGN expression  */
#line 348 "ck.y"
    { (yyval.node) = newNode(NODE_ADD_ASSIGN, (yyvsp[-2].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-2].node)); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1717 "ck.tab.c"
    break;

  case 57: /* expression: unary_expression SUB_ASSIGN expression  */
#line 350 "ck.y"
    { (yyval.node) = newNode(NODE_SUB_ASSIGN, (yyvsp[-2].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-2].node)); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1723 "ck.tab.c"
    break;

  case 58: /* expression: unary_expression MUL_ASSIGN expression  */
#line 352 "ck.y"
    { (yyval.node) = newNode(NODE_MUL_ASSIGN, (yyvsp[-2].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-2].node)); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1729 "ck.tab.c"
    break;

  case 59: /* expression: unary_expression DIV_ASSIGN expression  */
#line 354 "ck.y"
    { (yyval.node) = newNode(NODE_DIV_ASSIGN, (yyvsp[-2].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-2].node)); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1735 "ck.tab.c"
    break;

  case 60: /* binary_expression: unary_expression  */
#line 363 "ck.y"
    { (yyval.node) = (yyvsp[0].node); }
#line 1741 "ck.tab.c"
    break;

  case 61: /* binary_expression: binary_expression '+' binary_expression  */
#line 365 "ck.y"
    { (yyval.node) = newNode(NODE_ADD, (yyvsp[-2].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-2].node)); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1747 "ck.tab.c"
    break;

  case 62: /* binary_expression: binary_expression '-' binary_expression  */
#line 367 "ck.y"
    { (yyval.node) = newNode(NODE_SUB, (yyvsp[-2].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-2].node)); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1753 "ck.tab.c"
    break;

  case 63: /* binary_expression: binary_expression '*' binary_expression  */
#line 369 "ck.y"
    { (yyval.node) = newNode(NODE_MUL, (yyvsp[-2].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-2].node)); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1759 "ck.tab.c"
    break;

  case 64: /* binary_expression: binary_expression '/' binary_expression  */
#line 371 "ck.y"
    { (yyval.node) = newNode(NODE_DIV, (yyvsp[-2].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-2].node)); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1765 "ck.tab.c"
    break;

  case 65: /* binary_expression: binary_expression '<' binary_expression  */
#line 373 "ck.y"
    { (yyval.node) = newNode(NODE_LT, (yyvsp[-2].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-2].node)); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1771 "ck.tab.c"
    break;

  case 66: /* binary_expression: binary_expression '>' binary_expression  */
#line 375 "ck.y"
    { (yyval.node) = newNode(NODE_GT, (yyvsp[-2].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-2].node)); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1777 "ck.tab.c"
    break;

  case 67: /* binary_expression: binary_expression LE binary_expression  */
#line 377 "ck.y"
    { (yyval.node) = newNode(NODE_LE, (yyvsp[-2].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-2].node)); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1783 "ck.tab.c"
    break;

  case 68: /* binary_expression: binary_expression GE binary_expression  */
#line 379 "ck.y"
    { (yyval.node) = newNode(NODE_GE, (yyvsp[-2].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-2].node)); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1789 "ck.tab.c"
    break;

  case 69: /* binary_expression: binary_expression EQ binary_expression  */
#line 381 "ck.y"
    { (yyval.node) = newNode(NODE_EQ, (yyvsp[-2].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-2].node)); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1795 "ck.tab.c"
    break;

  case 70: /* binary_expression: binary_expression NEQ binary_expression  */
#line 383 "ck.y"
    { (yyval.node) = newNode(NODE_NEQ, (yyvsp[-2].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-2].node)); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1801 "ck.tab.c"
    break;

  case 71: /* unary_expression: postfix_expression  */
#line 389 "ck.y"
    { (yyval.node) = (yyvsp[0].node); }
#line 1807 "ck.tab.c"
    break;

  case 72: /* unary_expression: INC unary_expression  */
#line 391 "ck.y"
    { (yyval.node) = newNode(NODE_PRE_INC, (yyvsp[0].node)->line, NULL); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1813 "ck.tab.c"
    break;

  case 73: /* unary_expression: DEC unary_expression  */
#line 393 "ck.y"
    { (yyval.node) = newNode(NODE_PRE_DEC, (yyvsp[0].node)->line, NULL); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1819 "ck.tab.c"
    break;

  case 74: /* unary_expression: '-' expression  */
#line 395 "ck.y"
    { (yyval.node) = newNode(NODE_UMINUS, (yyvsp[0].node)->line, NULL); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1825 "ck.tab.c"
    break;

  case 75: /* unary_expression: '!' expression  */
#line 397 "ck.y"
    { (yyval.node) = newNode(NODE_NOT, (yyvsp[0].node)->line, NULL); linkNodes((yyval.node), (yyvsp[0].node)); }
#line 1831 "ck.tab.c"
    break;

  case 76: /* postfix_expression: factor  */
#line 403 "ck.y"
    { (yyval.node) = (yyvsp[0].node); }
#line 1837 "ck.tab.c"
    break;

  case 77: /* postfix_expression: postfix_expression '[' expression ']'  */
#line 405 "ck.y"
    {
      (yyval.node) = newNode(NODE_ARRAY_ACCESS, (yyvsp[-3].node)->line, NULL);
      linkNodes((yyval.node), (yyvsp[-3].node));
      linkNodes((yyval.node), (yyvsp[-1].node));
    }
#line 1847 "ck.tab.c"
    break;

  case 78: /* postfix_expression: postfix_expression '.' ID  */
#line 411 "ck.y"
    {
      (yyval.node) = newNode(NODE_MEMBER_ACCESS, (yyvsp[-2].node)->line, NULL);
      linkNodes((yyval.node), (yyvsp[-2].node));
      linkNodes((yyval.node), newNode(NODE_ID, yylineno, (yyvsp[0].strVal)));
    }
#line 1857 "ck.tab.c"
    break;

  case 79: /* postfix_expression: postfix_expression INC  */
#line 417 "ck.y"
    { (yyval.node) = newNode(NODE_POST_INC, (yyvsp[-1].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-1].node)); }
#line 1863 "ck.tab.c"
    break;

  case 80: /* postfix_expression: postfix_expression DEC  */
#line 419 "ck.y"
    { (yyval.node) = newNode(NODE_POST_DEC, (yyvsp[-1].node)->line, NULL); linkNodes((yyval.node), (yyvsp[-1].node)); }
#line 1869 "ck.tab.c"
    break;

  case 81: /* factor: '(' expression ')'  */
#line 425 "ck.y"
    { (yyval.node) = (yyvsp[-1].node); }
#line 1875 "ck.tab.c"
    break;

  case 82: /* factor: ID  */
#line 427 "ck.y"
    { (yyval.node) = newNode(NODE_ID, yylineno, (yyvsp[0].strVal)); }
#line 1881 "ck.tab.c"
    break;

  case 83: /* factor: INT_LITERAL  */
#line 429 "ck.y"
    { (yyval.node) = newNode(NODE_INT_LITERAL, yylineno, (yyvsp[0].strVal)); }
#line 1887 "ck.tab.c"
    break;

  case 84: /* factor: FLOAT_LITERAL  */
#line 431 "ck.y"
    { (yyval.node) = newNode(NODE_FLOAT_LITERAL, yylineno, (yyvsp[0].strVal)); }
#line 1893 "ck.tab.c"
    break;

  case 85: /* factor: CHAR_LITERAL  */
#line 433 "ck.y"
    { (yyval.node) = newNode(NODE_CHAR_LITERAL, yylineno, (yyvsp[0].strVal)); }
#line 1899 "ck.tab.c"
    break;

  case 86: /* factor: STRING_LITERAL  */
#line 435 "ck.y"
    { (yyval.node) = newNode(NODE_STRING_LITERAL, yylineno, (yyvsp[0].strVal)); }
#line 1905 "ck.tab.c"
    break;


#line 1909 "ck.tab.c"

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

#line 438 "ck.y"

/* * C 代码区 (底部) - (无修改)
 */

/* BISON 错误报告函数 */
int yyerror(const char *s) {
    fprintf(stderr, "Syntax Error at Line %d: %s\n", yylineno, s);
    return 0;
}

/* AST 工厂函数 */
AstNode* newNode(NodeType type, int line, char* value) {
    AstNode* node = (AstNode*)malloc(sizeof(AstNode));
    if (node == NULL) {
        fprintf(stderr, "Error: malloc failed in newNode\n");
        exit(1);
    }
    node->type = type;
    node->line = line;
    node->value = value;
    node->child = NULL;
    node->sibling = NULL;
    return node;
}

/* 连接节点 (兄弟链) */
void linkNodes(AstNode* parent, AstNode* child) {
    if (parent == NULL || child == NULL) return;
    
    AstNode* p = parent->child;
    if (p == NULL) {
        parent->child = child;
    } else {
        while (p->sibling != NULL) {
            p = p->sibling;
        }
        p->sibling = child;
    }
}

/* 递归显示 AST */
void displayAST(AstNode* node, int indent) {
    if (node == NULL) return;
    
    for(int i = 0; i < indent; i++) printf("  ");
    
    printf("%s", nodeTypeToString(node->type));
    
    if (node->type == NODE_ID || node->type == NODE_TYPE ||
        node->type == NODE_INT_LITERAL || node->type == NODE_FLOAT_LITERAL ||
        node->type == NODE_CHAR_LITERAL || node->type == NODE_STRING_LITERAL) {
        printf(" (Value: %s)", node->value);
    }
    
    printf(" [Line: %d]\n", node->line);

    AstNode* child = node->child;
    while (child != NULL) {
        displayAST(child, indent + 1);
        child = child->sibling;
    }
}

/* main 函数 (入口) */
int main(int argc, char **argv) {
    char* sourceFile = NULL;

    /* 解析命令行参数 */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-no-ast") == 0) {
            showAST = 0;
        } else if (strcmp(argv[i], "-semantic") == 0 || strcmp(argv[i], "-s") == 0) {
            doSemanticAnalysis = 1;
        } else if (strcmp(argv[i], "-sym") == 0) {
            showSymbolTable = 1;
            doSemanticAnalysis = 1; /* 显示符号表需要先做语义分析 */
        } else if (strcmp(argv[i], "-ir") == 0) {
            generateIR = 1;
            showIR = 1;
        } else if (strcmp(argv[i], "-opt") == 0 || strcmp(argv[i], "-O") == 0) {
            optimizeCode = 1;
            generateIR = 1;  /* 优化需要先生成IR */
        } else if (strcmp(argv[i], "-mips") == 0) {
            generateIR = 1;         /* MIPS代码需要先生成IR */
            generateMIPS = 1;
        } else if (strcmp(argv[i], "-o") == 0) {
            if (i + 1 < argc) {
                outputFile = argv[++i];
            } else {
                fprintf(stderr, "Error: -o requires an output filename.\n");
                return 1;
            }
        } else if (strcmp(argv[i], "-help") == 0 || strcmp(argv[i], "-h") == 0) {
            printf("Usage: %s [options] <source_file>\n", argv[0]);
            printf("Options:\n");
            printf("  -no-ast      : 不显示抽象语法树\n");
            printf("  -semantic/-s : 执行语义分析和解释执行\n");
            printf("  -sym         : 显示符号表（自动启用语义分析）\n");
            printf("  -ir          : 生成并显示中间代码（三地址码）\n");
            printf("  -opt/-O      : 启用代码优化（常量折叠、死代码消除）\n");
            printf("  -mips        : 生成MIPS汇编代码\n");
            printf("  -o <file>    : 指定输出文件名（用于MIPS代码）\n");
            printf("  -help/-h     : 显示此帮助信息\n");
            return 0;
        } else if (argv[i][0] != '-') {
            sourceFile = argv[i];
        } else {
            fprintf(stderr, "Unknown option: %s\n", argv[i]);
            fprintf(stderr, "Use -help for usage information.\n");
            return 1;
        }
    }

    if (!sourceFile) {
        fprintf(stderr, "Error: No source file specified.\n");
        fprintf(stderr, "Usage: %s [options] <source_file>\n", argv[0]);
        fprintf(stderr, "Use -help for more information.\n");
        return 1;
    }

    /* 打开源文件 */
    if (!(yyin = fopen(sourceFile, "r"))) {
        perror(sourceFile);
        return 1;
    }

    /* 语法分析 */
    printf("=== Parsing %s ===\n", sourceFile);
    yyparse();

    if (root == NULL) {
        fprintf(stderr, "Parsing failed, no AST generated.\n");
        fclose(yyin);
        return 1;
    }

    printf("Parsing completed successfully.\n");

    /* 显示AST（如果启用） */
    if (showAST) {
        printf("\n--- Abstract Syntax Tree (AST) ---\n");
        displayAST(root, 0);
        printf("----------------------------------\n");
    }

    /* 语义分析（如果启用） */
    if (doSemanticAnalysis) {
        SemanticContext* ctx = createSemanticContext(showSymbolTable);
        analyzeProgram(root, ctx);

        if (ctx->errorCount == 0) {
            printf("\nNo semantic errors found.\n");
        } else {
            printf("\nFound %d semantic error(s).\n", ctx->errorCount);
            destroySemanticContext(ctx);
            fclose(yyin);
            return 1;
        }

        destroySemanticContext(ctx);
    }

    /* 中间代码生成（如果启用） */
    IRContext* irCtx = NULL;
    if (generateIR) {
        irCtx = createIRContext(showIR);
        generateIRProgram(root, irCtx);

        /* 代码优化（如果启用） */
        if (optimizeCode) {
            optimizeIR(irCtx);
            if (showIR) {
                printf("\n--- Optimized IR Code ---\n");
                displayIRCode(irCtx);
                printf("-------------------------\n");
            }
        }
    }

    /* MIPS代码生成（如果启用） */
    if (generateMIPS && irCtx) {
        FILE* mipsOutput = stdout;

        if (outputFile) {
            mipsOutput = fopen(outputFile, "w");
            if (!mipsOutput) {
                perror(outputFile);
                destroyIRContext(irCtx);
                fclose(yyin);
                return 1;
            }
            printf("Generating MIPS code to file: %s\n", outputFile);
        } else {
            printf("\n========== MIPS Assembly Code ==========\n");
        }

        MIPSContext* mipsCtx = createMIPSContext(mipsOutput, true);
        generateMIPSCode(irCtx, mipsCtx);
        destroyMIPSContext(mipsCtx);

        if (outputFile && mipsOutput != stdout) {
            fclose(mipsOutput);
            printf("MIPS code written to: %s\n", outputFile);
        }
    }

    /* 清理 */
    if (irCtx) {
        destroyIRContext(irCtx);
    }

    fclose(yyin);
    return 0;
}


/* 辅助函数: NodeType 枚举转字符串 */
const char* nodeTypeToString(NodeType type) {
    switch(type) {
        case NODE_PROGRAM: return "PROGRAM";
        case NODE_STATEMENT_LIST: return "STATEMENT_LIST";
        case NODE_BLOCK: return "BLOCK";
        case NODE_DECLARATION_LIST: return "DECLARATION_LIST";
        case NODE_VAR_DECL: return "VAR_DECL";
        case NODE_ARRAY_DECL: return "ARRAY_DECL";
        case NODE_STRUCT_DECL: return "STRUCT_DECL";
        case NODE_STRUCT_DEF: return "STRUCT_DEF";
        case NODE_MEMBER_DECL: return "MEMBER_DECL";
        case NODE_TYPE: return "TYPE";

        case NODE_FUNC_DECL: return "FUNC_DECL";

        case NODE_IF_STMT: return "IF_STMT";
        case NODE_WHILE_STMT: return "WHILE_STMT";
        case NODE_FOR_STMT: return "FOR_STMT";
        case NODE_SWITCH_STMT: return "SWITCH_STMT";
        case NODE_CASE_STMT: return "CASE_STMT";
        case NODE_DEFAULT_STMT: return "DEFAULT_STMT";
        case NODE_ASSIGN_STMT: return "ASSIGN_STMT";
        case NODE_EXPRESSION_STMT: return "EXPRESSION_STMT";
        case NODE_BREAK: return "BREAK";
        case NODE_CONTINUE: return "CONTINUE";
        case NODE_ADD_ASSIGN: return "+=";
        case NODE_SUB_ASSIGN: return "-=";
        case NODE_MUL_ASSIGN: return "*=";
        case NODE_DIV_ASSIGN: return "/=";
        case NODE_ADD: return "+";
        case NODE_SUB: return "-";
        case NODE_MUL: return "*";
        case NODE_DIV: return "/";
        case NODE_EQ: return "==";
        case NODE_NEQ: return "!=";
        case NODE_LT: return "<";
        case NODE_GT: return ">";
        case NODE_LE: return "<=";
        case NODE_GE: return ">=";
        case NODE_PRE_INC: return "PRE_++";
        case NODE_PRE_DEC: return "PRE_--";
        case NODE_POST_INC: return "POST_++";
        case NODE_POST_DEC: return "POST_--";
        case NODE_UMINUS: return "Unary -";
        case NODE_NOT: return "!";
        case NODE_ARRAY_ACCESS: return "ARRAY_ACCESS";
        case NODE_MEMBER_ACCESS: return "MEMBER_ACCESS";
        case NODE_ID: return "ID";
        case NODE_INT_LITERAL: return "INT_LITERAL";
        case NODE_FLOAT_LITERAL: return "FLOAT_LITERAL";
        case NODE_CHAR_LITERAL: return "CHAR_LITERAL";
        case NODE_STRING_LITERAL: return "STRING_LITERAL";
        default: return "UNKNOWN_NODE";
    }
}
