#include "saida/impressao.h"

#include <stdbool.h>
#include <string.h>

#define ESPACOS_POR_NIVEL 2

static void imprimir_recuo(FILE *saida, size_t nivel)
{
    fprintf(saida, "%*s", (int)(nivel * ESPACOS_POR_NIVEL), "");
}

static void imprimir_atributo(FILE *saida, const Atributo *atributo)
{
    char aspas;

    fprintf(saida, " %s", atributo->nome);
    if (atributo->valor == NULL) {
        return;
    }
    aspas = strchr(atributo->valor, '"') != NULL ? '\'' : '"';
    fprintf(saida, "=%c%s%c", aspas, atributo->valor, aspas);
}

void impressao_abertura(FILE *saida, size_t nivel, const Tag *tag)
{
    imprimir_recuo(saida, nivel);
    fprintf(saida, "<%s", tag->nome);
    for (size_t i = 0; i < tag->quantidade_atributos; i++) {
        imprimir_atributo(saida, &tag->atributos[i]);
    }
    fputs(">\n", saida);
}

void impressao_fechamento(FILE *saida, size_t nivel, const char *nome)
{
    imprimir_recuo(saida, nivel);
    fprintf(saida, "</%s>\n", nome);
}

void impressao_texto(FILE *saida, size_t nivel, const char *texto)
{
    imprimir_recuo(saida, nivel);
    fprintf(saida, "%s\n", texto);
}

void impressao_declaracao(FILE *saida, const char *declaracao)
{
    fprintf(saida, "%s\n", declaracao);
}

/*
 * Caminho da raiz até o pai do nó que está sendo impresso. Cada elo informa
 * se aquele ancestral era o último filho: se não era, o ramo dele continua
 * abaixo e precisa de uma guia vertical.
 */
typedef struct Trilha {
    const struct Trilha *anterior;
    bool era_o_ultimo;
} Trilha;

static void imprimir_guias(FILE *saida, const Trilha *trilha)
{
    if (trilha == NULL) {
        return;
    }
    imprimir_guias(saida, trilha->anterior);
    fputs(trilha->era_o_ultimo ? "   " : "│  ", saida);
}

static void imprimir_rotulo(FILE *saida, const No *no)
{
    if (no->tipo == NO_ELEMENTO) {
        fprintf(saida, "<%s", no->tag->nome);
        for (size_t i = 0; i < no->tag->quantidade_atributos; i++) {
            imprimir_atributo(saida, &no->tag->atributos[i]);
        }
        fputs(">\n", saida);
    } else {
        fprintf(saida, "%s\n", no->texto);
    }
}

/* `trilha` é NULL para os filhos de um nó de primeiro nível. */
static void imprimir_ramo(FILE *saida, const No *no, const Trilha *trilha,
                          bool eh_o_ultimo)
{
    Trilha aqui = {trilha, eh_o_ultimo};

    imprimir_guias(saida, trilha);
    fputs(eh_o_ultimo ? "└─ " : "├─ ", saida);
    imprimir_rotulo(saida, no);
    for (size_t i = 0; i < no->quantidade_filhos; i++) {
        imprimir_ramo(saida, no->filhos[i], &aqui,
                      i + 1 == no->quantidade_filhos);
    }
}

void impressao_arvore(FILE *saida, const No *raiz)
{
    for (size_t i = 0; i < raiz->quantidade_filhos; i++) {
        const No *topo = raiz->filhos[i];

        imprimir_rotulo(saida, topo);
        for (size_t j = 0; j < topo->quantidade_filhos; j++) {
            imprimir_ramo(saida, topo->filhos[j], NULL,
                          j + 1 == topo->quantidade_filhos);
        }
    }
}

void impressao_estatisticas(FILE *saida, const Estatisticas *estatisticas)
{
    fprintf(saida, "Quantidade de pares de tags HTML: %zu;\n",
            estatisticas_pares(estatisticas));
    fprintf(saida, "Quantidade de linhas: %zu;\n",
            estatisticas_linhas(estatisticas));
    fprintf(saida, "Quantidade de caracteres do conteúdo: %zu.\n",
            estatisticas_caracteres(estatisticas));
}
