#include "util/pilha.h"

#include <stdlib.h>

#include "util/memoria.h"

#define CAPACIDADE_INICIAL 16

struct Pilha {
    void **itens;
    size_t tamanho;
    size_t capacidade;
};

Pilha *pilha_criar(void)
{
    Pilha *pilha = memoria_alocar(sizeof *pilha);

    pilha->capacidade = CAPACIDADE_INICIAL;
    pilha->tamanho = 0;
    pilha->itens = memoria_alocar(pilha->capacidade * sizeof *pilha->itens);
    return pilha;
}

void pilha_destruir(Pilha *pilha)
{
    if (pilha == NULL) {
        return;
    }
    free(pilha->itens);
    free(pilha);
}

void pilha_empilhar(Pilha *pilha, void *item)
{
    if (pilha->tamanho == pilha->capacidade) {
        pilha->capacidade *= 2;
        pilha->itens = memoria_realocar(
            pilha->itens, pilha->capacidade * sizeof *pilha->itens);
    }
    pilha->itens[pilha->tamanho++] = item;
}

void *pilha_desempilhar(Pilha *pilha)
{
    return pilha_vazia(pilha) ? NULL : pilha->itens[--pilha->tamanho];
}

void *pilha_topo(const Pilha *pilha)
{
    return pilha_consultar(pilha, 0);
}

void *pilha_consultar(const Pilha *pilha, size_t profundidade)
{
    if (profundidade >= pilha->tamanho) {
        return NULL;
    }
    return pilha->itens[pilha->tamanho - 1 - profundidade];
}

size_t pilha_tamanho(const Pilha *pilha)
{
    return pilha->tamanho;
}

bool pilha_vazia(const Pilha *pilha)
{
    return pilha->tamanho == 0;
}
