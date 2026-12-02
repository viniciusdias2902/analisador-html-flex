/*
 * Analisador léxico de documentos HTML (gerado pelo Flex a partir de
 * analisador.l).
 */
#ifndef ANALISADOR_H
#define ANALISADOR_H

#include <stdio.h>

#include "analise/documento.h"

/*
 * Percorre `entrada` até o fim, informando a `documento` cada declaração,
 * tag e texto encontrados.
 */
void analisador_processar(FILE *entrada, Documento *documento);

#endif /* ANALISADOR_H */
