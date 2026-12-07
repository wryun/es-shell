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
#define YYPURE 2

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 3 "./parse.y"

/* Some yaccs insist on including stdlib.h */
#include "es.h"
#include "syntax.h"
#include "input.h"

#line 78 "y.tab.c"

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

/* Use api.header.include to #include this header
   instead of duplicating it here.  */
#ifndef YY_YY_Y_TAB_H_INCLUDED
# define YY_YY_Y_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif
/* "%code requires" blocks.  */
#line 11 "./parse.y"

typedef struct Input Input;
typedef struct Parser Parser;
typedef struct Here Here;

#line 119 "y.tab.c"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    WORD = 258,                    /* WORD  */
    QWORD = 259,                   /* QWORD  */
    LOCAL = 260,                   /* LOCAL  */
    LET = 261,                     /* LET  */
    FOR = 262,                     /* FOR  */
    CLOSURE = 263,                 /* CLOSURE  */
    FN = 264,                      /* FN  */
    REDIR = 265,                   /* REDIR  */
    DUP = 266,                     /* DUP  */
    READFROM = 267,                /* READFROM  */
    WRITETO = 268,                 /* WRITETO  */
    ANDAND = 269,                  /* ANDAND  */
    BACKBACK = 270,                /* BACKBACK  */
    BBFLAT = 271,                  /* BBFLAT  */
    BFLAT = 272,                   /* BFLAT  */
    EXTRACT = 273,                 /* EXTRACT  */
    CALL = 274,                    /* CALL  */
    COUNT = 275,                   /* COUNT  */
    FLAT = 276,                    /* FLAT  */
    OROR = 277,                    /* OROR  */
    PRIM = 278,                    /* PRIM  */
    SUB = 279,                     /* SUB  */
    NL = 280,                      /* NL  */
    ENDFILE = 281,                 /* ENDFILE  */
    ERROR = 282,                   /* ERROR  */
    MATCH = 283,                   /* MATCH  */
    PIPE = 284                     /* PIPE  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 40 "./parse.y"

	Tree *tree;
	char *str;
	NodeKind kind;

#line 171 "y.tab.c"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif




int yyparse (Parser *p);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_WORD = 3,                       /* WORD  */
  YYSYMBOL_QWORD = 4,                      /* QWORD  */
  YYSYMBOL_LOCAL = 5,                      /* LOCAL  */
  YYSYMBOL_LET = 6,                        /* LET  */
  YYSYMBOL_FOR = 7,                        /* FOR  */
  YYSYMBOL_CLOSURE = 8,                    /* CLOSURE  */
  YYSYMBOL_FN = 9,                         /* FN  */
  YYSYMBOL_REDIR = 10,                     /* REDIR  */
  YYSYMBOL_DUP = 11,                       /* DUP  */
  YYSYMBOL_READFROM = 12,                  /* READFROM  */
  YYSYMBOL_WRITETO = 13,                   /* WRITETO  */
  YYSYMBOL_ANDAND = 14,                    /* ANDAND  */
  YYSYMBOL_BACKBACK = 15,                  /* BACKBACK  */
  YYSYMBOL_BBFLAT = 16,                    /* BBFLAT  */
  YYSYMBOL_BFLAT = 17,                     /* BFLAT  */
  YYSYMBOL_EXTRACT = 18,                   /* EXTRACT  */
  YYSYMBOL_CALL = 19,                      /* CALL  */
  YYSYMBOL_COUNT = 20,                     /* COUNT  */
  YYSYMBOL_FLAT = 21,                      /* FLAT  */
  YYSYMBOL_OROR = 22,                      /* OROR  */
  YYSYMBOL_PRIM = 23,                      /* PRIM  */
  YYSYMBOL_SUB = 24,                       /* SUB  */
  YYSYMBOL_NL = 25,                        /* NL  */
  YYSYMBOL_ENDFILE = 26,                   /* ENDFILE  */
  YYSYMBOL_ERROR = 27,                     /* ERROR  */
  YYSYMBOL_MATCH = 28,                     /* MATCH  */
  YYSYMBOL_29_ = 29,                       /* '^'  */
  YYSYMBOL_30_ = 30,                       /* '='  */
  YYSYMBOL_31_ = 31,                       /* ')'  */
  YYSYMBOL_32_ = 32,                       /* '!'  */
  YYSYMBOL_PIPE = 33,                      /* PIPE  */
  YYSYMBOL_34_ = 34,                       /* '$'  */
  YYSYMBOL_35_ = 35,                       /* ';'  */
  YYSYMBOL_36_ = 36,                       /* '&'  */
  YYSYMBOL_37_ = 37,                       /* '('  */
  YYSYMBOL_38_ = 38,                       /* '~'  */
  YYSYMBOL_39_ = 39,                       /* '{'  */
  YYSYMBOL_40_ = 40,                       /* '}'  */
  YYSYMBOL_41_ = 41,                       /* '@'  */
  YYSYMBOL_42_ = 42,                       /* '`'  */
  YYSYMBOL_YYACCEPT = 43,                  /* $accept  */
  YYSYMBOL_es = 44,                        /* es  */
  YYSYMBOL_end = 45,                       /* end  */
  YYSYMBOL_line = 46,                      /* line  */
  YYSYMBOL_body = 47,                      /* body  */
  YYSYMBOL_cmdsa = 48,                     /* cmdsa  */
  YYSYMBOL_cmdsan = 49,                    /* cmdsan  */
  YYSYMBOL_cmd = 50,                       /* cmd  */
  YYSYMBOL_cases = 51,                     /* cases  */
  YYSYMBOL_case = 52,                      /* case  */
  YYSYMBOL_simple = 53,                    /* simple  */
  YYSYMBOL_args = 54,                      /* args  */
  YYSYMBOL_redir = 55,                     /* redir  */
  YYSYMBOL_bindings = 56,                  /* bindings  */
  YYSYMBOL_binding = 57,                   /* binding  */
  YYSYMBOL_assign = 58,                    /* assign  */
  YYSYMBOL_fn = 59,                        /* fn  */
  YYSYMBOL_first = 60,                     /* first  */
  YYSYMBOL_sword = 61,                     /* sword  */
  YYSYMBOL_word = 62,                      /* word  */
  YYSYMBOL_comword = 63,                   /* comword  */
  YYSYMBOL_param = 64,                     /* param  */
  YYSYMBOL_params = 65,                    /* params  */
  YYSYMBOL_words = 66,                     /* words  */
  YYSYMBOL_nlwords = 67,                   /* nlwords  */
  YYSYMBOL_nl = 68,                        /* nl  */
  YYSYMBOL_caret = 69,                     /* caret  */
  YYSYMBOL_binder = 70,                    /* binder  */
  YYSYMBOL_keyword = 71                    /* keyword  */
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
#define YYFINAL  80
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   598

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  43
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  29
/* YYNRULES -- Number of rules.  */
#define YYNRULES  97
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  161

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   284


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
       2,     2,     2,    32,     2,     2,    34,     2,    36,     2,
      37,    31,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    35,
       2,    30,     2,     2,    41,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,    29,     2,    42,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    39,     2,    40,    38,     2,     2,     2,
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
      25,    26,    27,    28,    33
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint8 yyrline[] =
{
       0,    56,    56,    57,    59,    60,    62,    63,    65,    66,
      68,    69,    71,    72,    74,    75,    76,    77,    78,    79,
      80,    81,    82,    83,    84,    85,    86,    88,    89,    90,
      92,    93,    95,    96,    98,    99,   100,   101,   103,   104,
     106,   107,   108,   110,   111,   112,   114,   116,   117,   119,
     120,   122,   123,   125,   126,   128,   129,   130,   131,   132,
     133,   134,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   145,   146,   148,   149,   151,   152,   154,   155,   156,
     158,   159,   161,   162,   164,   165,   166,   167,   169,   170,
     171,   172,   173,   174,   175,   176,   177,   178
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
  "\"end of file\"", "error", "\"invalid token\"", "WORD", "QWORD",
  "LOCAL", "LET", "FOR", "CLOSURE", "FN", "REDIR", "DUP", "READFROM",
  "WRITETO", "ANDAND", "BACKBACK", "BBFLAT", "BFLAT", "EXTRACT", "CALL",
  "COUNT", "FLAT", "OROR", "PRIM", "SUB", "NL", "ENDFILE", "ERROR",
  "MATCH", "'^'", "'='", "')'", "'!'", "PIPE", "'$'", "';'", "'&'", "'('",
  "'~'", "'{'", "'}'", "'@'", "'`'", "$accept", "es", "end", "line",
  "body", "cmdsa", "cmdsan", "cmd", "cases", "case", "simple", "args",
  "redir", "bindings", "binding", "assign", "fn", "first", "sword", "word",
  "comword", "param", "params", "words", "nlwords", "nl", "caret",
  "binder", "keyword", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-121)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-83)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     160,    82,  -121,  -121,  -121,  -121,  -121,  -121,   480,   480,
    -121,   360,   360,   480,   480,   480,   480,   480,   480,   480,
       7,   480,   -15,   480,  -121,   480,   360,  -121,   480,    23,
      82,   360,   562,  -121,   360,  -121,   200,  -121,  -121,  -121,
    -121,  -121,  -121,  -121,  -121,  -121,  -121,  -121,  -121,  -121,
    -121,  -121,  -121,  -121,    16,  -121,  -121,    21,    40,  -121,
     360,   104,    41,   400,   400,  -121,    21,  -121,  -121,  -121,
    -121,    21,  -121,   360,    37,   240,    21,    45,    43,  -121,
    -121,  -121,  -121,  -121,  -121,  -121,  -121,  -121,    32,   520,
     280,  -121,  -121,    21,    65,     2,   480,    48,  -121,  -121,
    -121,  -121,  -121,  -121,   480,    11,    32,  -121,  -121,  -121,
      21,   480,  -121,   360,  -121,   320,   320,   320,  -121,  -121,
      21,   -15,  -121,    55,  -121,   360,    21,   480,   440,    64,
      32,    32,  -121,  -121,    74,  -121,  -121,    83,    71,    75,
    -121,   552,  -121,  -121,   480,    55,  -121,    55,  -121,  -121,
     480,  -121,   480,    93,  -121,   320,  -121,  -121,  -121,   480,
     110
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,    71,    72,    84,    85,    86,    87,     0,     0,
      38,    14,    14,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    82,     0,    77,     0,    14,    73,     0,     0,
       0,    14,     6,    15,    14,    18,    32,    49,    55,    80,
       4,     5,     3,    92,    93,    94,    96,    95,    91,    97,
      90,    88,    89,    53,    48,    51,    52,    39,     0,    12,
      14,     8,     0,     0,     0,    68,    75,    63,    64,    65,
      66,    80,    83,    14,    61,     0,    75,     0,     0,    67,
       1,     2,     7,    80,    80,    80,    10,    11,    16,    83,
      33,    35,    17,    34,     0,     0,     0,     0,    59,     9,
      13,    60,    69,    70,    25,     0,    23,    75,    79,    56,
      78,    24,    57,    14,    74,    14,    14,    14,    50,    37,
      36,    82,    81,    43,    54,    14,    76,    30,     0,     0,
      20,    21,    22,    75,     0,    40,    44,    82,     0,     0,
      27,     0,    62,    58,    46,    43,    80,    43,    45,    47,
      30,    26,    30,    31,    42,    14,    41,    29,    28,     0,
      19
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
    -121,  -121,    97,   100,   -11,    25,  -121,     4,  -121,  -120,
    -121,  -121,   -33,  -121,   -17,    -4,   -54,   -57,   -10,     8,
       0,   -35,    80,   -70,  -121,   -43,   -20,  -121,  -121
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,    29,    42,    30,    58,    59,    60,    61,   139,   140,
      33,    90,    34,   134,   135,    92,    35,    36,    53,   126,
      55,    38,    78,   104,    75,    95,    94,    39,    56
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      37,    62,    73,    91,    32,    65,   111,    67,    68,    69,
      70,    37,    37,    74,    72,    77,    54,    57,    79,   -73,
     -73,    63,    64,    80,    66,    31,    37,   122,   105,    71,
     157,    37,   158,    76,    37,    32,   122,   128,    88,   123,
     115,   116,   117,   114,    93,    96,     2,     3,   127,    99,
      96,     2,     3,   102,   103,   -73,    31,   119,     2,     3,
      37,   107,   114,   144,     8,    85,   137,    11,    12,   136,
      13,    14,    15,    37,    17,    18,    19,   106,    20,   118,
      98,   101,   113,   110,   153,   112,   124,   125,   137,    23,
     137,   136,    24,   136,    26,   121,    27,    28,   120,   145,
     150,   133,   129,   155,   143,   146,   151,    40,    41,   147,
     152,   149,    89,    37,   138,    37,    37,    37,    83,   130,
     131,   132,   159,    37,    83,    37,    84,    81,   154,   100,
     156,    82,    84,   148,    97,   141,     0,    85,     0,    86,
      87,    37,     0,    85,     0,    37,     0,    37,     0,   118,
       0,     0,     0,     0,     0,    37,     0,     0,   141,   160,
     141,     1,     0,     2,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,   -14,    13,    14,    15,    16,    17,
      18,    19,   -14,    20,     0,   -14,   -14,     0,    21,     0,
       0,     0,    22,   -14,    23,   -14,   -14,    24,    25,    26,
       0,    27,    28,     2,     3,    43,    44,    45,    46,    47,
       9,    10,    11,    12,     0,    13,    14,    15,    48,    17,
      18,    19,     0,    20,     0,     0,     0,     0,    49,    89,
     -82,     0,    51,     0,    23,     0,     0,    24,    52,    26,
       0,    27,    28,     2,     3,    43,    44,    45,    46,    47,
       0,     0,    11,    12,     0,    13,    14,    15,    48,    17,
      18,    19,     0,    20,     0,   108,     0,     0,    49,     0,
      50,   109,    51,     0,    23,     0,     0,    24,    52,    26,
       0,    27,    28,     2,     3,    43,    44,    45,    46,    47,
       9,    10,    11,    12,     0,    13,    14,    15,    48,    17,
      18,    19,     0,    20,     0,     0,     0,     0,    49,     0,
      50,     0,    51,     0,    23,     0,     0,    24,    52,    26,
       0,    27,    28,     2,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,     0,    13,    14,    15,    16,    17,
      18,    19,     0,    20,     0,   122,     0,     0,    21,     0,
       0,     0,    22,     0,    23,     0,     0,    24,    25,    26,
       0,    27,    28,     2,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,     0,    13,    14,    15,    16,    17,
      18,    19,     0,    20,     0,     0,     0,     0,    21,     0,
       0,     0,    22,     0,    23,     0,     0,    24,    25,    26,
       0,    27,    28,     2,     3,    43,    44,    45,    46,    47,
       0,     0,    11,    12,     0,    13,    14,    15,    48,    17,
      18,    19,     0,    20,     0,     0,     0,     0,    49,    96,
      50,     0,    51,     0,    23,     0,     0,    24,    52,    26,
       0,    27,    28,     2,     3,    43,    44,    45,    46,    47,
       0,     0,    11,    12,     0,    13,    14,    15,    48,    17,
      18,    19,     0,    20,     0,     0,     0,     0,    49,     0,
      50,   142,    51,     0,    23,     0,     0,    24,    52,    26,
       0,    27,    28,     2,     3,    43,    44,    45,    46,    47,
       0,     0,    11,    12,     0,    13,    14,    15,    48,    17,
      18,    19,     0,    20,     0,     0,     0,     0,    49,     0,
      50,     0,    51,     0,    23,     0,     0,    24,    52,    26,
       0,    27,    28,     2,     3,    43,    44,    45,    46,    47,
       0,     0,    11,    12,     0,    13,    14,    15,    48,    17,
      18,    19,     0,    20,     0,     0,     0,     0,    49,     0,
       0,     0,    51,     0,    23,     2,     3,    24,    52,    26,
       0,    27,    28,     0,    11,    12,     0,    13,    14,    15,
       0,    17,    18,    19,     0,    20,    83,     0,     0,     0,
       0,    96,     0,     0,    84,     0,    23,     0,     0,    24,
       0,    26,     0,    27,    28,    85,     0,    86,    87
};

static const yytype_int16 yycheck[] =
{
       0,    12,    22,    36,     0,    15,    76,    17,    18,    19,
       3,    11,    12,    23,    29,    26,     8,     9,    28,     3,
       4,    13,    14,     0,    16,     0,    26,    25,    71,    21,
     150,    31,   152,    25,    34,    31,    25,   107,    34,    37,
      83,    84,    85,    78,    36,    29,     3,     4,    37,    60,
      29,     3,     4,    63,    64,    39,    31,    90,     3,     4,
      60,    24,    97,   133,     9,    33,   123,    12,    13,   123,
      15,    16,    17,    73,    19,    20,    21,    73,    23,    89,
      40,    40,    39,    75,   141,    40,    96,    39,   145,    34,
     147,   145,    37,   147,    39,    30,    41,    42,    90,    25,
      25,   121,   113,   146,    40,    31,    31,    25,    26,    35,
      35,    40,    29,   113,   125,   115,   116,   117,    14,   115,
     116,   117,    29,   123,    14,   125,    22,    30,   145,    25,
     147,    31,    22,   137,    54,   127,    -1,    33,    -1,    35,
      36,   141,    -1,    33,    -1,   145,    -1,   147,    -1,   159,
      -1,    -1,    -1,    -1,    -1,   155,    -1,    -1,   150,   155,
     152,     1,    -1,     3,     4,     5,     6,     7,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    -1,    25,    26,    -1,    28,    -1,
      -1,    -1,    32,    33,    34,    35,    36,    37,    38,    39,
      -1,    41,    42,     3,     4,     5,     6,     7,     8,     9,
      10,    11,    12,    13,    -1,    15,    16,    17,    18,    19,
      20,    21,    -1,    23,    -1,    -1,    -1,    -1,    28,    29,
      30,    -1,    32,    -1,    34,    -1,    -1,    37,    38,    39,
      -1,    41,    42,     3,     4,     5,     6,     7,     8,     9,
      -1,    -1,    12,    13,    -1,    15,    16,    17,    18,    19,
      20,    21,    -1,    23,    -1,    25,    -1,    -1,    28,    -1,
      30,    31,    32,    -1,    34,    -1,    -1,    37,    38,    39,
      -1,    41,    42,     3,     4,     5,     6,     7,     8,     9,
      10,    11,    12,    13,    -1,    15,    16,    17,    18,    19,
      20,    21,    -1,    23,    -1,    -1,    -1,    -1,    28,    -1,
      30,    -1,    32,    -1,    34,    -1,    -1,    37,    38,    39,
      -1,    41,    42,     3,     4,     5,     6,     7,     8,     9,
      10,    11,    12,    13,    -1,    15,    16,    17,    18,    19,
      20,    21,    -1,    23,    -1,    25,    -1,    -1,    28,    -1,
      -1,    -1,    32,    -1,    34,    -1,    -1,    37,    38,    39,
      -1,    41,    42,     3,     4,     5,     6,     7,     8,     9,
      10,    11,    12,    13,    -1,    15,    16,    17,    18,    19,
      20,    21,    -1,    23,    -1,    -1,    -1,    -1,    28,    -1,
      -1,    -1,    32,    -1,    34,    -1,    -1,    37,    38,    39,
      -1,    41,    42,     3,     4,     5,     6,     7,     8,     9,
      -1,    -1,    12,    13,    -1,    15,    16,    17,    18,    19,
      20,    21,    -1,    23,    -1,    -1,    -1,    -1,    28,    29,
      30,    -1,    32,    -1,    34,    -1,    -1,    37,    38,    39,
      -1,    41,    42,     3,     4,     5,     6,     7,     8,     9,
      -1,    -1,    12,    13,    -1,    15,    16,    17,    18,    19,
      20,    21,    -1,    23,    -1,    -1,    -1,    -1,    28,    -1,
      30,    31,    32,    -1,    34,    -1,    -1,    37,    38,    39,
      -1,    41,    42,     3,     4,     5,     6,     7,     8,     9,
      -1,    -1,    12,    13,    -1,    15,    16,    17,    18,    19,
      20,    21,    -1,    23,    -1,    -1,    -1,    -1,    28,    -1,
      30,    -1,    32,    -1,    34,    -1,    -1,    37,    38,    39,
      -1,    41,    42,     3,     4,     5,     6,     7,     8,     9,
      -1,    -1,    12,    13,    -1,    15,    16,    17,    18,    19,
      20,    21,    -1,    23,    -1,    -1,    -1,    -1,    28,    -1,
      -1,    -1,    32,    -1,    34,     3,     4,    37,    38,    39,
      -1,    41,    42,    -1,    12,    13,    -1,    15,    16,    17,
      -1,    19,    20,    21,    -1,    23,    14,    -1,    -1,    -1,
      -1,    29,    -1,    -1,    22,    -1,    34,    -1,    -1,    37,
      -1,    39,    -1,    41,    42,    33,    -1,    35,    36
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     1,     3,     4,     5,     6,     7,     8,     9,    10,
      11,    12,    13,    15,    16,    17,    18,    19,    20,    21,
      23,    28,    32,    34,    37,    38,    39,    41,    42,    44,
      46,    48,    50,    53,    55,    59,    60,    63,    64,    70,
      25,    26,    45,     5,     6,     7,     8,     9,    18,    28,
      30,    32,    38,    61,    62,    63,    71,    62,    47,    48,
      49,    50,    47,    62,    62,    61,    62,    61,    61,    61,
       3,    62,    29,    69,    61,    67,    62,    47,    65,    61,
       0,    45,    46,    14,    22,    33,    35,    36,    50,    29,
      54,    55,    58,    62,    69,    68,    29,    65,    40,    47,
      25,    40,    61,    61,    66,    68,    50,    24,    25,    31,
      62,    66,    40,    39,    64,    68,    68,    68,    61,    55,
      62,    30,    25,    37,    61,    39,    62,    37,    66,    47,
      50,    50,    50,    69,    56,    57,    59,    60,    47,    51,
      52,    62,    31,    40,    66,    25,    31,    35,    58,    40,
      25,    31,    35,    60,    57,    68,    57,    52,    52,    29,
      50
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    43,    44,    44,    45,    45,    46,    46,    47,    47,
      48,    48,    49,    49,    50,    50,    50,    50,    50,    50,
      50,    50,    50,    50,    50,    50,    50,    51,    51,    51,
      52,    52,    53,    53,    54,    54,    54,    54,    55,    55,
      56,    56,    56,    57,    57,    57,    58,    59,    59,    60,
      60,    61,    61,    62,    62,    63,    63,    63,    63,    63,
      63,    63,    63,    63,    63,    63,    63,    63,    63,    63,
      63,    64,    64,    65,    65,    66,    66,    67,    67,    67,
      68,    68,    69,    69,    70,    70,    70,    70,    71,    71,
      71,    71,    71,    71,    71,    71,    71,    71
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     2,     2,     1,     1,     1,     2,     1,     2,
       2,     2,     1,     2,     0,     1,     2,     2,     1,     7,
       4,     4,     4,     3,     3,     3,     6,     1,     3,     3,
       0,     2,     1,     2,     1,     1,     2,     2,     1,     2,
       1,     3,     3,     0,     1,     2,     4,     6,     2,     1,
       3,     1,     1,     1,     3,     1,     3,     3,     5,     3,
       3,     2,     5,     2,     2,     2,     2,     2,     2,     3,
       3,     1,     1,     0,     2,     0,     2,     0,     2,     2,
       0,     2,     0,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1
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
        yyerror (p, YY_("syntax error: cannot back up")); \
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
                  Kind, Value, p); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, Parser *p)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (p);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, Parser *p)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep, p);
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
                 int yyrule, Parser *p)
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
                       &yyvsp[(yyi + 1) - (yynrhs)], p);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule, p); \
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
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, Parser *p)
{
  YY_USE (yyvaluep);
  YY_USE (p);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}






/*----------.
| yyparse.  |
`----------*/

int
yyparse (Parser *p)
{
/* Lookahead token kind.  */
int yychar;


/* The semantic value of the lookahead symbol.  */
/* Default value used for initialization, for pacifying older GCCs
   or non-GCC compilers.  */
YY_INITIAL_VALUE (static YYSTYPE yyval_default;)
YYSTYPE yylval YY_INITIAL_VALUE (= yyval_default);

    /* Number of syntax errors so far.  */
    int yynerrs = 0;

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
      yychar = yylex (&yylval, p);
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
  case 2: /* es: line end  */
#line 56 "./parse.y"
                                { p->tree = (yyvsp[-1].tree); YYACCEPT; }
#line 1422 "y.tab.c"
    break;

  case 3: /* es: error end  */
#line 57 "./parse.y"
                                { yyerrok; p->tree = NULL; YYABORT; }
#line 1428 "y.tab.c"
    break;

  case 4: /* end: NL  */
#line 59 "./parse.y"
                                { if (!readheredocs(p, FALSE)) YYABORT; }
#line 1434 "y.tab.c"
    break;

  case 5: /* end: ENDFILE  */
#line 60 "./parse.y"
                                { if (!readheredocs(p, TRUE)) YYABORT; }
#line 1440 "y.tab.c"
    break;

  case 6: /* line: cmd  */
#line 62 "./parse.y"
                                { (yyval.tree) = (yyvsp[0].tree); }
#line 1446 "y.tab.c"
    break;

  case 7: /* line: cmdsa line  */
#line 63 "./parse.y"
                                { (yyval.tree) = mkseq("%seq", (yyvsp[-1].tree), (yyvsp[0].tree)); }
#line 1452 "y.tab.c"
    break;

  case 8: /* body: cmd  */
#line 65 "./parse.y"
                                { (yyval.tree) = (yyvsp[0].tree); }
#line 1458 "y.tab.c"
    break;

  case 9: /* body: cmdsan body  */
#line 66 "./parse.y"
                                { (yyval.tree) = mkseq("%seq", (yyvsp[-1].tree), (yyvsp[0].tree)); }
#line 1464 "y.tab.c"
    break;

  case 10: /* cmdsa: cmd ';'  */
#line 68 "./parse.y"
                                { (yyval.tree) = (yyvsp[-1].tree); }
#line 1470 "y.tab.c"
    break;

  case 11: /* cmdsa: cmd '&'  */
#line 69 "./parse.y"
                                { (yyval.tree) = prefix("%background", mk(nList, thunkify((yyvsp[-1].tree)), NULL)); }
#line 1476 "y.tab.c"
    break;

  case 12: /* cmdsan: cmdsa  */
#line 71 "./parse.y"
                                { (yyval.tree) = (yyvsp[0].tree); }
#line 1482 "y.tab.c"
    break;

  case 13: /* cmdsan: cmd NL  */
#line 72 "./parse.y"
                                { (yyval.tree) = (yyvsp[-1].tree); if (!readheredocs(p, FALSE)) YYABORT; }
#line 1488 "y.tab.c"
    break;

  case 14: /* cmd: %empty  */
#line 74 "./parse.y"
                                                { (yyval.tree) = NULL; }
#line 1494 "y.tab.c"
    break;

  case 15: /* cmd: simple  */
#line 75 "./parse.y"
                                                { (yyval.tree) = redirect(p, (yyvsp[0].tree)); if ((yyval.tree) == &errornode) YYABORT; }
#line 1500 "y.tab.c"
    break;

  case 16: /* cmd: redir cmd  */
#line 76 "./parse.y"
                                                { (yyval.tree) = redirect(p, mk(nRedir, (yyvsp[-1].tree), (yyvsp[0].tree))); if ((yyval.tree) == &errornode) YYABORT; }
#line 1506 "y.tab.c"
    break;

  case 17: /* cmd: first assign  */
#line 77 "./parse.y"
                                                { (yyval.tree) = redirect(p, mk(nAssign, (yyvsp[-1].tree), (yyvsp[0].tree))); }
#line 1512 "y.tab.c"
    break;

  case 18: /* cmd: fn  */
#line 78 "./parse.y"
                                                { (yyval.tree) = redirect(p, (yyvsp[0].tree)); }
#line 1518 "y.tab.c"
    break;

  case 19: /* cmd: binder nl '(' bindings ')' nl cmd  */
#line 79 "./parse.y"
                                                { (yyval.tree) = redirect(p, mk((yyvsp[-6].kind), (yyvsp[-3].tree), (yyvsp[0].tree))); }
#line 1524 "y.tab.c"
    break;

  case 20: /* cmd: cmd ANDAND nl cmd  */
#line 80 "./parse.y"
                                                { (yyval.tree) = mkseq("%and", (yyvsp[-3].tree), (yyvsp[0].tree)); }
#line 1530 "y.tab.c"
    break;

  case 21: /* cmd: cmd OROR nl cmd  */
#line 81 "./parse.y"
                                                { (yyval.tree) = mkseq("%or", (yyvsp[-3].tree), (yyvsp[0].tree)); }
#line 1536 "y.tab.c"
    break;

  case 22: /* cmd: cmd PIPE nl cmd  */
#line 82 "./parse.y"
                                                { (yyval.tree) = mkpipe((yyvsp[-3].tree), (yyvsp[-2].tree)->u[0].i, (yyvsp[-2].tree)->u[1].i, (yyvsp[0].tree)); }
#line 1542 "y.tab.c"
    break;

  case 23: /* cmd: '!' caret cmd  */
#line 83 "./parse.y"
                                                { (yyval.tree) = prefix("%not", mk(nList, thunkify((yyvsp[0].tree)), NULL)); }
#line 1548 "y.tab.c"
    break;

  case 24: /* cmd: '~' word words  */
#line 84 "./parse.y"
                                                { (yyval.tree) = redirect(p, mk(nMatch, (yyvsp[-1].tree), (yyvsp[0].tree))); }
#line 1554 "y.tab.c"
    break;

  case 25: /* cmd: EXTRACT word words  */
#line 85 "./parse.y"
                                                { (yyval.tree) = redirect(p, mk(nExtract, (yyvsp[-1].tree), (yyvsp[0].tree))); }
#line 1560 "y.tab.c"
    break;

  case 26: /* cmd: MATCH word nl '(' cases ')'  */
#line 86 "./parse.y"
                                                { (yyval.tree) = mkmatch(p, (yyvsp[-4].tree), (yyvsp[-1].tree)); }
#line 1566 "y.tab.c"
    break;

  case 27: /* cases: case  */
#line 88 "./parse.y"
                                        { (yyval.tree) = treecons((yyvsp[0].tree), NULL); }
#line 1572 "y.tab.c"
    break;

  case 28: /* cases: cases ';' case  */
#line 89 "./parse.y"
                                        { (yyval.tree) = treeconsend((yyvsp[-2].tree), (yyvsp[0].tree)); }
#line 1578 "y.tab.c"
    break;

  case 29: /* cases: cases NL case  */
#line 90 "./parse.y"
                                        { (yyval.tree) = treeconsend((yyvsp[-2].tree), (yyvsp[0].tree)); }
#line 1584 "y.tab.c"
    break;

  case 30: /* case: %empty  */
#line 92 "./parse.y"
                                        { (yyval.tree) = NULL; }
#line 1590 "y.tab.c"
    break;

  case 31: /* case: word first  */
#line 93 "./parse.y"
                                        { (yyval.tree) = mk(nMatch, (yyvsp[-1].tree), thunkify(redirect(p, (yyvsp[0].tree)))); }
#line 1596 "y.tab.c"
    break;

  case 32: /* simple: first  */
#line 95 "./parse.y"
                                        { (yyval.tree) = treecons((yyvsp[0].tree), NULL); }
#line 1602 "y.tab.c"
    break;

  case 33: /* simple: first args  */
#line 96 "./parse.y"
                                        { (yyval.tree) = firstprepend((yyvsp[-1].tree), (yyvsp[0].tree)); }
#line 1608 "y.tab.c"
    break;

  case 34: /* args: word  */
#line 98 "./parse.y"
                                        { (yyval.tree) = treecons((yyvsp[0].tree), NULL); }
#line 1614 "y.tab.c"
    break;

  case 35: /* args: redir  */
#line 99 "./parse.y"
                                        { (yyval.tree) = redirappend(NULL, (yyvsp[0].tree)); }
#line 1620 "y.tab.c"
    break;

  case 36: /* args: args word  */
#line 100 "./parse.y"
                                        { (yyval.tree) = treeconsend((yyvsp[-1].tree), (yyvsp[0].tree)); }
#line 1626 "y.tab.c"
    break;

  case 37: /* args: args redir  */
#line 101 "./parse.y"
                                        { (yyval.tree) = redirappend((yyvsp[-1].tree), (yyvsp[0].tree)); }
#line 1632 "y.tab.c"
    break;

  case 38: /* redir: DUP  */
#line 103 "./parse.y"
                                        { (yyval.tree) = (yyvsp[0].tree); }
#line 1638 "y.tab.c"
    break;

  case 39: /* redir: REDIR word  */
#line 104 "./parse.y"
                                        { (yyval.tree) = mkredir(p, (yyvsp[-1].tree), (yyvsp[0].tree)); }
#line 1644 "y.tab.c"
    break;

  case 40: /* bindings: binding  */
#line 106 "./parse.y"
                                        { (yyval.tree) = treecons((yyvsp[0].tree), NULL); }
#line 1650 "y.tab.c"
    break;

  case 41: /* bindings: bindings ';' binding  */
#line 107 "./parse.y"
                                        { (yyval.tree) = treeconsend((yyvsp[-2].tree), (yyvsp[0].tree)); }
#line 1656 "y.tab.c"
    break;

  case 42: /* bindings: bindings NL binding  */
#line 108 "./parse.y"
                                        { (yyval.tree) = treeconsend((yyvsp[-2].tree), (yyvsp[0].tree)); }
#line 1662 "y.tab.c"
    break;

  case 43: /* binding: %empty  */
#line 110 "./parse.y"
                                        { (yyval.tree) = NULL; }
#line 1668 "y.tab.c"
    break;

  case 44: /* binding: fn  */
#line 111 "./parse.y"
                                        { (yyval.tree) = (yyvsp[0].tree); }
#line 1674 "y.tab.c"
    break;

  case 45: /* binding: first assign  */
#line 112 "./parse.y"
                                        { (yyval.tree) = mk(nAssign, (yyvsp[-1].tree), (yyvsp[0].tree)); }
#line 1680 "y.tab.c"
    break;

  case 46: /* assign: caret '=' caret words  */
#line 114 "./parse.y"
                                        { (yyval.tree) = (yyvsp[0].tree); }
#line 1686 "y.tab.c"
    break;

  case 47: /* fn: FN word params '{' body '}'  */
#line 116 "./parse.y"
                                        { (yyval.tree) = fnassign((yyvsp[-4].tree), mklambda((yyvsp[-3].tree), (yyvsp[-1].tree))); }
#line 1692 "y.tab.c"
    break;

  case 48: /* fn: FN word  */
#line 117 "./parse.y"
                                        { (yyval.tree) = fnassign((yyvsp[0].tree), NULL); }
#line 1698 "y.tab.c"
    break;

  case 49: /* first: comword  */
#line 119 "./parse.y"
                                        { (yyval.tree) = (yyvsp[0].tree); }
#line 1704 "y.tab.c"
    break;

  case 50: /* first: first '^' sword  */
#line 120 "./parse.y"
                                        { (yyval.tree) = mk(nConcat, (yyvsp[-2].tree), (yyvsp[0].tree)); }
#line 1710 "y.tab.c"
    break;

  case 51: /* sword: comword  */
#line 122 "./parse.y"
                                        { (yyval.tree) = (yyvsp[0].tree); }
#line 1716 "y.tab.c"
    break;

  case 52: /* sword: keyword  */
#line 123 "./parse.y"
                                        { (yyval.tree) = mk(nWord, (yyvsp[0].str)); }
#line 1722 "y.tab.c"
    break;

  case 53: /* word: sword  */
#line 125 "./parse.y"
                                        { (yyval.tree) = (yyvsp[0].tree); }
#line 1728 "y.tab.c"
    break;

  case 54: /* word: word '^' sword  */
#line 126 "./parse.y"
                                        { (yyval.tree) = mk(nConcat, (yyvsp[-2].tree), (yyvsp[0].tree)); }
#line 1734 "y.tab.c"
    break;

  case 55: /* comword: param  */
#line 128 "./parse.y"
                                        { (yyval.tree) = (yyvsp[0].tree); }
#line 1740 "y.tab.c"
    break;

  case 56: /* comword: '(' nlwords ')'  */
#line 129 "./parse.y"
                                        { (yyval.tree) = (yyvsp[-1].tree); }
#line 1746 "y.tab.c"
    break;

  case 57: /* comword: '{' body '}'  */
#line 130 "./parse.y"
                                        { (yyval.tree) = thunkify((yyvsp[-1].tree)); }
#line 1752 "y.tab.c"
    break;

  case 58: /* comword: '@' params '{' body '}'  */
#line 131 "./parse.y"
                                        { (yyval.tree) = mklambda((yyvsp[-3].tree), (yyvsp[-1].tree)); }
#line 1758 "y.tab.c"
    break;

  case 59: /* comword: READFROM body '}'  */
#line 132 "./parse.y"
                                        { (yyval.tree) = mk(nDevfd, "%readfrom", thunkify((yyvsp[-1].tree))); }
#line 1764 "y.tab.c"
    break;

  case 60: /* comword: WRITETO body '}'  */
#line 133 "./parse.y"
                                        { (yyval.tree) = mk(nDevfd, "%writeto", thunkify((yyvsp[-1].tree))); }
#line 1770 "y.tab.c"
    break;

  case 61: /* comword: '$' sword  */
#line 134 "./parse.y"
                                        { (yyval.tree) = mk(nVar, (yyvsp[0].tree)); }
#line 1776 "y.tab.c"
    break;

  case 62: /* comword: '$' sword SUB words ')'  */
#line 135 "./parse.y"
                                        { (yyval.tree) = mk(nVarsub, (yyvsp[-3].tree), (yyvsp[-1].tree)); }
#line 1782 "y.tab.c"
    break;

  case 63: /* comword: CALL sword  */
#line 136 "./parse.y"
                                        { (yyval.tree) = mk(nCall, (yyvsp[0].tree)); }
#line 1788 "y.tab.c"
    break;

  case 64: /* comword: COUNT sword  */
#line 137 "./parse.y"
                                        { (yyval.tree) = mk(nCall, prefix("%count", treecons(mk(nVar, (yyvsp[0].tree)), NULL))); }
#line 1794 "y.tab.c"
    break;

  case 65: /* comword: FLAT sword  */
#line 138 "./parse.y"
                                        { (yyval.tree) = flatten(mk(nVar, (yyvsp[0].tree)), " "); }
#line 1800 "y.tab.c"
    break;

  case 66: /* comword: PRIM WORD  */
#line 139 "./parse.y"
                                        { (yyval.tree) = mk(nPrim, (yyvsp[0].str)); }
#line 1806 "y.tab.c"
    break;

  case 67: /* comword: '`' sword  */
#line 140 "./parse.y"
                                        { (yyval.tree) = backquote(mk(nVar, mk(nWord, "ifs")), (yyvsp[0].tree)); }
#line 1812 "y.tab.c"
    break;

  case 68: /* comword: BFLAT sword  */
#line 141 "./parse.y"
                                        { (yyval.tree) = flatten(backquote(mk(nVar, mk(nWord, "ifs")), (yyvsp[0].tree)), " "); }
#line 1818 "y.tab.c"
    break;

  case 69: /* comword: BACKBACK word sword  */
#line 142 "./parse.y"
                                        { (yyval.tree) = backquote((yyvsp[-1].tree), (yyvsp[0].tree)); }
#line 1824 "y.tab.c"
    break;

  case 70: /* comword: BBFLAT word sword  */
#line 143 "./parse.y"
                                        { (yyval.tree) = flatten(backquote((yyvsp[-1].tree), (yyvsp[0].tree)), " "); }
#line 1830 "y.tab.c"
    break;

  case 71: /* param: WORD  */
#line 145 "./parse.y"
                                        { (yyval.tree) = mk(nWord, (yyvsp[0].str)); }
#line 1836 "y.tab.c"
    break;

  case 72: /* param: QWORD  */
#line 146 "./parse.y"
                                        { (yyval.tree) = mk(nQword, (yyvsp[0].str)); }
#line 1842 "y.tab.c"
    break;

  case 73: /* params: %empty  */
#line 148 "./parse.y"
                                        { (yyval.tree) = NULL; }
#line 1848 "y.tab.c"
    break;

  case 74: /* params: params param  */
#line 149 "./parse.y"
                                        { (yyval.tree) = treeconsend((yyvsp[-1].tree), (yyvsp[0].tree)); }
#line 1854 "y.tab.c"
    break;

  case 75: /* words: %empty  */
#line 151 "./parse.y"
                                        { (yyval.tree) = NULL; }
#line 1860 "y.tab.c"
    break;

  case 76: /* words: words word  */
#line 152 "./parse.y"
                                        { (yyval.tree) = treeconsend((yyvsp[-1].tree), (yyvsp[0].tree)); }
#line 1866 "y.tab.c"
    break;

  case 77: /* nlwords: %empty  */
#line 154 "./parse.y"
                                        { (yyval.tree) = NULL; }
#line 1872 "y.tab.c"
    break;

  case 78: /* nlwords: nlwords word  */
#line 155 "./parse.y"
                                        { (yyval.tree) = treeconsend((yyvsp[-1].tree), (yyvsp[0].tree)); }
#line 1878 "y.tab.c"
    break;

  case 79: /* nlwords: nlwords NL  */
#line 156 "./parse.y"
                                        { (yyval.tree) = (yyvsp[-1].tree); }
#line 1884 "y.tab.c"
    break;

  case 84: /* binder: LOCAL  */
#line 164 "./parse.y"
                        { (yyval.kind) = nLocal; }
#line 1890 "y.tab.c"
    break;

  case 85: /* binder: LET  */
#line 165 "./parse.y"
                        { (yyval.kind) = nLet; }
#line 1896 "y.tab.c"
    break;

  case 86: /* binder: FOR  */
#line 166 "./parse.y"
                        { (yyval.kind) = nFor; }
#line 1902 "y.tab.c"
    break;

  case 87: /* binder: CLOSURE  */
#line 167 "./parse.y"
                        { (yyval.kind) = nClosure; }
#line 1908 "y.tab.c"
    break;

  case 88: /* keyword: '!'  */
#line 169 "./parse.y"
                        { (yyval.str) = "!"; }
#line 1914 "y.tab.c"
    break;

  case 89: /* keyword: '~'  */
#line 170 "./parse.y"
                        { (yyval.str) = "~"; }
#line 1920 "y.tab.c"
    break;

  case 90: /* keyword: '='  */
#line 171 "./parse.y"
                        { (yyval.str) = "="; }
#line 1926 "y.tab.c"
    break;

  case 91: /* keyword: EXTRACT  */
#line 172 "./parse.y"
                        { (yyval.str) = "~~"; }
#line 1932 "y.tab.c"
    break;

  case 92: /* keyword: LOCAL  */
#line 173 "./parse.y"
                        { (yyval.str) = "local"; }
#line 1938 "y.tab.c"
    break;

  case 93: /* keyword: LET  */
#line 174 "./parse.y"
                        { (yyval.str) = "let"; }
#line 1944 "y.tab.c"
    break;

  case 94: /* keyword: FOR  */
#line 175 "./parse.y"
                        { (yyval.str) = "for"; }
#line 1950 "y.tab.c"
    break;

  case 95: /* keyword: FN  */
#line 176 "./parse.y"
                        { (yyval.str) = "fn"; }
#line 1956 "y.tab.c"
    break;

  case 96: /* keyword: CLOSURE  */
#line 177 "./parse.y"
                        { (yyval.str) = "%closure"; }
#line 1962 "y.tab.c"
    break;

  case 97: /* keyword: MATCH  */
#line 178 "./parse.y"
                        { (yyval.str) = "match"; }
#line 1968 "y.tab.c"
    break;


#line 1972 "y.tab.c"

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
      yyerror (p, YY_("syntax error"));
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
                      yytoken, &yylval, p);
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
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, p);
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
  yyerror (p, YY_("memory exhausted"));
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
                  yytoken, &yylval, p);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, p);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

