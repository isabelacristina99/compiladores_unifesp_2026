# Makefile do compilador C- (mesma ideia do makefile do TINY)
#
#   make          gera o executável cminus
#   make clean    apaga os arquivos gerados

CC     = gcc
CFLAGS = -Wall

OBJS = main.o util.o scan.o parse.o symtab.o analyze.o cgen.o

cminus: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o cminus

# Bison: -d gera cminus.tab.h (códigos dos tokens, usado pelo flex)
#        -v gera cminus.output (relatório de estados e conflitos)
cminus.tab.c cminus.tab.h: cminus.y
	bison -d -v cminus.y

# Flex: gera lex.yy.c a partir da especificação léxica
lex.yy.c: cminus.l
	flex cminus.l

# Os dois arquivos gerados são compilados com nomes iguais aos do TINY
scan.o: lex.yy.c cminus.tab.h globals.h util.h scan.h
	$(CC) $(CFLAGS) -c lex.yy.c -o scan.o

parse.o: cminus.tab.c globals.h util.h scan.h parse.h
	$(CC) $(CFLAGS) -c cminus.tab.c -o parse.o

main.o: main.c globals.h util.h scan.h parse.h analyze.h symtab.h cgen.h cminus.tab.h
util.o: util.c globals.h util.h cminus.tab.h
symtab.o: symtab.c globals.h util.h symtab.h cminus.tab.h
analyze.o: analyze.c globals.h symtab.h analyze.h cminus.tab.h
cgen.o: cgen.c globals.h util.h cgen.h cminus.tab.h

clean:
	rm -f cminus $(OBJS) cminus.tab.c cminus.tab.h cminus.output lex.yy.c
