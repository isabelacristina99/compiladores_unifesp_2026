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
#line 9 "cminus.y"

#define YYPARSER /* distingue a saída do Bison dos outros arquivos */

#include "globals.h"
#include "util.h"
#include "scan.h"
#include "parse.h"

#define YYSTYPE TreeNode *
static TreeNode * savedTree; /* guarda a árvore para o parse() devolver */

static void yyerror(const char *message);
static int yylex(void);

/* Põe "novo" no fim da lista de irmãos que começa em "lista".
 * É o laço da regra stmt_seq do TINY, usado aqui por todas as listas. */
static TreeNode * adicionaIrmao(TreeNode * lista, TreeNode * novo)
{ TreeNode * t = lista;
  if (t != NULL)
  { while (t->sibling != NULL)
      t = t->sibling;
    t->sibling = novo;
    return lista;
  }
  else return novo;
}

#line 99 "cminus.tab.c"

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

#include "cminus.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_ELSE = 3,                       /* ELSE  */
  YYSYMBOL_IF = 4,                         /* IF  */
  YYSYMBOL_INT = 5,                        /* INT  */
  YYSYMBOL_RETURN = 6,                     /* RETURN  */
  YYSYMBOL_VOID = 7,                       /* VOID  */
  YYSYMBOL_WHILE = 8,                      /* WHILE  */
  YYSYMBOL_ID = 9,                         /* ID  */
  YYSYMBOL_NUM = 10,                       /* NUM  */
  YYSYMBOL_PLUS = 11,                      /* PLUS  */
  YYSYMBOL_MINUS = 12,                     /* MINUS  */
  YYSYMBOL_TIMES = 13,                     /* TIMES  */
  YYSYMBOL_OVER = 14,                      /* OVER  */
  YYSYMBOL_LT = 15,                        /* LT  */
  YYSYMBOL_LE = 16,                        /* LE  */
  YYSYMBOL_GT = 17,                        /* GT  */
  YYSYMBOL_GE = 18,                        /* GE  */
  YYSYMBOL_EQ = 19,                        /* EQ  */
  YYSYMBOL_NE = 20,                        /* NE  */
  YYSYMBOL_ASSIGN = 21,                    /* ASSIGN  */
  YYSYMBOL_SEMI = 22,                      /* SEMI  */
  YYSYMBOL_COMMA = 23,                     /* COMMA  */
  YYSYMBOL_LPAREN = 24,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 25,                    /* RPAREN  */
  YYSYMBOL_LBRACKET = 26,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 27,                  /* RBRACKET  */
  YYSYMBOL_LBRACE = 28,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 29,                    /* RBRACE  */
  YYSYMBOL_LOWER_THAN_ELSE = 30,           /* LOWER_THAN_ELSE  */
  YYSYMBOL_YYACCEPT = 31,                  /* $accept  */
  YYSYMBOL_programa = 32,                  /* programa  */
  YYSYMBOL_declaracao_lista = 33,          /* declaracao_lista  */
  YYSYMBOL_declaracao = 34,                /* declaracao  */
  YYSYMBOL_id = 35,                        /* id  */
  YYSYMBOL_num = 36,                       /* num  */
  YYSYMBOL_var_declaracao = 37,            /* var_declaracao  */
  YYSYMBOL_tipo_especificador = 38,        /* tipo_especificador  */
  YYSYMBOL_fun_declaracao = 39,            /* fun_declaracao  */
  YYSYMBOL_params = 40,                    /* params  */
  YYSYMBOL_param_lista = 41,               /* param_lista  */
  YYSYMBOL_param = 42,                     /* param  */
  YYSYMBOL_composto_decl = 43,             /* composto_decl  */
  YYSYMBOL_local_declaracoes = 44,         /* local_declaracoes  */
  YYSYMBOL_statement_lista = 45,           /* statement_lista  */
  YYSYMBOL_statement = 46,                 /* statement  */
  YYSYMBOL_expressao_decl = 47,            /* expressao_decl  */
  YYSYMBOL_selecao_decl = 48,              /* selecao_decl  */
  YYSYMBOL_iteracao_decl = 49,             /* iteracao_decl  */
  YYSYMBOL_retorno_decl = 50,              /* retorno_decl  */
  YYSYMBOL_expressao = 51,                 /* expressao  */
  YYSYMBOL_var = 52,                       /* var  */
  YYSYMBOL_simples_expressao = 53,         /* simples_expressao  */
  YYSYMBOL_relacional = 54,                /* relacional  */
  YYSYMBOL_soma_expressao = 55,            /* soma_expressao  */
  YYSYMBOL_soma = 56,                      /* soma  */
  YYSYMBOL_termo = 57,                     /* termo  */
  YYSYMBOL_mult = 58,                      /* mult  */
  YYSYMBOL_fator = 59,                     /* fator  */
  YYSYMBOL_ativacao = 60,                  /* ativacao  */
  YYSYMBOL_args = 61,                      /* args  */
  YYSYMBOL_arg_lista = 62                  /* arg_lista  */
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
typedef yytype_int8 yy_state_t;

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
#define YYFINAL  9
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   101

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  31
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  32
/* YYNRULES -- Number of rules.  */
#define YYNRULES  65
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  104

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   285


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
      25,    26,    27,    28,    29,    30
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint8 yyrline[] =
{
       0,    50,    50,    53,    55,    57,    58,    64,    69,    76,
      82,    90,    94,    99,   108,   109,   111,   113,   115,   121,
     128,   134,   136,   138,   140,   142,   143,   144,   145,   146,
     148,   149,   151,   156,   163,   169,   171,   176,   182,   184,
     185,   190,   195,   197,   198,   199,   200,   201,   202,   204,
     209,   211,   212,   214,   219,   221,   222,   224,   225,   226,
     227,   229,   235,   236,   238,   240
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
  "\"end of file\"", "error", "\"invalid token\"", "ELSE", "IF", "INT",
  "RETURN", "VOID", "WHILE", "ID", "NUM", "PLUS", "MINUS", "TIMES", "OVER",
  "LT", "LE", "GT", "GE", "EQ", "NE", "ASSIGN", "SEMI", "COMMA", "LPAREN",
  "RPAREN", "LBRACKET", "RBRACKET", "LBRACE", "RBRACE", "LOWER_THAN_ELSE",
  "$accept", "programa", "declaracao_lista", "declaracao", "id", "num",
  "var_declaracao", "tipo_especificador", "fun_declaracao", "params",
  "param_lista", "param", "composto_decl", "local_declaracoes",
  "statement_lista", "statement", "expressao_decl", "selecao_decl",
  "iteracao_decl", "retorno_decl", "expressao", "var", "simples_expressao",
  "relacional", "soma_expressao", "soma", "termo", "mult", "fator",
  "ativacao", "args", "arg_lista", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-88)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-16)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
      60,   -88,   -88,     6,    60,   -88,   -88,    18,   -88,   -88,
     -88,   -88,     9,   -88,    61,    52,    21,    18,    46,    49,
     -88,   -88,    47,    50,    45,    60,    53,    51,   -88,   -88,
     -88,   -88,   -88,    60,   -88,    18,     8,    12,    55,     0,
      57,   -88,    -5,   -88,    16,   -88,   -88,   -88,   -88,   -88,
     -88,   -88,    58,    62,   -88,    36,    56,   -88,   -88,    -5,
     -88,    63,    -5,    59,    -5,    -5,   -88,    -5,   -88,   -88,
     -88,   -88,   -88,   -88,   -88,   -88,    -5,    -5,   -88,   -88,
      -5,    64,   -88,    65,   -88,   -88,    66,    54,    67,   -88,
     -88,    38,    56,   -88,    35,    35,   -88,    -5,   -88,    79,
     -88,   -88,    35,   -88
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,    11,    12,     0,     2,     4,     5,     0,     6,     1,
       3,     7,     0,     9,     0,     0,    12,     0,     0,    14,
      17,     8,     0,    18,     0,     0,     0,     0,    22,    13,
      16,    10,    19,    24,    21,     0,     0,     0,     0,     0,
       0,    31,     0,    20,    39,    60,    26,    23,    25,    27,
      28,    29,     0,    58,    38,    42,    50,    54,    59,     0,
      35,     0,     0,     0,    63,     0,    30,     0,    51,    52,
      44,    43,    45,    46,    47,    48,     0,     0,    55,    56,
       0,     0,    36,     0,    57,    65,     0,    62,     0,    37,
      58,    41,    49,    53,     0,     0,    61,     0,    40,    32,
      34,    64,     0,    33
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -88,   -88,   -88,    82,    -6,    72,    68,   -12,   -88,   -88,
     -88,    70,    69,   -88,   -88,   -87,   -88,   -88,   -88,   -88,
     -39,   -16,   -88,   -88,    20,   -88,    11,   -88,    17,   -88,
     -88,   -88
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     3,     4,     5,    44,    45,     6,     7,     8,    18,
      19,    20,    46,    33,    36,    47,    48,    49,    50,    51,
      52,    53,    54,    76,    55,    77,    56,    80,    57,    58,
      86,    87
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      61,    12,    17,    63,    11,    21,     9,    99,   100,    11,
      21,    23,    38,    17,    39,   103,    40,    11,    21,    42,
      81,    35,    60,    83,    42,    85,    88,    11,    89,    37,
      41,    13,    42,    14,    13,    15,    28,    43,    15,    38,
      64,    39,    65,    40,    11,    21,   -15,    68,    69,    68,
      69,    70,    71,    72,    73,    74,    75,    41,   101,    42,
      90,    90,    21,    28,    90,     1,     1,     2,    16,    78,
      79,    24,    25,    28,    26,    31,    27,    97,    32,    59,
      66,    62,   102,    67,    84,    82,    10,    22,    92,    94,
      95,    96,     0,    29,    98,    30,    91,    93,     0,     0,
       0,    34
};

static const yytype_int8 yycheck[] =
{
      39,     7,    14,    42,     9,    10,     0,    94,    95,     9,
      10,    17,     4,    25,     6,   102,     8,     9,    10,    24,
      59,    33,    22,    62,    24,    64,    65,     9,    67,    35,
      22,    22,    24,    24,    22,    26,    28,    29,    26,     4,
      24,     6,    26,     8,     9,    10,    25,    11,    12,    11,
      12,    15,    16,    17,    18,    19,    20,    22,    97,    24,
      76,    77,    10,    28,    80,     5,     5,     7,     7,    13,
      14,    25,    23,    28,    27,    22,    26,    23,    27,    24,
      22,    24,     3,    21,    25,    22,     4,    15,    77,    25,
      25,    25,    -1,    24,    27,    25,    76,    80,    -1,    -1,
      -1,    33
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     5,     7,    32,    33,    34,    37,    38,    39,     0,
      34,     9,    35,    22,    24,    26,     7,    38,    40,    41,
      42,    10,    36,    35,    25,    23,    27,    26,    28,    43,
      42,    22,    27,    44,    37,    38,    45,    35,     4,     6,
       8,    22,    24,    29,    35,    36,    43,    46,    47,    48,
      49,    50,    51,    52,    53,    55,    57,    59,    60,    24,
      22,    51,    24,    51,    24,    26,    22,    21,    11,    12,
      15,    16,    17,    18,    19,    20,    54,    56,    13,    14,
      58,    51,    22,    51,    25,    51,    61,    62,    51,    51,
      52,    55,    57,    59,    25,    25,    25,    23,    27,    46,
      46,    51,     3,    46
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    31,    32,    33,    33,    34,    34,    35,    36,    37,
      37,    38,    38,    39,    40,    40,    41,    41,    42,    42,
      43,    44,    44,    45,    45,    46,    46,    46,    46,    46,
      47,    47,    48,    48,    49,    50,    50,    51,    51,    52,
      52,    53,    53,    54,    54,    54,    54,    54,    54,    55,
      55,    56,    56,    57,    57,    58,    58,    59,    59,    59,
      59,    60,    61,    61,    62,    62
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     1,     1,     1,     1,     1,     3,
       6,     1,     1,     6,     1,     1,     3,     1,     2,     4,
       4,     2,     0,     2,     0,     1,     1,     1,     1,     1,
       2,     1,     5,     7,     5,     2,     3,     3,     1,     1,
       4,     3,     1,     1,     1,     1,     1,     1,     1,     3,
       1,     1,     1,     3,     1,     1,     1,     3,     1,     1,
       1,     4,     1,     0,     3,     1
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
  case 2: /* programa: declaracao_lista  */
#line 51 "cminus.y"
                         { savedTree = yyvsp[0]; }
#line 1220 "cminus.tab.c"
    break;

  case 3: /* declaracao_lista: declaracao_lista declaracao  */
#line 54 "cminus.y"
                         { yyval = adicionaIrmao(yyvsp[-1], yyvsp[0]); }
#line 1226 "cminus.tab.c"
    break;

  case 4: /* declaracao_lista: declaracao  */
#line 55 "cminus.y"
                                  { yyval = yyvsp[0]; }
#line 1232 "cminus.tab.c"
    break;

  case 5: /* declaracao: var_declaracao  */
#line 57 "cminus.y"
                                      { yyval = yyvsp[0]; }
#line 1238 "cminus.tab.c"
    break;

  case 6: /* declaracao: fun_declaracao  */
#line 58 "cminus.y"
                                      { yyval = yyvsp[0]; }
#line 1244 "cminus.tab.c"
    break;

  case 7: /* id: ID  */
#line 65 "cminus.y"
                         { yyval = newExpNode(IdK);
                           yyval->attr.name = copyString(tokenString);
                         }
#line 1252 "cminus.tab.c"
    break;

  case 8: /* num: NUM  */
#line 70 "cminus.y"
                         { yyval = newExpNode(ConstK);
                           yyval->attr.val = atoi(tokenString);
                           yyval->type = Integer;
                         }
#line 1261 "cminus.tab.c"
    break;

  case 9: /* var_declaracao: tipo_especificador id SEMI  */
#line 77 "cminus.y"
                         { yyval = newDeclNode(VarK);
                           yyval->attr.name = yyvsp[-1]->attr.name;
                           yyval->lineno = yyvsp[-1]->lineno;
                           yyval->type = yyvsp[-2]->type;
                         }
#line 1271 "cminus.tab.c"
    break;

  case 10: /* var_declaracao: tipo_especificador id LBRACKET num RBRACKET SEMI  */
#line 83 "cminus.y"
                         { yyval = newDeclNode(VarK);
                           yyval->attr.name = yyvsp[-4]->attr.name;
                           yyval->lineno = yyvsp[-4]->lineno;
                           yyval->type = (yyvsp[-5]->type == Void) ? Void : IntegerArray;
                           yyval->child[0] = yyvsp[-2]; /* tamanho do vetor */
                         }
#line 1282 "cminus.tab.c"
    break;

  case 11: /* tipo_especificador: INT  */
#line 91 "cminus.y"
                         { yyval = newExpNode(TypeK);
                           yyval->type = Integer;
                         }
#line 1290 "cminus.tab.c"
    break;

  case 12: /* tipo_especificador: VOID  */
#line 95 "cminus.y"
                         { yyval = newExpNode(TypeK);
                           yyval->type = Void;
                         }
#line 1298 "cminus.tab.c"
    break;

  case 13: /* fun_declaracao: tipo_especificador id LPAREN params RPAREN composto_decl  */
#line 100 "cminus.y"
                         { yyval = newDeclNode(FunK);
                           yyval->attr.name = yyvsp[-4]->attr.name;
                           yyval->lineno = yyvsp[-4]->lineno;
                           yyval->type = yyvsp[-5]->type;      /* tipo de retorno */
                           yyval->child[0] = yyvsp[-2];        /* parâmetros */
                           yyval->child[1] = yyvsp[0];        /* corpo */
                         }
#line 1310 "cminus.tab.c"
    break;

  case 14: /* params: param_lista  */
#line 108 "cminus.y"
                                   { yyval = yyvsp[0]; }
#line 1316 "cminus.tab.c"
    break;

  case 15: /* params: VOID  */
#line 109 "cminus.y"
                                   { yyval = NULL; }
#line 1322 "cminus.tab.c"
    break;

  case 16: /* param_lista: param_lista COMMA param  */
#line 112 "cminus.y"
                         { yyval = adicionaIrmao(yyvsp[-2], yyvsp[0]); }
#line 1328 "cminus.tab.c"
    break;

  case 17: /* param_lista: param  */
#line 113 "cminus.y"
                             { yyval = yyvsp[0]; }
#line 1334 "cminus.tab.c"
    break;

  case 18: /* param: tipo_especificador id  */
#line 116 "cminus.y"
                         { yyval = newDeclNode(ParamK);
                           yyval->attr.name = yyvsp[0]->attr.name;
                           yyval->lineno = yyvsp[0]->lineno;
                           yyval->type = yyvsp[-1]->type;
                         }
#line 1344 "cminus.tab.c"
    break;

  case 19: /* param: tipo_especificador id LBRACKET RBRACKET  */
#line 122 "cminus.y"
                         { yyval = newDeclNode(ParamK);
                           yyval->attr.name = yyvsp[-2]->attr.name;
                           yyval->lineno = yyvsp[-2]->lineno;
                           yyval->type = (yyvsp[-3]->type == Void) ? Void : IntegerArray;
                         }
#line 1354 "cminus.tab.c"
    break;

  case 20: /* composto_decl: LBRACE local_declaracoes statement_lista RBRACE  */
#line 129 "cminus.y"
                         { yyval = newStmtNode(CompoundK);
                           yyval->child[0] = yyvsp[-2];   /* declarações locais */
                           yyval->child[1] = yyvsp[-1];   /* comandos */
                         }
#line 1363 "cminus.tab.c"
    break;

  case 21: /* local_declaracoes: local_declaracoes var_declaracao  */
#line 135 "cminus.y"
                         { yyval = adicionaIrmao(yyvsp[-1], yyvsp[0]); }
#line 1369 "cminus.tab.c"
    break;

  case 22: /* local_declaracoes: %empty  */
#line 136 "cminus.y"
                              { yyval = NULL; }
#line 1375 "cminus.tab.c"
    break;

  case 23: /* statement_lista: statement_lista statement  */
#line 139 "cminus.y"
                         { yyval = adicionaIrmao(yyvsp[-1], yyvsp[0]); }
#line 1381 "cminus.tab.c"
    break;

  case 24: /* statement_lista: %empty  */
#line 140 "cminus.y"
                              { yyval = NULL; }
#line 1387 "cminus.tab.c"
    break;

  case 25: /* statement: expressao_decl  */
#line 142 "cminus.y"
                                      { yyval = yyvsp[0]; }
#line 1393 "cminus.tab.c"
    break;

  case 26: /* statement: composto_decl  */
#line 143 "cminus.y"
                                      { yyval = yyvsp[0]; }
#line 1399 "cminus.tab.c"
    break;

  case 27: /* statement: selecao_decl  */
#line 144 "cminus.y"
                                      { yyval = yyvsp[0]; }
#line 1405 "cminus.tab.c"
    break;

  case 28: /* statement: iteracao_decl  */
#line 145 "cminus.y"
                                      { yyval = yyvsp[0]; }
#line 1411 "cminus.tab.c"
    break;

  case 29: /* statement: retorno_decl  */
#line 146 "cminus.y"
                                      { yyval = yyvsp[0]; }
#line 1417 "cminus.tab.c"
    break;

  case 30: /* expressao_decl: expressao SEMI  */
#line 148 "cminus.y"
                                      { yyval = yyvsp[-1]; }
#line 1423 "cminus.tab.c"
    break;

  case 31: /* expressao_decl: SEMI  */
#line 149 "cminus.y"
                                      { yyval = NULL; }
#line 1429 "cminus.tab.c"
    break;

  case 32: /* selecao_decl: IF LPAREN expressao RPAREN statement  */
#line 152 "cminus.y"
                         { yyval = newStmtNode(IfK);
                           yyval->child[0] = yyvsp[-2];
                           yyval->child[1] = yyvsp[0];
                         }
#line 1438 "cminus.tab.c"
    break;

  case 33: /* selecao_decl: IF LPAREN expressao RPAREN statement ELSE statement  */
#line 157 "cminus.y"
                         { yyval = newStmtNode(IfK);
                           yyval->child[0] = yyvsp[-4];
                           yyval->child[1] = yyvsp[-2];
                           yyval->child[2] = yyvsp[0];
                         }
#line 1448 "cminus.tab.c"
    break;

  case 34: /* iteracao_decl: WHILE LPAREN expressao RPAREN statement  */
#line 164 "cminus.y"
                         { yyval = newStmtNode(WhileK);
                           yyval->child[0] = yyvsp[-2];
                           yyval->child[1] = yyvsp[0];
                         }
#line 1457 "cminus.tab.c"
    break;

  case 35: /* retorno_decl: RETURN SEMI  */
#line 170 "cminus.y"
                         { yyval = newStmtNode(ReturnK); }
#line 1463 "cminus.tab.c"
    break;

  case 36: /* retorno_decl: RETURN expressao SEMI  */
#line 172 "cminus.y"
                         { yyval = newStmtNode(ReturnK);
                           yyval->child[0] = yyvsp[-1];
                         }
#line 1471 "cminus.tab.c"
    break;

  case 37: /* expressao: var ASSIGN expressao  */
#line 177 "cminus.y"
                         { yyval = newExpNode(AssignK);
                           yyval->lineno = yyvsp[-2]->lineno;
                           yyval->child[0] = yyvsp[-2];
                           yyval->child[1] = yyvsp[0];
                         }
#line 1481 "cminus.tab.c"
    break;

  case 38: /* expressao: simples_expressao  */
#line 182 "cminus.y"
                                         { yyval = yyvsp[0]; }
#line 1487 "cminus.tab.c"
    break;

  case 39: /* var: id  */
#line 184 "cminus.y"
                          { yyval = yyvsp[0]; }
#line 1493 "cminus.tab.c"
    break;

  case 40: /* var: id LBRACKET expressao RBRACKET  */
#line 186 "cminus.y"
                         { yyval = yyvsp[-3];
                           yyval->child[0] = yyvsp[-1];   /* índice */
                         }
#line 1501 "cminus.tab.c"
    break;

  case 41: /* simples_expressao: soma_expressao relacional soma_expressao  */
#line 191 "cminus.y"
                         { yyval = yyvsp[-1];
                           yyval->child[0] = yyvsp[-2];
                           yyval->child[1] = yyvsp[0];
                         }
#line 1510 "cminus.tab.c"
    break;

  case 42: /* simples_expressao: soma_expressao  */
#line 195 "cminus.y"
                                      { yyval = yyvsp[0]; }
#line 1516 "cminus.tab.c"
    break;

  case 43: /* relacional: LE  */
#line 197 "cminus.y"
                          { yyval = newExpNode(OpK); yyval->attr.op = LE; }
#line 1522 "cminus.tab.c"
    break;

  case 44: /* relacional: LT  */
#line 198 "cminus.y"
                          { yyval = newExpNode(OpK); yyval->attr.op = LT; }
#line 1528 "cminus.tab.c"
    break;

  case 45: /* relacional: GT  */
#line 199 "cminus.y"
                          { yyval = newExpNode(OpK); yyval->attr.op = GT; }
#line 1534 "cminus.tab.c"
    break;

  case 46: /* relacional: GE  */
#line 200 "cminus.y"
                          { yyval = newExpNode(OpK); yyval->attr.op = GE; }
#line 1540 "cminus.tab.c"
    break;

  case 47: /* relacional: EQ  */
#line 201 "cminus.y"
                          { yyval = newExpNode(OpK); yyval->attr.op = EQ; }
#line 1546 "cminus.tab.c"
    break;

  case 48: /* relacional: NE  */
#line 202 "cminus.y"
                          { yyval = newExpNode(OpK); yyval->attr.op = NE; }
#line 1552 "cminus.tab.c"
    break;

  case 49: /* soma_expressao: soma_expressao soma termo  */
#line 205 "cminus.y"
                         { yyval = yyvsp[-1];
                           yyval->child[0] = yyvsp[-2];
                           yyval->child[1] = yyvsp[0];
                         }
#line 1561 "cminus.tab.c"
    break;

  case 50: /* soma_expressao: termo  */
#line 209 "cminus.y"
                             { yyval = yyvsp[0]; }
#line 1567 "cminus.tab.c"
    break;

  case 51: /* soma: PLUS  */
#line 211 "cminus.y"
                             { yyval = newExpNode(OpK); yyval->attr.op = PLUS; }
#line 1573 "cminus.tab.c"
    break;

  case 52: /* soma: MINUS  */
#line 212 "cminus.y"
                             { yyval = newExpNode(OpK); yyval->attr.op = MINUS; }
#line 1579 "cminus.tab.c"
    break;

  case 53: /* termo: termo mult fator  */
#line 215 "cminus.y"
                         { yyval = yyvsp[-1];
                           yyval->child[0] = yyvsp[-2];
                           yyval->child[1] = yyvsp[0];
                         }
#line 1588 "cminus.tab.c"
    break;

  case 54: /* termo: fator  */
#line 219 "cminus.y"
                             { yyval = yyvsp[0]; }
#line 1594 "cminus.tab.c"
    break;

  case 55: /* mult: TIMES  */
#line 221 "cminus.y"
                             { yyval = newExpNode(OpK); yyval->attr.op = TIMES; }
#line 1600 "cminus.tab.c"
    break;

  case 56: /* mult: OVER  */
#line 222 "cminus.y"
                             { yyval = newExpNode(OpK); yyval->attr.op = OVER; }
#line 1606 "cminus.tab.c"
    break;

  case 57: /* fator: LPAREN expressao RPAREN  */
#line 224 "cminus.y"
                                               { yyval = yyvsp[-1]; }
#line 1612 "cminus.tab.c"
    break;

  case 58: /* fator: var  */
#line 225 "cminus.y"
                                { yyval = yyvsp[0]; }
#line 1618 "cminus.tab.c"
    break;

  case 59: /* fator: ativacao  */
#line 226 "cminus.y"
                                { yyval = yyvsp[0]; }
#line 1624 "cminus.tab.c"
    break;

  case 60: /* fator: num  */
#line 227 "cminus.y"
                                { yyval = yyvsp[0]; }
#line 1630 "cminus.tab.c"
    break;

  case 61: /* ativacao: id LPAREN args RPAREN  */
#line 230 "cminus.y"
                         { yyval = yyvsp[-3];
                           yyval->kind.exp = CallK;
                           yyval->child[0] = yyvsp[-1];   /* argumentos */
                         }
#line 1639 "cminus.tab.c"
    break;

  case 62: /* args: arg_lista  */
#line 235 "cminus.y"
                                 { yyval = yyvsp[0]; }
#line 1645 "cminus.tab.c"
    break;

  case 63: /* args: %empty  */
#line 236 "cminus.y"
                                 { yyval = NULL; }
#line 1651 "cminus.tab.c"
    break;

  case 64: /* arg_lista: arg_lista COMMA expressao  */
#line 239 "cminus.y"
                         { yyval = adicionaIrmao(yyvsp[-2], yyvsp[0]); }
#line 1657 "cminus.tab.c"
    break;

  case 65: /* arg_lista: expressao  */
#line 240 "cminus.y"
                                 { yyval = yyvsp[0]; }
#line 1663 "cminus.tab.c"
    break;


#line 1667 "cminus.tab.c"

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

#line 243 "cminus.y"


static void yyerror(const char * message)
{ (void) message; /* a mensagem do Bison não é usada */
  fprintf(listing,"ERRO SINTÁTICO: %s LINHA: %d\n",
          tokenString[0] != '\0' ? tokenString : "EOF", lineno);
  Error = TRUE;
}

/* yylex calls getToken to make Yacc/Bison output
 * compatible with earlier versions of the scanner
 */
static int yylex(void)
{ return getToken(); }

TreeNode * parse(void)
{ if (yyparse() != 0)
  { Error = TRUE;
    consomeRestante(); /* mostra os erros léxicos do resto do arquivo */
  }
  return savedTree;
}
