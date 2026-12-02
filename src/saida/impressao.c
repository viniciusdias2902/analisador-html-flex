#include "saida/impressao.h"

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

void impressao_estatisticas(FILE *saida, const Estatisticas *estatisticas)
{
    fprintf(saida, "Quantidade de pares de tags HTML: %zu;\n",
            estatisticas_pares(estatisticas));
    fprintf(saida, "Quantidade de linhas: %zu;\n",
            estatisticas_linhas(estatisticas));
    fprintf(saida, "Quantidade de caracteres do conteúdo: %zu.\n",
            estatisticas_caracteres(estatisticas));
}
