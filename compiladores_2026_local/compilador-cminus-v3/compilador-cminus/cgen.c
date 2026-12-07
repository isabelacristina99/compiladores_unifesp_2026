/****************************************************/
/* File: cgen.c                                     */
/* Gerador de código intermediário de C-            */
/* Lineariza a árvore sintática em código de três   */
/* endereços (formato da aula 16):                  */
/*   _t1 = a + b      if a < b goto _L1             */
/*   goto _L2         _L1:                          */
/*   param x          _t2 = call f, 1               */
/*   return x         _t3 = v[_t4]                  */
/*                                                  */
/* Isabela Cristina                                 */
/* Raissa Barbosa                                   */
/****************************************************/

#include "globals.h"
#include "util.h"
#include "cgen.h"

static int tempCount = 0;   /* próxima temporária: _t1, _t2, ... */
static int labelCount = 0;  /* próximo rótulo: _L1, _L2, ... */

static void genStmt(TreeNode * t);
static char * genExp(TreeNode * t);

/* Cria o nome de uma temporária ou de um rótulo novo */
static char * novoNome(const char * prefixo, int n)
{ char buffer[20];
  sprintf(buffer,"%s%d",prefixo,n);
  return copyString(buffer);
}
static char * novoTemp(void)  { return novoNome("_t",++tempCount); }
static char * novoLabel(void) { return novoNome("_L",++labelCount); }

/* Texto de um operador */
static const char * opString(TokenType op)
{ switch (op)
  { case PLUS:  return "+";
    case MINUS: return "-";
    case TIMES: return "*";
    case OVER:  return "/";
    case LT:    return "<";
    case LE:    return "<=";
    case GT:    return ">";
    case GE:    return ">=";
    case EQ:    return "==";
    case NE:    return "!=";
    default:    return "?";
  }
}

/* Operador relacional contrário (usado no while) */
static TokenType opInverso(TokenType op)
{ switch (op)
  { case LT: return GE;
    case LE: return GT;
    case GT: return LE;
    case GE: return LT;
    case EQ: return NE;
    case NE: return EQ;
    default: return op;
  }
}

static int ehRelacional(TreeNode * t)
{ if (t->nodekind != ExpK || t->kind.exp != OpK) return FALSE;
  switch (t->attr.op)
  { case LT: case LE: case GT: case GE: case EQ: case NE: return TRUE;
    default: return FALSE;
  }
}

/* Desvio condicional: "if a op b goto rotulo".
 * Com inverte = TRUE, desvia quando a condição é FALSA. */
static void genCond(TreeNode * cond, int inverte, char * rotulo)
{ if (ehRelacional(cond))
  { char * a = genExp(cond->child[0]);
    char * b = genExp(cond->child[1]);
    TokenType op = inverte ? opInverso(cond->attr.op) : cond->attr.op;
    fprintf(listing,"    if %s %s %s goto %s\n",a,opString(op),b,rotulo);
  }
  else /* expressão qualquer: verdadeira se diferente de zero */
  { char * v = genExp(cond);
    fprintf(listing,"    if %s %s 0 goto %s\n",v,inverte ? "==" : "!=",rotulo);
  }
}

/* Endereço de v[i]: índice * 4 (int ocupa 4 bytes) */
static char * genIndice(TreeNode * indice)
{ char * i = genExp(indice);
  char * t = novoTemp();
  fprintf(listing,"    %s = %s * 4\n",t,i);
  return t;
}

/* Chamada: um "param" por argumento, da esquerda para a direita,
 * e depois "call f, n". Com resultado = TRUE, guarda o valor
 * devolvido numa temporária. */
static char * genCall(TreeNode * t, int resultado)
{ TreeNode * arg;
  int n = 0;
  char * temp = NULL;
  for (arg = t->child[0]; arg != NULL; arg = arg->sibling)
  { char * v = genExp(arg);
    fprintf(listing,"    param %s\n",v);
    n++;
  }
  if (resultado)
  { temp = novoTemp();
    fprintf(listing,"    %s = call %s, %d\n",temp,t->attr.name,n);
  }
  else
    fprintf(listing,"    call %s, %d\n",t->attr.name,n);
  return temp;
}

/* Gera o código de uma expressão e devolve onde o valor ficou
 * (uma variável, uma constante ou uma temporária) */
static char * genExp(TreeNode * t)
{ char buffer[20];
  char * a;
  char * b;
  char * temp;
  switch (t->kind.exp)
  { case ConstK:
      sprintf(buffer,"%d",t->attr.val);
      return copyString(buffer);
    case IdK:
      if (t->child[0] == NULL)           /* x */
        return t->attr.name;
      a = genIndice(t->child[0]);        /* v[i] */
      temp = novoTemp();
      fprintf(listing,"    %s = %s[%s]\n",temp,t->attr.name,a);
      return temp;
    case OpK:
      a = genExp(t->child[0]);
      b = genExp(t->child[1]);
      temp = novoTemp();
      fprintf(listing,"    %s = %s %s %s\n",temp,a,opString(t->attr.op),b);
      return temp;
    case AssignK:
      a = genExp(t->child[1]);           /* valor */
      if (t->child[0]->child[0] == NULL) /* x = valor */
        fprintf(listing,"    %s = %s\n",t->child[0]->attr.name,a);
      else                               /* v[i] = valor */
      { b = genIndice(t->child[0]->child[0]);
        fprintf(listing,"    %s[%s] = %s\n",t->child[0]->attr.name,b,a);
      }
      return a;
    case CallK:
      return genCall(t,TRUE);
    default:
      return "?";
  }
}

/* Gera o código de um comando e dos seus irmãos */
static void genStmt(TreeNode * t)
{ char * l1;
  char * l2;
  for ( ; t != NULL; t = t->sibling)
  { switch (t->nodekind)
    { case StmtK:
        switch (t->kind.stmt)
        { case IfK:
            /* if cond goto L1; senão; goto L2; L1: então; L2: */
            l1 = novoLabel();
            l2 = novoLabel();
            genCond(t->child[0],FALSE,l1);
            genStmt(t->child[2]);
            fprintf(listing,"    goto %s\n",l2);
            fprintf(listing,"%s:\n",l1);
            genStmt(t->child[1]);
            fprintf(listing,"%s:\n",l2);
            break;
          case WhileK:
            /* L1: if (cond falsa) goto L2; corpo; goto L1; L2: */
            l1 = novoLabel();
            l2 = novoLabel();
            fprintf(listing,"%s:\n",l1);
            genCond(t->child[0],TRUE,l2);
            genStmt(t->child[1]);
            fprintf(listing,"    goto %s\n",l1);
            fprintf(listing,"%s:\n",l2);
            break;
          case ReturnK:
            if (t->child[0] != NULL)
              fprintf(listing,"    return %s\n",genExp(t->child[0]));
            else
              fprintf(listing,"    return\n");
            break;
          case CompoundK:
            /* declarações locais não geram código */
            genStmt(t->child[1]);
            break;
          default:
            break;
        }
        break;
      case ExpK:
        if (t->kind.exp == CallK)
          genCall(t,FALSE);   /* chamada usada como comando */
        else
          genExp(t);          /* atribuição */
        break;
      case DeclK:
        if (t->kind.decl == FunK)   /* nome: corpo */
        { fprintf(listing,"\n%s:\n",t->attr.name);
          genStmt(t->child[1]);
        }
        /* declarações de variáveis não geram código */
        break;
      default:
        break;
    }
  }
}

/* Procedure codeGen percorre a árvore sintática e
 * imprime o código de três endereços no listing
 */
void codeGen(TreeNode * syntaxTree)
{ genStmt(syntaxTree);
}
