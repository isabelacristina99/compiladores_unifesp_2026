/****************************************************/
/* File: analyze.c                                  */
/* Analisador semântico do compilador C-            */
/* (baseado no ANALYZE.C do TINY)                   */
/*                                                  */
/* Isabela Cristina                                 */
/* Raissa Barbosa                                   */
/****************************************************/

#include "globals.h"
#include "symtab.h"
#include "analyze.h"

/* Procedure traverse is a generic recursive
 * syntax tree traversal routine:
 * it applies preProc in preorder and postProc
 * in postorder to tree pointed to by t
 */
static void traverse( TreeNode * t,
               void (* preProc) (TreeNode *),
               void (* postProc) (TreeNode *) )
{ if (t != NULL)
  { preProc(t);
    { int i;
      for (i=0; i < MAXCHILDREN; i++)
        traverse(t->child[i],preProc,postProc);
    }
    postProc(t);
    traverse(t->sibling,preProc,postProc);
  }
}

/* nullProc is a do-nothing procedure to
 * generate preorder-only or postorder-only
 * traversals from traverse
 */
static void nullProc(TreeNode * t)
{ if (t==NULL) return;
  else return;
}

/* Mensagem no formato pedido pelo projeto */
static void semanticError(char * nome, int linha)
{ fprintf(listing,"ERRO SEMÂNTICO: %s LINHA: %d\n",nome,linha);
  Error = TRUE;
}

static TreeNode * raiz = NULL;     /* árvore inteira: lista das declarações globais */
static TreeNode * funcAtual = NULL; /* função que está sendo percorrida */
static int temReturn = FALSE;       /* a função atual tem algum "return" */

/* Procura a declaração de uma função entre as declarações globais */
static TreeNode * procuraFuncao(char * nome)
{ TreeNode * t;
  for (t = raiz; t != NULL; t = t->sibling)
    if (t->nodekind == DeclK && t->kind.decl == FunK &&
        strcmp(t->attr.name,nome) == 0)
      return t;
  return NULL;
}

/* Procedure insertNode inserts identifiers stored
 * in t into the symbol table (pré-ordem).
 * Também acusa os erros de declaração:
 *  - nome já declarado no mesmo escopo
 *  - variável ou parâmetro do tipo void
 *  - uso de nome não declarado
 *  - return que não combina com o tipo da função
 */
static void insertNode( TreeNode * t)
{ switch (t->nodekind)
  { case DeclK:
      switch (t->kind.decl)
      { case FunK:
          if (!st_insert(t->attr.name,t->lineno,t->type,CatFun))
            semanticError(t->attr.name,t->lineno);   /* já declarada */
          st_entraEscopo(t->attr.name);   /* parâmetros e locais ficam nela */
          funcAtual = t;
          temReturn = FALSE;
          break;
        case VarK:
        case ParamK:
          if (t->type == Void)
            semanticError(t->attr.name,t->lineno);   /* variável void */
          if (!st_insert(t->attr.name,t->lineno,t->type,CatVar))
            semanticError(t->attr.name,t->lineno);   /* já declarada */
          break;
        default:
          break;
      }
      break;
    case ExpK:
      switch (t->kind.exp)
      { case IdK:
        case CallK:
          if (!st_lookup(t->attr.name))
          { if (strcmp(t->attr.name,"main") == 0)
              t->type = Void;    /* main é exceção: pode ser usada antes */
            else
            { semanticError(t->attr.name,t->lineno);   /* não declarado */
              t->type = Integer; /* evita erros em cascata no typeCheck */
            }
          }
          else
          { st_uso(t->attr.name,t->lineno);
            t->type = st_tipo(t->attr.name);
            if (t->kind.exp == IdK && t->child[0] != NULL)
              t->type = Integer;   /* v[i] é um inteiro */
          }
          break;
        default:
          break;
      }
      break;
    case StmtK:
      if (t->kind.stmt == ReturnK && funcAtual != NULL)
      { /* função void não retorna valor; função int retorna */
        if (funcAtual->type == Void && t->child[0] != NULL)
          semanticError(funcAtual->attr.name,t->lineno);
        else if (funcAtual->type == Integer && t->child[0] == NULL)
          semanticError(funcAtual->attr.name,t->lineno);
        temReturn = TRUE;
      }
      break;
    default:
      break;
  }
}

/* Ao terminar uma função (pós-ordem), volta ao escopo global.
 * Uma função int sem nenhum return é erro (um "return;" sem valor
 * já foi acusado no próprio return). */
static void exitScope( TreeNode * t)
{ if (t->nodekind == DeclK && t->kind.decl == FunK)
  { if (t->type == Integer && !temReturn)
      semanticError(t->attr.name,t->lineno);
    st_saiEscopo();
    funcAtual = NULL;
  }
}

/* A última declaração do programa deve ser "void main(void)" */
static void checkMain(TreeNode * t)
{ TreeNode * main = NULL;
  TreeNode * ultima = NULL;
  for ( ; t != NULL; t = t->sibling)
  { if (t->nodekind == DeclK && t->kind.decl == FunK &&
        strcmp(t->attr.name,"main") == 0)
      main = t;
    ultima = t;
  }
  if (main == NULL)
    semanticError("main",lineno);         /* programa sem main */
  else if (main != ultima || main->type != Void || main->child[0] != NULL)
    semanticError("main",main->lineno);   /* não é a última ou não é void main(void) */
}

/* Function buildSymtab constructs the symbol
 * table by preorder traversal of the syntax tree
 */
void buildSymtab(TreeNode * syntaxTree)
{ raiz = syntaxTree;
  /* funções predefinidas de C- (apêndice A.2): linha 0 */
  st_insert("input",0,Integer,CatFun);
  st_insert("output",0,Void,CatFun);
  traverse(syntaxTree,insertNode,exitScope);
  checkMain(syntaxTree);
}

/* Erro de tipo: aponta o identificador da expressão,
 * quando ela tem um (variável ou chamada) */
static void typeError(TreeNode * t)
{ if (t->kind.exp == IdK || t->kind.exp == CallK)
    semanticError(t->attr.name,t->lineno);
  else
    semanticError("expressão",t->lineno);
}

/* Confere uma chamada: mesma quantidade de argumentos e parâmetros, e
 * cada argumento do mesmo tipo do parâmetro. Como um vetor sem índice
 * tem tipo int[], isso também garante que parâmetro vetor receba vetor
 * e que parâmetro int não receba vetor. */
static void checkCall(TreeNode * t)
{ TreeNode * f;
  TreeNode * param;
  TreeNode * arg = t->child[0];
  if (strcmp(t->attr.name,"input") == 0)        /* int input(void) */
  { if (arg != NULL) semanticError(t->attr.name,t->lineno);
    return;
  }
  if (strcmp(t->attr.name,"output") == 0)       /* void output(int x) */
  { if (arg == NULL || arg->sibling != NULL)
      semanticError(t->attr.name,t->lineno);
    else if (arg->type != Integer)
      typeError(arg);
    return;
  }
  f = procuraFuncao(t->attr.name);
  if (f == NULL) return;    /* não declarada: erro já acusado */
  param = f->child[0];
  while (param != NULL && arg != NULL)
  { if (param->type != arg->type)
    { if (arg->nodekind == ExpK && (arg->kind.exp == IdK || arg->kind.exp == CallK))
        typeError(arg);
      else
        semanticError(t->attr.name,t->lineno);
    }
    param = param->sibling;
    arg = arg->sibling;
  }
  if (param != NULL || arg != NULL)   /* sobrou parâmetro ou argumento */
    semanticError(t->attr.name,t->lineno);
}

/* Procedure checkNode performs
 * type checking at a single tree node (pós-ordem)
 */
static void checkNode(TreeNode * t)
{ switch (t->nodekind)
  { case ExpK:
      switch (t->kind.exp)
      { case OpK:
          /* operandos de + - * / e das comparações: só int */
          if (t->child[0]->type != Integer) typeError(t->child[0]);
          if (t->child[1]->type != Integer) typeError(t->child[1]);
          t->type = Integer;
          break;
        case AssignK:
          /* destino: int ou v[i]; valor: int (não void, não vetor) */
          if (t->child[0]->type != Integer) typeError(t->child[0]);
          if (t->child[1]->type != Integer) typeError(t->child[1]);
          t->type = Integer;
          break;
        case ConstK:
          t->type = Integer;
          break;
        case CallK:
          checkCall(t);
          break;
        default:
          break;
      }
      break;
    case StmtK:
      switch (t->kind.stmt)
      { case IfK:
        case WhileK:
          if (t->child[0]->type != Integer) typeError(t->child[0]);
          break;
        default:
          break;
      }
      break;
    default:
      break;
  }
}

/* Procedure typeCheck performs type checking
 * by a postorder syntax tree traversal
 */
void typeCheck(TreeNode * syntaxTree)
{ traverse(syntaxTree,nullProc,checkNode);
}
