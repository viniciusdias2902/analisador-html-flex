/*
 * Documento HTML em análise.
 *
 * O analisador léxico avisa este módulo sobre cada elemento encontrado
 * (declaração, tag de abertura, tag de fechamento, texto). O documento mantém
 * a pilha de tags abertas, imprime a estrutura hierárquica à medida que ela
 * é descoberta e acumula as estatísticas.
 */
#ifndef DOCUMENTO_H
#define DOCUMENTO_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include "dominio/estatisticas.h"
#include "dominio/tag.h"

typedef struct Documento Documento;

/* A estrutura hierárquica é escrita em `saida`. */
Documento *documento_criar(FILE *saida);
void documento_destruir(Documento *documento);

/* Informa um trecho lido do arquivo-fonte (usado para contar as linhas). */
void documento_registrar_fonte(Documento *documento, const char *trecho,
                               size_t tamanho);

/* Declaração como <!DOCTYPE html>. */
void documento_declarar(Documento *documento, const char *declaracao,
                        size_t tamanho);

/* `autofechada` indica a forma <nome ... />. */
void documento_abrir_tag(Documento *documento, const Tag *tag,
                         bool autofechada);
void documento_fechar_tag(Documento *documento, const char *nome);
void documento_adicionar_texto(Documento *documento, const char *texto,
                               size_t tamanho);

const Estatisticas *documento_estatisticas(const Documento *documento);

#endif /* DOCUMENTO_H */
