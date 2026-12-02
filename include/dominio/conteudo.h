/*
 * Contagem dos caracteres do conteúdo efetivamente exibido pela página.
 *
 * O navegador não exibe os espaços usados para formatar o código-fonte:
 * sequências de espaços, tabulações e quebras de linha viram um único espaço,
 * e os espaços no início e no fim de cada bloco (parágrafo, título, item de
 * lista...) desaparecem. Este módulo reproduz essa regra acompanhando o fluxo
 * de texto do documento, trecho a trecho.
 */
#ifndef CONTEUDO_H
#define CONTEUDO_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    bool ha_texto_no_bloco; /* o bloco atual já exibiu algum caractere */
    bool espaco_pendente;   /* há um espaço aguardando o próximo caractere */
} FluxoDeConteudo;

void conteudo_iniciar(FluxoDeConteudo *fluxo);

/*
 * Acrescenta um trecho de texto ao fluxo e devolve quantos caracteres
 * exibidos ele representa.
 */
size_t conteudo_adicionar_texto(FluxoDeConteudo *fluxo, const char *texto,
                                size_t tamanho);

/* Marca o início de um novo bloco: espaços pendentes são descartados. */
void conteudo_quebrar_bloco(FluxoDeConteudo *fluxo);

#endif /* CONTEUDO_H */
