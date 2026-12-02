/*
 * Pilha com os nomes das tags abertas e ainda não fechadas.
 *
 * O tamanho da pilha é o nível de aninhamento atual do documento, e é por
 * meio dela que a hierarquia é reconstruída durante a varredura.
 */
#ifndef PILHA_H
#define PILHA_H

#include <stdbool.h>
#include <stddef.h>

typedef struct Pilha Pilha;

Pilha *pilha_criar(void);
void pilha_destruir(Pilha *pilha);

/* Empilha uma cópia de `nome`. */
void pilha_empilhar(Pilha *pilha, const char *nome);

/* Remove o topo; não faz nada se a pilha estiver vazia. */
void pilha_desempilhar(Pilha *pilha);

/* Nome no topo, ou NULL se a pilha estiver vazia. */
const char *pilha_topo(const Pilha *pilha);

size_t pilha_tamanho(const Pilha *pilha);
bool pilha_vazia(const Pilha *pilha);
bool pilha_contem(const Pilha *pilha, const char *nome);

#endif /* PILHA_H */
