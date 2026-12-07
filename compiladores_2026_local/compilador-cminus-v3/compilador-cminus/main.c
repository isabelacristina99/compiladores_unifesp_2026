/****************************************************/
/* File: main.c                                     */
/* Programa principal do compilador C-              */
/* (baseado no MAIN.C do TINY)                      */
/*                                                  */
/* Isabela Cristina                                 */
/* Raissa Barbosa                                   */
/****************************************************/

#include "globals.h"
#include "util.h"
#include "scan.h"
#include "parse.h"
#include "analyze.h"
#include "symtab.h"
#include "cgen.h"

/* allocate global variables */
int lineno = 0;
FILE * source;
FILE * listing;

/* allocate and set tracing flags */
int TraceScan = FALSE;    /* ligada pela opção -l */
int TraceParse = TRUE;    /* imprime a árvore sintática */
int TraceAnalyze = TRUE;  /* imprime a tabela de símbolos */
int TraceCode = TRUE;     /* imprime o código intermediário */

int Error = FALSE;

/* Uso: cminus [-l] <arquivo.cm> */
int main( int argc, char * argv[] )
{ TreeNode * syntaxTree;
  const char * arquivo = NULL;
  int i;

  for (i = 1; i < argc; i++)
  { if (strcmp(argv[i], "-l") == 0)
      TraceScan = TRUE;
    else if (argv[i][0] != '-' && arquivo == NULL)
      arquivo = argv[i];
    else
    { arquivo = NULL;   /* opção desconhecida ou 2º arquivo */
      break;
    }
  }
  if (arquivo == NULL)
  { fprintf(stderr,"uso: %s [-l] <arquivo.cm>\n",argv[0]);
    exit(1);
  }
  source = fopen(arquivo,"r");
  if (source==NULL)
  { fprintf(stderr,"Arquivo %s não encontrado\n",arquivo);
    exit(1);
  }
  listing = stdout; /* send listing to screen */

  syntaxTree = parse();
  if (TraceParse && !Error)
  { fprintf(listing,"\nÁRVORE SINTÁTICA:\n\n");
    printTree(syntaxTree);
  }
  if (!Error)
  { buildSymtab(syntaxTree);
    typeCheck(syntaxTree);
    if (TraceAnalyze)
    { fprintf(listing,"\nTABELA DE SÍMBOLOS:\n\n");
      printSymTab(listing);
    }
  }
  /* código intermediário só para programas sem nenhum erro */
  if (TraceCode && !Error)
  { fprintf(listing,"\nCÓDIGO INTERMEDIÁRIO:\n");
    codeGen(syntaxTree);
  }
  fclose(source);
  return Error ? 1 : 0;
}
