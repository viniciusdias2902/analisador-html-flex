#include "dominio/pilha.h"

#include <stdlib.h>
#include <string.h>

#include "util/memoria.h"

#define CAPACIDADE_INICIAL 16

struct Pilha {
    char **nomes;
    size_t tamanho;
    size_t capacidade;
};

Pilha *pilha_criar(void)
{
    Pilha *pilha = memoria_alocar(sizeof *pilha);

    pilha->capacidade = CAPACIDADE_INICIAL;
    pilha->tamanho = 0;
    pilha->nomes = memoria_alocar(pilha->capacidade * sizeof *pilha->nomes);
    return pilha;
}

void pilha_destruir(Pilha *pilha)
{
    if (pilha == NULL) {
        return;
    }
    while (!pilha_vazia(pilha)) {
        pilha_desempilhar(pilha);
    }
    free(pilha->nomes);
    free(pilha);
}

void pilha_empilhar(Pilha *pilha, const char *nome)
{
    if (pilha->tamanho == pilha->capacidade) {
        pilha->capacidade *= 2;
        pilha->nomes = memoria_realocar(
            pilha->nomes, pilha->capacidade * sizeof *pilha->nomes);
    }
    pilha->nomes[pilha->tamanho++] = memoria_duplicar_texto(nome, strlen(nome));
}

void pilha_desempilhar(Pilha *pilha)
{
    if (pilha_vazia(pilha)) {
        return;
    }
    free(pilha->nomes[--pilha->tamanho]);
}

const char *pilha_topo(const Pilha *pilha)
{
    return pilha_vazia(pilha) ? NULL : pilha->nomes[pilha->tamanho - 1];
}

size_t pilha_tamanho(const Pilha *pilha)
{
    return pilha->tamanho;
}

bool pilha_vazia(const Pilha *pilha)
{
    return pilha->tamanho == 0;
}

bool pilha_contem(const Pilha *pilha, const char *nome)
{
    for (size_t i = 0; i < pilha->tamanho; i++) {
        if (strcmp(pilha->nomes[i], nome) == 0) {
            return true;
        }
    }
    return false;
}
