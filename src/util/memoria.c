#include "util/memoria.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void *verificar(void *ponteiro)
{
    if (ponteiro == NULL) {
        fputs("analisador: memória insuficiente\n", stderr);
        exit(EXIT_FAILURE);
    }
    return ponteiro;
}

void *memoria_alocar(size_t tamanho)
{
    return verificar(malloc(tamanho > 0 ? tamanho : 1));
}

void *memoria_realocar(void *ponteiro, size_t tamanho)
{
    return verificar(realloc(ponteiro, tamanho > 0 ? tamanho : 1));
}

char *memoria_duplicar_texto(const char *texto, size_t tamanho)
{
    char *copia = memoria_alocar(tamanho + 1);

    memcpy(copia, texto, tamanho);
    copia[tamanho] = '\0';
    return copia;
}
