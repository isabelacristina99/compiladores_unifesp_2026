# Compilador C-

Implementação de um compilador para a linguagem **C-** (Louden, apêndice A),
seguindo a estrutura do compilador TINY (versão Flex/Bison).

## Etapas do projeto

- [x] Análise léxica (scanner) — `cminus.l`
- [x] Análise sintática (parser) — `cminus.y`
- [x] Árvore sintática — montada pelas ações do `cminus.y`
- [x] Tabela de símbolos — `symtab.c`, preenchida pelo `analyze.c`
- [x] Análise semântica — `analyze.c`
- [x] Código intermediário (opcional) — `cgen.c`

## Estrutura do repositório

```
.
├── globals.h    # tipos globais e o nó da árvore (TreeNode)     — GLOBALS.H
├── main.c       # programa principal                            — MAIN.C
├── cminus.l     # analisador léxico (flex) + getToken()         — TINY.L
├── scan.h       # interface do scanner                          — SCAN.H
├── cminus.y     # gramática de C-, monta a árvore (bison)       — TINY.Y
├── parse.h      # interface do parser                           — PARSE.H
├── analyze.c/.h # tabela de símbolos e verificação de tipos     — ANALYZE.C
├── symtab.c/.h  # tabela de símbolos (hash por nome + escopo)   — SYMTAB.C
├── cgen.c/.h    # código intermediário (três endereços)        — CGEN.C
├── util.c/.h    # criação e impressão da árvore, printToken     — UTIL.C
├── Makefile
└── testes/      # programas C- de teste
```

## Requisitos

- `flex`, `bison` (3.0 ou mais novo), `gcc`, `make`

Instalação no Ubuntu/Debian:
```bash
sudo apt-get install flex bison gcc make
```

## Como compilar

```bash
make
```

Equivale a:
```bash
bison -d -v cminus.y     # gera cminus.tab.c, cminus.tab.h e cminus.output
flex cminus.l            # gera lex.yy.c
gcc -Wall -o cminus main.c util.c symtab.c analyze.c cgen.c cminus.tab.c lex.yy.c
```

## Como rodar

```bash
./cminus testes/gcd.cm        # imprime a árvore, a tabela e o código intermediário
./cminus -l testes/gcd.cm     # também lista cada token lido
```

## Mensagens de erro

```
ERRO LÉXICO: <lexema> LINHA: <n>
ERRO SINTÁTICO: <token> LINHA: <n>
ERRO SEMÂNTICO: <identificador> LINHA: <n>
```

Erros semânticos verificados:
- uso de variável ou função não declarada (`input` e `output` são predefinidas)
- nome declarado duas vezes no mesmo escopo
- variável ou parâmetro do tipo `void`
- operação, atribuição ou teste com valor que não é `int` (função `void`,
  vetor sem índice)
- `return` que não combina com o tipo da função (valor em função `void`,
  sem valor ou sem nenhum `return` em função `int`)
- chamada com quantidade de argumentos diferente da de parâmetros, ou
  argumento de tipo diferente do parâmetro (vetor × inteiro)
- programa sem `main`, ou `main` que não é a última declaração ou não tem
  a forma `void main(void)`

## Código intermediário

Gerado só para programas sem erros, no formato de três endereços:

```
_t1 = a + b            operação com temporária
x = _t1                cópia
_t2 = i * 4            deslocamento de vetor (int = 4 bytes)
_t3 = v[_t2]           leitura de vetor;  v[_t2] = x  escrita
if a < b goto _L1      desvio condicional
goto _L2               desvio incondicional
_L1:                   rótulo
param x                argumento de chamada
_t4 = call f, 2        chamada com 2 argumentos
return x               retorno
```

## Convenções léxicas implementadas (C-)

- Palavras-chave (minúsculas): `else if int return void while`
- Símbolos especiais: `+ - * / < <= > >= == != = ; , ( ) [ ] { }`
- `ID` = letra (letra)*
- `NUM` = dígito (dígito)*
- Comentários `/* ... */`, podem ocupar várias linhas e não podem ser aninhados
- Espaço em branco (espaços, tabulações, quebras de linha) é ignorado
- Decisão do grupo: uma sequência que mistura letras e dígitos (ex.: `abc1`,
  `1abc`) é tratada como um único lexema inválido (erro léxico)

## Autores

- Raissa Barbosa
- Isabela Cristina
