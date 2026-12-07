/****************************************************/
/* File: cminus.l                                   */
/* Lex specification for C-                         */
/*                                                  */
/* Isabela Cristina                                 */
/* Raissa Barbosa                                   */
/****************************************************/

/* noyywrap: ao chegar ao fim do arquivo não há outro arquivo a ler,
 *           dispensando a função yywrap() e a biblioteca libfl.
 * nounput:  não usamos unput(); evita aviso com -Wall.
 * (input() é usado no comentário, por isso NÃO há noinput.) */
%option noyywrap nounput

%{
#include "globals.h"
#include "util.h"
#include "scan.h"

/* Lexema do último token devolvido ao parser (declarada em scan.h).
 * É uma cópia: yytext é sobrescrito a cada novo token lido. */
char tokenString[MAXTOKENLEN + 1];

/* Imprime o erro léxico no formato do enunciado e marca Error.
 * O lexema é descartado e a varredura continua. */
static void erroLexico(const char *lexema, int linha)
{
    fprintf(listing, "ERRO LÉXICO: %s LINHA: %d\n", lexema, linha);
    Error = TRUE;
}
%}

letra       [a-zA-Z]
digito      [0-9]
identificador   {letra}+
numero          {digito}+
    /* Sequência que mistura letras e dígitos (ex.: abc1, 1abc, a1b):
     * um único lexema inválido. */
misto       ({letra}+{digito}|{digito}+{letra})[a-zA-Z0-9]*
espaco      [ \t\r]+
    /* Caractere UTF-8 de vários bytes (ex.: "ç", "é"). */
utf8        [\xC0-\xDF][\x80-\xBF]|[\xE0-\xEF][\x80-\xBF]{2}|[\xF0-\xF7][\x80-\xBF]{3}

%%

"if"            { return IF; }
"else"          { return ELSE; }
"int"           { return INT; }
"return"        { return RETURN; }
"void"          { return VOID; }
"while"         { return WHILE; }

"<="            { return LE; }
"<"             { return LT; }
">="            { return GE; }
">"             { return GT; }
"=="            { return EQ; }
"!="            { return NE; }
"="             { return ASSIGN; }
"+"             { return PLUS; }
"-"             { return MINUS; }
"*"             { return TIMES; }
"/"             { return OVER; }

";"             { return SEMI; }
","             { return COMMA; }
"("             { return LPAREN; }
")"             { return RPAREN; }
"["             { return LBRACKET; }
"]"             { return RBRACKET; }
"{"             { return LBRACE; }
"}"             { return RBRACE; }

{misto}         { erroLexico(yytext, lineno); }
{identificador} { return ID; }
{numero}        { return NUM; }
{espaco}        { /* ignora */ }
\n              { lineno++; }

"/*"            { int c, prev = 0;
                  int linhaComentario = lineno;
                  for (;;)
                  { c = input();
                    /* conforme a versão do Flex, o fim do arquivo vem
                     * como EOF ou como 0 */
                    if (c == EOF || c == 0)
                    { erroLexico("/*", linhaComentario); break; }
                    if (c == '\n') lineno++;
                    if (prev == '*' && c == '/') break;
                    prev = c;
                  }
                }

{utf8}          { erroLexico(yytext, lineno); }
.               { erroLexico(yytext, lineno); }

%%

TokenType getToken(void)
{ static int firstTime = TRUE;
  TokenType currentToken;
  if (firstTime)
  { firstTime = FALSE;
    lineno++;
    yyin = source;
    yyout = listing;
  }
  currentToken = yylex();
  if (currentToken == ENDFILE) tokenString[0] = '\0';
  else
  { strncpy(tokenString,yytext,MAXTOKENLEN);
    tokenString[MAXTOKENLEN] = '\0';
  }
  if (TraceScan) {
    fprintf(listing,"\t%d: ",lineno);
    printToken(currentToken,tokenString);
  }
  return currentToken;
}

void consomeRestante(void)
{ while (getToken() != ENDFILE)
    ;
}