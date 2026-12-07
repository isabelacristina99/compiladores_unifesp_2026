/****************************************************/
/* File: globals.h                                  */
/* Tipos e variáveis globais do compilador C-       */
/* (baseado no GLOBALS.H do TINY, versão Bison)     */
/* Deve ser incluído antes dos outros .h            */
/*                                                  */
/* Isabela Cristina                                 */
/* Raissa Barbosa                                   */
/****************************************************/

#ifndef _GLOBALS_H_
#define _GLOBALS_H_

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

/* O Bison gera os códigos dos tokens no arquivo cminus.tab.h
 * (opção -d). Os outros arquivos acessam esses códigos incluindo
 * esse arquivo aqui.
 *
 * YYPARSER é definido no cminus.y: impede que o cminus.tab.h seja
 * incluído dentro do próprio parser, que já tem essas definições.
 */
#ifndef YYPARSER

#include "cminus.tab.h"

/* ENDFILE: código que o scanner devolve no fim do arquivo */
#define ENDFILE 0

#endif

#ifndef FALSE
#define FALSE 0
#endif

#ifndef TRUE
#define TRUE 1
#endif

/* O Bison gera seus próprios valores inteiros para os tokens */
typedef int TokenType;

extern FILE* source;  /* arquivo-fonte */
extern FILE* listing; /* saída da listagem (tela) */

extern int lineno;    /* linha atual do arquivo-fonte */

/**************************************************/
/***********   Árvore sintática         ***********/
/**************************************************/

/* Três tipos de nó: comandos, expressões e declarações.
 * (O TINY só tem StmtK e ExpK, porque não tem declarações.) */
typedef enum {StmtK, ExpK, DeclK} NodeKind;

typedef enum {IfK, WhileK, ReturnK, CompoundK} StmtKind;

/* TypeK é auxiliar: só leva o tipo de "int"/"void" até a
 * regra da declaração e não fica na árvore. */
typedef enum {OpK, ConstK, IdK, AssignK, CallK, TypeK} ExpKind;

typedef enum {VarK, FunK, ParamK} DeclKind;

/* Tipos de C-, usados na tabela de símbolos e na verificação de tipos */
typedef enum {Void, Integer, IntegerArray} ExpType;

#define MAXCHILDREN 3

typedef struct treeNode
   { struct treeNode * child[MAXCHILDREN];
     struct treeNode * sibling;
     int lineno;
     NodeKind nodekind;
     union { StmtKind stmt; ExpKind exp; DeclKind decl; } kind;
     union { TokenType op;
             int val;
             char * name; } attr;
     ExpType type; /* tipo da declaração ou da expressão */
   } TreeNode;

/**************************************************/
/***********   Flags de rastreamento    ***********/
/**************************************************/

/* TraceScan = TRUE: imprime cada token reconhecido (opção -l) */
extern int TraceScan;

/* TraceParse = TRUE: imprime a árvore sintática */
extern int TraceParse;

/* TraceAnalyze = TRUE: imprime a tabela de símbolos */
extern int TraceAnalyze;

/* TraceCode = TRUE: imprime o código intermediário */
extern int TraceCode;

/* Error = TRUE impede as próximas fases se houver erro */
extern int Error;

#endif
