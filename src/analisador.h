/*
 * Analisador léxico de documentos HTML (gerado pelo Flex a partir de
 * analisador.l).
 */
#ifndef ANALISADOR_H
#define ANALISADOR_H

#include <stdio.h>

/* Percorre `entrada` e escreve em `saida` as tags e os textos reconhecidos. */
void analisador_processar(FILE *entrada, FILE *saida);

#endif /* ANALISADOR_H */
