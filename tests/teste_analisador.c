/* Testes do analisador léxico gerado pelo Flex. */
#include <stdlib.h>

#include "analisador.h"
#include "teste.h"

/* Analisa `html` e devolve tudo o que foi escrito na saída (liberar com free). */
static char *analisar(const char *html)
{
    FILE *entrada = tmpfile();
    char *resultado = NULL;
    size_t tamanho = 0;
    FILE *saida = open_memstream(&resultado, &tamanho);

    fputs(html, entrada);
    rewind(entrada);
    analisador_processar(entrada, saida);
    fclose(entrada);
    fclose(saida);
    return resultado;
}

static void reconhece_a_tag_html(void)
{
    char *saida = analisar("<html>");

    VERIFICAR_TEXTO("<html>\n", saida);
    free(saida);
}

static void ignora_o_que_nao_e_a_tag_html(void)
{
    char *saida = analisar("antes\n<html>\ndepois");

    VERIFICAR_TEXTO("<html>\n", saida);
    free(saida);
}

int main(void)
{
    EXECUTAR(reconhece_a_tag_html);
    EXECUTAR(ignora_o_que_nao_e_a_tag_html);
    return RESUMO();
}
