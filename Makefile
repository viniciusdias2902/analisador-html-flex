# Trabalho Prático II de Compiladores: analisador de código HTML com Flex.
#
#   make          compila o programa ./analisador
#   make teste    compila e executa os testes
#   make pacote   gera analisador-html.zip para a entrega
#   make clean    remove tudo o que foi gerado

CC  = gcc
LEX = flex

CPPFLAGS = -D_POSIX_C_SOURCE=200809L -Isrc
CFLAGS   = -std=c11 -Wall -Wextra -Wpedantic -g -O2
# O código gerado pelo Flex não é escrito por nós; por isso ele é compilado
# sem os avisos rigorosos aplicados ao restante do projeto.
CFLAGS_GERADO = -std=c11 -g -O2

PROGRAMA = analisador

FONTES        = $(wildcard src/*.c)
OBJ_PRINCIPAL = build/principal.o
OBJ_LEXICO    = build/analisador.o
OBJ_MODULOS   = $(filter-out $(OBJ_PRINCIPAL),$(FONTES:src/%.c=build/%.o)) $(OBJ_LEXICO)

FONTES_TESTE = $(wildcard tests/teste_*.c)
BIN_TESTE    = $(FONTES_TESTE:tests/%.c=build/%)

.PHONY: all teste teste-unitario teste-integracao pacote clean

all: $(PROGRAMA)

$(PROGRAMA): $(OBJ_PRINCIPAL) $(OBJ_MODULOS)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

# Analisador léxico: o Flex gera o .c a partir da especificação .l.
build/analisador.c: src/analisador.l | build
	$(LEX) -o $@ $<

$(OBJ_LEXICO): build/analisador.c
	$(CC) $(CPPFLAGS) $(CFLAGS_GERADO) -MMD -MP -c $< -o $@

build/%.o: src/%.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

# Cada tests/teste_<modulo>.c vira um executável ligado a todos os módulos.
build/teste_%: tests/teste_%.c tests/teste.h $(OBJ_MODULOS) | build
	$(CC) $(CPPFLAGS) -Itests $(CFLAGS) $(LDFLAGS) $< $(OBJ_MODULOS) -o $@

build:
	mkdir -p build

teste: teste-unitario teste-integracao

teste-unitario: $(BIN_TESTE)
	@falhas=0; \
	for teste in $(BIN_TESTE); do \
		echo "== $$teste"; \
		./$$teste || falhas=1; \
	done; \
	exit $$falhas

teste-integracao: $(PROGRAMA)
	@echo "== testes de integração"
	@sh tests/integracao/executar.sh ./$(PROGRAMA)

# Compacta a versão registrada no Git (último commit) para a entrega.
pacote:
	git archive --format=zip --prefix=analisador-html/ -o analisador-html.zip HEAD

clean:
	rm -rf build $(PROGRAMA) analisador-html.zip

-include $(wildcard build/*.d)
