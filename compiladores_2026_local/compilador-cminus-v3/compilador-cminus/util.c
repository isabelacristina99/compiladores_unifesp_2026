/****************************************************/
/* File: util.c                                     */
/* Funções auxiliares do compilador C-              */
/* (baseado no UTIL.C do TINY)                      */
/****************************************************/

#include "globals.h"
#include "util.h"

/* Procedure printToken prints a token
 * and its lexeme to the listing file
 */
void printToken(TokenType token, const char *tokenString)
{ switch (token)
  { case IF: case ELSE: case INT: case RETURN: case VOID: case WHILE:
      fprintf(listing,"reserved word: %s\n",tokenString);
      break;
    case ASSIGN:   fprintf(listing,"=\n"); break;
    case EQ:       fprintf(listing,"==\n"); break;
    case NE:       fprintf(listing,"!=\n"); break;
    case LT:       fprintf(listing,"<\n"); break;
    case LE:       fprintf(listing,"<=\n"); break;
    case GT:       fprintf(listing,">\n"); break;
    case GE:       fprintf(listing,">=\n"); break;
    case PLUS:     fprintf(listing,"+\n"); break;
    case MINUS:    fprintf(listing,"-\n"); break;
    case TIMES:    fprintf(listing,"*\n"); break;
    case OVER:     fprintf(listing,"/\n"); break;
    case LPAREN:   fprintf(listing,"(\n"); break;
    case RPAREN:   fprintf(listing,")\n"); break;
    case LBRACKET: fprintf(listing,"[\n"); break;
    case RBRACKET: fprintf(listing,"]\n"); break;
    case LBRACE:   fprintf(listing,"{\n"); break;
    case RBRACE:   fprintf(listing,"}\n"); break;
    case SEMI:     fprintf(listing,";\n"); break;
    case COMMA:    fprintf(listing,",\n"); break;
    case ENDFILE:  fprintf(listing,"EOF\n"); break;
    case NUM:
      fprintf(listing,"NUM, val= %s\n",tokenString);
      break;
    case ID:
      fprintf(listing,"ID, name= %s\n",tokenString);
      break;
    default: /* should never happen */
      fprintf(listing,"Unknown token: %d\n",token);
  }
}

/* Function newStmtNode creates a new statement
 * node for syntax tree construction
 */
TreeNode * newStmtNode(StmtKind kind)
{ TreeNode * t = (TreeNode *) malloc(sizeof(TreeNode));
  int i;
  if (t==NULL)
    fprintf(listing,"Out of memory error at line %d\n",lineno);
  else {
    for (i=0;i<MAXCHILDREN;i++) t->child[i] = NULL;
    t->sibling = NULL;
    t->nodekind = StmtK;
    t->kind.stmt = kind;
    t->lineno = lineno;
    t->type = Void;
  }
  return t;
}

/* Function newExpNode creates a new expression
 * node for syntax tree construction
 */
TreeNode * newExpNode(ExpKind kind)
{ TreeNode * t = (TreeNode *) malloc(sizeof(TreeNode));
  int i;
  if (t==NULL)
    fprintf(listing,"Out of memory error at line %d\n",lineno);
  else {
    for (i=0;i<MAXCHILDREN;i++) t->child[i] = NULL;
    t->sibling = NULL;
    t->nodekind = ExpK;
    t->kind.exp = kind;
    t->lineno = lineno;
    t->type = Void;
  }
  return t;
}

/* Function newDeclNode creates a new declaration
 * node for syntax tree construction (não existe no TINY)
 */
TreeNode * newDeclNode(DeclKind kind)
{ TreeNode * t = (TreeNode *) malloc(sizeof(TreeNode));
  int i;
  if (t==NULL)
    fprintf(listing,"Out of memory error at line %d\n",lineno);
  else {
    for (i=0;i<MAXCHILDREN;i++) t->child[i] = NULL;
    t->sibling = NULL;
    t->nodekind = DeclK;
    t->kind.decl = kind;
    t->lineno = lineno;
    t->type = Void;
  }
  return t;
}

/* Function copyString allocates and makes a new
 * copy of an existing string
 */
char * copyString(const char * s)
{ int n;
  char * t;
  if (s==NULL) return NULL;
  n = strlen(s)+1;
  t = malloc(n);
  if (t==NULL)
    fprintf(listing,"Out of memory error at line %d\n",lineno);
  else strcpy(t,s);
  return t;
}

const char * typeName(ExpType type)
{ switch (type)
  { case Void:         return "void";
    case Integer:      return "int";
    case IntegerArray: return "int[]";
    default:           return "?";
  }
}

/* Variable indentno is used by printTree to
 * store current number of spaces to indent
 */
static int indentno = 0;

/* macros to increase/decrease indentation */
#define INDENT indentno+=2
#define UNINDENT indentno-=2

/* printSpaces indents by printing spaces */
static void printSpaces(void)
{ int i;
  for (i=0;i<indentno;i++)
    fprintf(listing," ");
}

/* procedure printTree prints a syntax tree to the
 * listing file using indentation to indicate subtrees
 */
void printTree( TreeNode * tree )
{ int i;
  INDENT;
  while (tree != NULL) {
    printSpaces();
    if (tree->nodekind==StmtK)
    { switch (tree->kind.stmt) {
        case IfK:
          fprintf(listing,"If\n");
          break;
        case WhileK:
          fprintf(listing,"While\n");
          break;
        case ReturnK:
          fprintf(listing,"Return\n");
          break;
        case CompoundK:
          fprintf(listing,"Bloco\n");
          break;
        default:
          fprintf(listing,"Unknown StmtNode kind\n");
          break;
      }
    }
    else if (tree->nodekind==ExpK)
    { switch (tree->kind.exp) {
        case OpK:
          fprintf(listing,"Op: ");
          printToken(tree->attr.op,"\0");
          break;
        case ConstK:
          fprintf(listing,"Const: %d\n",tree->attr.val);
          break;
        case IdK:
          fprintf(listing,"Id: %s\n",tree->attr.name);
          break;
        case AssignK:
          fprintf(listing,"Atribuição\n");
          break;
        case CallK:
          fprintf(listing,"Chamada: %s\n",tree->attr.name);
          break;
        default:
          fprintf(listing,"Unknown ExpNode kind\n");
          break;
      }
    }
    else if (tree->nodekind==DeclK)
    { switch (tree->kind.decl) {
        case VarK:
          fprintf(listing,"Declaração de variável: %s (%s)\n",
                  tree->attr.name, typeName(tree->type));
          break;
        case FunK:
          fprintf(listing,"Declaração de função: %s (retorna %s)\n",
                  tree->attr.name, typeName(tree->type));
          break;
        case ParamK:
          fprintf(listing,"Parâmetro: %s (%s)\n",
                  tree->attr.name, typeName(tree->type));
          break;
        default:
          fprintf(listing,"Unknown DeclNode kind\n");
          break;
      }
    }
    else fprintf(listing,"Unknown node kind\n");
    for (i=0;i<MAXCHILDREN;i++)
         printTree(tree->child[i]);
    tree = tree->sibling;
  }
  UNINDENT;
}
