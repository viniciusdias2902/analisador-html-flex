/*
 * Pilha genérica de ponteiros.
 *
 * A pilha não é dona dos itens: ela apenas guarda os ponteiros recebidos, e
 * destruí-la não libera aquilo para onde eles apontam.
 */
#ifndef PILHA_H
#define PILHA_H

#include <stdbool.h>
#include <stddef.h>

typedef struct Pilha Pilha;

Pilha *pilha_criar(void);
void pilha_destruir(Pilha *pilha);

void pilha_empilhar(Pilha *pilha, void *item);

/* Remove e devolve o topo, ou NULL se a pilha estiver vazia. */
void *pilha_desempilhar(Pilha *pilha);

/* Item no topo, ou NULL se a pilha estiver vazia. */
void *pilha_topo(const Pilha *pilha);

/*
 * Item a `profundidade` posições do topo (0 é o próprio topo), ou NULL se
 * não houver tantos itens.
 */
void *pilha_consultar(const Pilha *pilha, size_t profundidade);

size_t pilha_tamanho(const Pilha *pilha);
bool pilha_vazia(const Pilha *pilha);

#endif /* PILHA_H */
