/*
 * Impressão dos resultados da análise: a árvore que representa a hierarquia
 * do documento e as estatísticas.
 */
#ifndef IMPRESSAO_H
#define IMPRESSAO_H

#include <stdio.h>

#include "dominio/arvore.h"
#include "dominio/estatisticas.h"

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
