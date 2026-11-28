/*
 * Utilitários de memória.
 *
 * Todas as funções encerram o programa com uma mensagem de erro quando não
 * há memória disponível; assim, quem chama nunca recebe NULL.
 */
#ifndef MEMORIA_H
#define MEMORIA_H

#include <stddef.h>

void *memoria_alocar(size_t tamanho);
void *memoria_realocar(void *ponteiro, size_t tamanho);

/* Copia os `tamanho` primeiros bytes de `texto` em uma nova string. */
char *memoria_duplicar_texto(const char *texto, size_t tamanho);

#endif /* MEMORIA_H */
