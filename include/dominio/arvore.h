/*
 * Árvore que representa a estrutura de um documento HTML.
 *
 * A raiz não corresponde a nenhuma tag: seus filhos são os elementos de
 * primeiro nível do documento (normalmente a declaração DOCTYPE e <html>).
 * Cada nó é dono de seus filhos, que ficam na ordem em que aparecem no
 * documento.
 */
#ifndef ARVORE_H
#define ARVORE_H

#include <stddef.h>

#include "dominio/tag.h"

typedef enum {
    NO_RAIZ,
    NO_DECLARACAO, /* ex.: <!DOCTYPE html> */
    NO_ELEMENTO,   /* uma tag, com seus atributos */
    NO_TEXTO,      /* conteúdo textual */
} TipoDeNo;

typedef struct No {
    TipoDeNo tipo;
    Tag *tag;    /* apenas em NO_ELEMENTO */
    char *texto; /* apenas em NO_DECLARACAO e NO_TEXTO */
    struct No **filhos;
    size_t quantidade_filhos;
    size_t capacidade_filhos;
} No;

/* Cria uma árvore vazia e devolve a sua raiz. */
No *arvore_criar(void);

/* Libera o nó e todos os seus descendentes. */
void arvore_destruir(No *no);

/*
 * As funções abaixo acrescentam um filho ao final de `pai` e o devolvem.
 * A tag e os textos recebidos são copiados.
 */
No *arvore_adicionar_declaracao(No *pai, const char *texto);
No *arvore_adicionar_elemento(No *pai, const Tag *tag);
No *arvore_adicionar_texto(No *pai, const char *texto);

#endif /* ARVORE_H */
