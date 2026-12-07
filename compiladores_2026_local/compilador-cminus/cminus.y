/****************************************************/
/* File: cminus.y                                   */
/* Especificação Bison para C-                      */
/* (baseado no TINY.Y; gramática do apêndice A.2)   */
/*                                                  */
/* Isabela Cristina                                 */
/* Raissa Barbosa                                   */
/****************************************************/
%{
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
%}

%token ELSE IF INT RETURN VOID WHILE
%token ID NUM
%token PLUS MINUS TIMES OVER
%token LT LE GT GE EQ NE
%token ASSIGN SEMI COMMA LPAREN RPAREN LBRACKET RBRACKET LBRACE RBRACE

/* Else pendente: o if sem else tem precedência menor que ELSE, então
 * o parser carrega o ELSE (o else casa com o if mais próximo). */
%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%% /* Gramática de C- */

programa            : declaracao_lista
                         { savedTree = $1; }
                    ;
declaracao_lista    : declaracao_lista declaracao
                         { $$ = adicionaIrmao($1, $2); }
                    | declaracao  { $$ = $1; }
                    ;
declaracao          : var_declaracao  { $$ = $1; }
                    | fun_declaracao  { $$ = $1; }
                    ;

/* id e num: leem o lexema logo depois de o token ser carregado,
 * antes de o scanner ler o próximo token (tokenString e lineno
 * ainda são os deste token). */
id                  : ID
                         { $$ = newExpNode(IdK);
                           $$->attr.name = copyString(tokenString);
                         }
                    ;
num                 : NUM
                         { $$ = newExpNode(ConstK);
                           $$->attr.val = atoi(tokenString);
                           $$->type = Integer;
                         }
                    ;

var_declaracao      : tipo_especificador id SEMI
                         { $$ = newDeclNode(VarK);
                           $$->attr.name = $2->attr.name;
                           $$->lineno = $2->lineno;
                           $$->type = $1->type;
                         }
                    | tipo_especificador id LBRACKET num RBRACKET SEMI
                         { $$ = newDeclNode(VarK);
                           $$->attr.name = $2->attr.name;
                           $$->lineno = $2->lineno;
                           $$->type = ($1->type == Void) ? Void : IntegerArray;
                           $$->child[0] = $4; /* tamanho do vetor */
                         }
                    ;
tipo_especificador  : INT
                         { $$ = newExpNode(TypeK);
                           $$->type = Integer;
                         }
                    | VOID
                         { $$ = newExpNode(TypeK);
                           $$->type = Void;
                         }
                    ;
fun_declaracao      : tipo_especificador id LPAREN params RPAREN composto_decl
                         { $$ = newDeclNode(FunK);
                           $$->attr.name = $2->attr.name;
                           $$->lineno = $2->lineno;
                           $$->type = $1->type;      /* tipo de retorno */
                           $$->child[0] = $4;        /* parâmetros */
                           $$->child[1] = $6;        /* corpo */
                         }
                    ;
params              : param_lista  { $$ = $1; }
                    | VOID         { $$ = NULL; }
                    ;
param_lista         : param_lista COMMA param
                         { $$ = adicionaIrmao($1, $3); }
                    | param  { $$ = $1; }
                    ;
param               : tipo_especificador id
                         { $$ = newDeclNode(ParamK);
                           $$->attr.name = $2->attr.name;
                           $$->lineno = $2->lineno;
                           $$->type = $1->type;
                         }
                    | tipo_especificador id LBRACKET RBRACKET
                         { $$ = newDeclNode(ParamK);
                           $$->attr.name = $2->attr.name;
                           $$->lineno = $2->lineno;
                           $$->type = ($1->type == Void) ? Void : IntegerArray;
                         }
                    ;
composto_decl       : LBRACE local_declaracoes statement_lista RBRACE
                         { $$ = newStmtNode(CompoundK);
                           $$->child[0] = $2;   /* declarações locais */
                           $$->child[1] = $3;   /* comandos */
                         }
                    ;
local_declaracoes   : local_declaracoes var_declaracao
                         { $$ = adicionaIrmao($1, $2); }
                    | %empty  { $$ = NULL; }
                    ;
statement_lista     : statement_lista statement
                         { $$ = adicionaIrmao($1, $2); }
                    | %empty  { $$ = NULL; }
                    ;
statement           : expressao_decl  { $$ = $1; }
                    | composto_decl   { $$ = $1; }
                    | selecao_decl    { $$ = $1; }
                    | iteracao_decl   { $$ = $1; }
                    | retorno_decl    { $$ = $1; }
                    ;
expressao_decl      : expressao SEMI  { $$ = $1; }
                    | SEMI            { $$ = NULL; }
                    ;
selecao_decl        : IF LPAREN expressao RPAREN statement   %prec LOWER_THAN_ELSE
                         { $$ = newStmtNode(IfK);
                           $$->child[0] = $3;
                           $$->child[1] = $5;
                         }
                    | IF LPAREN expressao RPAREN statement ELSE statement
                         { $$ = newStmtNode(IfK);
                           $$->child[0] = $3;
                           $$->child[1] = $5;
                           $$->child[2] = $7;
                         }
                    ;
iteracao_decl       : WHILE LPAREN expressao RPAREN statement
                         { $$ = newStmtNode(WhileK);
                           $$->child[0] = $3;
                           $$->child[1] = $5;
                         }
                    ;
retorno_decl        : RETURN SEMI
                         { $$ = newStmtNode(ReturnK); }
                    | RETURN expressao SEMI
                         { $$ = newStmtNode(ReturnK);
                           $$->child[0] = $2;
                         }
                    ;
expressao           : var ASSIGN expressao
                         { $$ = newExpNode(AssignK);
                           $$->lineno = $1->lineno;
                           $$->child[0] = $1;
                           $$->child[1] = $3;
                         }
                    | simples_expressao  { $$ = $1; }
                    ;
var                 : id  { $$ = $1; }
                    | id LBRACKET expressao RBRACKET
                         { $$ = $1;
                           $$->child[0] = $3;   /* índice */
                         }
                    ;
simples_expressao   : soma_expressao relacional soma_expressao
                         { $$ = $2;
                           $$->child[0] = $1;
                           $$->child[1] = $3;
                         }
                    | soma_expressao  { $$ = $1; }
                    ;
relacional          : LE  { $$ = newExpNode(OpK); $$->attr.op = LE; }
                    | LT  { $$ = newExpNode(OpK); $$->attr.op = LT; }
                    | GT  { $$ = newExpNode(OpK); $$->attr.op = GT; }
                    | GE  { $$ = newExpNode(OpK); $$->attr.op = GE; }
                    | EQ  { $$ = newExpNode(OpK); $$->attr.op = EQ; }
                    | NE  { $$ = newExpNode(OpK); $$->attr.op = NE; }
                    ;
soma_expressao      : soma_expressao soma termo
                         { $$ = $2;
                           $$->child[0] = $1;
                           $$->child[1] = $3;
                         }
                    | termo  { $$ = $1; }
                    ;
soma                : PLUS   { $$ = newExpNode(OpK); $$->attr.op = PLUS; }
                    | MINUS  { $$ = newExpNode(OpK); $$->attr.op = MINUS; }
                    ;
termo               : termo mult fator
                         { $$ = $2;
                           $$->child[0] = $1;
                           $$->child[1] = $3;
                         }
                    | fator  { $$ = $1; }
                    ;
mult                : TIMES  { $$ = newExpNode(OpK); $$->attr.op = TIMES; }
                    | OVER   { $$ = newExpNode(OpK); $$->attr.op = OVER; }
                    ;
fator               : LPAREN expressao RPAREN  { $$ = $2; }
                    | var       { $$ = $1; }
                    | ativacao  { $$ = $1; }
                    | num       { $$ = $1; }
                    ;
ativacao            : id LPAREN args RPAREN
                         { $$ = $1;
                           $$->kind.exp = CallK;
                           $$->child[0] = $3;   /* argumentos */
                         }
                    ;
args                : arg_lista  { $$ = $1; }
                    | %empty     { $$ = NULL; }
                    ;
arg_lista           : arg_lista COMMA expressao
                         { $$ = adicionaIrmao($1, $3); }
                    | expressao  { $$ = $1; }
                    ;

%%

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
