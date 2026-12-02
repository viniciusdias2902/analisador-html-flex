/*
 * Micro framework de testes unitários.
 *
 * Cada arquivo tests/teste_<modulo>.c define funções de teste, executa cada
 * uma com EXECUTAR() e devolve RESUMO() como código de saída do main().
 */
#ifndef TESTE_H
#define TESTE_H

#include <stdio.h>
#include <string.h>

static int testes_executados = 0;
static int testes_falhos = 0;
static int falhas_do_teste_atual = 0;

#define VERIFICAR(condicao)                                                   \
    do {                                                                      \
        if (!(condicao)) {                                                    \
            falhas_do_teste_atual++;                                          \
            printf("    FALHA %s:%d: %s\n", __FILE__, __LINE__, #condicao);   \
        }                                                                     \
    } while (0)

#define VERIFICAR_INT(esperado, obtido)                                       \
    do {                                                                      \
        long esperado_ = (long)(esperado);                                    \
        long obtido_ = (long)(obtido);                                        \
        if (esperado_ != obtido_) {                                           \
            falhas_do_teste_atual++;                                          \
            printf("    FALHA %s:%d: %s: esperado %ld, obtido %ld\n",         \
                   __FILE__, __LINE__, #obtido, esperado_, obtido_);          \
        }                                                                     \
    } while (0)

#define VERIFICAR_TEXTO(esperado, obtido)                                     \
    do {                                                                      \
        const char *esperado_ = (esperado);                                   \
        const char *obtido_ = (obtido);                                       \
        int iguais_ = (esperado_ == NULL || obtido_ == NULL)                  \
                          ? esperado_ == obtido_                              \
                          : strcmp(esperado_, obtido_) == 0;                  \
        if (!iguais_) {                                                       \
            falhas_do_teste_atual++;                                          \
            printf("    FALHA %s:%d: %s:\n      esperado: [%s]\n"             \
                   "      obtido:   [%s]\n",                                  \
                   __FILE__, __LINE__, #obtido,                               \
                   esperado_ ? esperado_ : "(nulo)",                          \
                   obtido_ ? obtido_ : "(nulo)");                             \
        }                                                                     \
    } while (0)

#define EXECUTAR(teste)                                                       \
    do {                                                                      \
        falhas_do_teste_atual = 0;                                            \
        teste();                                                              \
        testes_executados++;                                                  \
        if (falhas_do_teste_atual > 0) {                                      \
            testes_falhos++;                                                  \
            printf("  [FALHOU] %s\n", #teste);                                \
        } else {                                                              \
            printf("  [ok] %s\n", #teste);                                    \
        }                                                                     \
    } while (0)

#define RESUMO()                                                              \
    (printf("  %d teste(s), %d falha(s)\n", testes_executados, testes_falhos),\
     testes_falhos == 0 ? 0 : 1)

#endif /* TESTE_H */
