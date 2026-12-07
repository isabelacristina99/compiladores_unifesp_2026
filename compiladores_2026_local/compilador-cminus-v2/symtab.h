/****************************************************/
/* File: symtab.h                                   */
/* Tabela de símbolos do compilador C-              */
/* (hash por nome + escopo, como no SYMTAB do TINY) */
/****************************************************/

#ifndef _SYMTAB_H_
#define _SYMTAB_H_

typedef enum { CatVar, CatFun } Categoria;

/* Muda o escopo atual para o da função "nome" */
void st_entraEscopo(char *nome);
void st_saiEscopo(void);

/* Insere uma declaração no escopo atual (nome, linha, tipo, categoria).
 * Devolve 1 se inseriu e 0 se o nome já estava declarado neste escopo. */
int st_insert(char *nome, int linha, ExpType tipo, Categoria cat);

/* Registra o uso de um nome na linha dada: procura no escopo atual
 * e, se não achar, no global. */
void st_uso(char *nome, int linha);

/* Devolve 1 se o nome está visível (escopo atual ou global), 0 se não */
int st_lookup(char *nome);

/* Tipo do nome visível no escopo atual (ou global) */
ExpType st_tipo(char *nome);

void printSymTab(FILE *listing);

#endif
