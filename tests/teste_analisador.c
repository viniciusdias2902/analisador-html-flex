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

static void reconhece_todas_as_tags(void)
{
    char *saida = analisar("<html><body><p></p></body></html>");

    VERIFICAR_TEXTO("<html>\n<body>\n<p>\n</p>\n</body>\n</html>\n", saida);
    free(saida);
}

static void normaliza_nomes_em_maiusculas(void)
{
    char *saida = analisar("<DIV></Div >");

    VERIFICAR_TEXTO("<div>\n</div>\n", saida);
    free(saida);
}

static void reconhece_atributos_no_formato_nome_e_valor(void)
{
    char *saida = analisar(
        "<a href=\"pagina.html\" target=_blank class = 'x y' download>");

    VERIFICAR_TEXTO("<a href=\"pagina.html\" target=\"_blank\" class=\"x y\""
                    " download>\n",
                    saida);
    free(saida);
}

static void aceita_sinal_de_maior_dentro_do_valor(void)
{
    char *saida = analisar("<p title=\"a > b\"></p>");

    VERIFICAR_TEXTO("<p title=\"a > b\">\n</p>\n", saida);
    free(saida);
}

static void reconhece_tag_espalhada_em_varias_linhas(void)
{
    char *saida = analisar("<img\n    src=\"foto.png\"\n    alt=\"Foto\"\n>");

    VERIFICAR_TEXTO("<img src=\"foto.png\" alt=\"Foto\">\n", saida);
    free(saida);
}

static void reconhece_tag_com_barra_final(void)
{
    char *saida = analisar("<br/><br /><img src=\"a.png\"/>");

    VERIFICAR_TEXTO("<br>\n<br>\n<img src=\"a.png\">\n", saida);
    free(saida);
}

int main(void)
{
    EXECUTAR(reconhece_todas_as_tags);
    EXECUTAR(normaliza_nomes_em_maiusculas);
    EXECUTAR(reconhece_atributos_no_formato_nome_e_valor);
    EXECUTAR(aceita_sinal_de_maior_dentro_do_valor);
    EXECUTAR(reconhece_tag_espalhada_em_varias_linhas);
    EXECUTAR(reconhece_tag_com_barra_final);
    return RESUMO();
}
