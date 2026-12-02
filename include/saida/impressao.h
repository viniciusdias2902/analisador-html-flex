/*
 * Impressão da estrutura do documento.
 *
 * Cada elemento ocupa uma linha, recuada de acordo com o nível em que ele
 * aparece na hierarquia (nível 0 = raiz do documento).
 */
#ifndef IMPRESSAO_H
#define IMPRESSAO_H

#include <stddef.h>
#include <stdio.h>

#include "dominio/arvore.h"
#include "dominio/estatisticas.h"
#include "dominio/tag.h"

void impressao_abertura(FILE *saida, size_t nivel, const Tag *tag);
void impressao_fechamento(FILE *saida, size_t nivel, const char *nome);
void impressao_texto(FILE *saida, size_t nivel, const char *texto);

/* Declarações como <!DOCTYPE html> ficam sempre na raiz do documento. */
void impressao_declaracao(FILE *saida, const char *declaracao);

/*
 * Desenha a árvore do documento. Os nós de primeiro nível ficam encostados
 * na margem; a partir daí, cada nó é ligado ao pai por um conector:
 *
 *   <html>
 *   ├─ <head>
 *   │  └─ <title>
 *   └─ <body>
 */
void impressao_arvore(FILE *saida, const No *raiz);

/* Resumo final, no formato apresentado pelo enunciado. */
void impressao_estatisticas(FILE *saida, const Estatisticas *estatisticas);

#endif /* IMPRESSAO_H */
