/****************************************************/
/* File: util.h                                     */
/* Funções auxiliares do compilador C-              */
/* (baseado no UTIL.H do TINY)                      */
/****************************************************/

#ifndef _UTIL_H_
#define _UTIL_H_

/* Imprime um token e seu lexema no listing */
void printToken(TokenType token, const char *tokenString);

/* Criam nós da árvore sintática */
TreeNode * newStmtNode(StmtKind kind);
TreeNode * newExpNode(ExpKind kind);
TreeNode * newDeclNode(DeclKind kind);

/* Copia uma string para memória nova */
char * copyString(const char *s);

/* Imprime a árvore sintática, com indentação para os filhos */
void printTree(TreeNode * tree);

/* Nome de um tipo de C- ("int", "void" ou "int[]") */
const char * typeName(ExpType type);

#endif
