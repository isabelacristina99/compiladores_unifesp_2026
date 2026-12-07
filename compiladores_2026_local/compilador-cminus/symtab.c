/****************************************************/
/* Arquivo: symtab.c                                */
/* Tabela de símbolos: hash encadeada, chave =      */
/* (nome, escopo). Cada entrada guarda nome, escopo,*/
/* tipo e as linhas em que aparece.                 */
/****************************************************/

#include "globals.h"
#include "util.h"
#include "symtab.h"

#define SIZE 211
#define SHIFT 4

static char *escopoAtual = "global";

static int hash(const char *nome, const char *escopo){
    int temp = 0;
    int i;
    for (i = 0; nome[i] != '\0'; i++)
        temp = ((temp << SHIFT) + nome[i]) % SIZE;
    for (i = 0; escopo[i] != '\0'; i++)
        temp = ((temp << SHIFT) + escopo[i]) % SIZE;
    return temp;
}

typedef struct LineListRec{
    int linha;
    struct LineListRec *next;
} *LineList;

typedef struct BucketListRec{
    char *nome;
    char *escopo;
    ExpType tipo;
    Categoria cat;
    LineList linhas;
    struct BucketListRec *next;   /* próximo do mesmo bucket */
    struct BucketListRec *ordem;  /* próximo na ordem de declaração */
} *BucketList;

static BucketList hashTable[SIZE];
static BucketList primeiro = NULL;
static BucketList ultimo = NULL;

void st_entraEscopo(char *nome){
    escopoAtual = nome;
}

void st_saiEscopo(void){
    escopoAtual = "global";
}

static BucketList procura(const char *nome, const char *escopo){
    BucketList l = hashTable[hash(nome, escopo)];
    while ((l != NULL) && (strcmp(nome, l->nome) != 0 || strcmp(escopo, l->escopo) != 0))
        l = l->next;
    return l;
}

static void acrescentaLinha(BucketList l, int linha){
    LineList novo = (LineList) malloc(sizeof(struct LineListRec));
    if (novo == NULL){
        fprintf(stderr, "Sem memória na tabela de símbolos\n");
        exit(1);
    }
    novo->linha = linha;
    novo->next = NULL;
    if (l->linhas == NULL) l->linhas = novo;
    else{
        LineList t = l->linhas;
        while (t->next != NULL) t = t->next;
        t->next = novo;
    }
}

int st_insert(char *nome, int linha, ExpType tipo, Categoria cat){
    int h;
    BucketList l;
    if (procura(nome, escopoAtual) != NULL)
        return 0;                        /* já declarado neste escopo */
    l = (BucketList) malloc(sizeof(struct BucketListRec));
    if (l == NULL)
    { fprintf(stderr, "Sem memória na tabela de símbolos\n");
        exit(1);
    }
    l->nome = nome;
    l->escopo = escopoAtual;
    l->tipo = tipo;
    l->cat = cat;
    l->linhas = NULL;
    acrescentaLinha(l, linha);
    h = hash(nome, escopoAtual);
    l->next = hashTable[h];
    hashTable[h] = l;
    l->ordem = NULL;
    if (ultimo == NULL) primeiro = l;
    else ultimo->ordem = l;
    ultimo = l;
    return 1;
}

void st_uso(char *nome, int linha){
    BucketList l = procura(nome, escopoAtual);
    if (l == NULL) l = procura(nome, "global");
    if (l != NULL) acrescentaLinha(l, linha);
}

int st_lookup(char *nome){
    return procura(nome, escopoAtual) != NULL || procura(nome, "global") != NULL;
}

ExpType st_tipo(char *nome){
    BucketList l = procura(nome, escopoAtual);
    if (l == NULL) l = procura(nome, "global");
    return (l != NULL) ? l->tipo : Void;
}

void printSymTab(FILE *listing){
    BucketList l;
    fprintf(listing,"Nome           Escopo         Tipo     Categoria  Linhas\n");
    fprintf(listing,"-------------  -------------  -------  ---------  ------------\n");
    for (l = primeiro; l != NULL; l = l->ordem){
        LineList t;
        fprintf(listing,"%-14s %-14s %-8s %-10s", l->nome, l->escopo,
                typeName(l->tipo),
                l->cat == CatFun ? "funcao" : "variavel");
        for (t = l->linhas; t != NULL; t = t->next)
            if (t->linha > 0)   /* linha 0 = função predefinida */
                fprintf(listing,"%4d ", t->linha);
        fprintf(listing,"\n");
    }
}