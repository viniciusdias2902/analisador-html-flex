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

static void exibe_o_texto_dentro_das_tags(void)
{
    char *saida = analisar("<p>Olá, mundo!</p>");

    VERIFICAR_TEXTO("<p>\nOlá, mundo!\n</p>\n", saida);
    free(saida);
}

static void ignora_espacos_entre_tags(void)
{
    char *saida = analisar("<ul>\n    <li>um</li>\n</ul>\n");

    VERIFICAR_TEXTO("<ul>\n<li>\num\n</li>\n</ul>\n", saida);
    free(saida);
}

static void normaliza_os_espacos_do_texto(void)
{
    char *saida = analisar("<p>\n    Um texto\n    em   duas linhas\n</p>");

    VERIFICAR_TEXTO("<p>\nUm texto em duas linhas\n</p>\n", saida);
    free(saida);
}

static void trata_sinal_de_menor_solto_como_texto(void)
{
    char *saida = analisar("<p>a < b e 1<2</p><");

    VERIFICAR_TEXTO("<p>\na < b e 1<2\n</p>\n<\n", saida);
    free(saida);
}

static void ignora_comentarios(void)
{
    char *saida = analisar("<!-- <b>oculto</b> -->\n"
                           "<p>a<!-- x - y -- z\n outra linha -->b</p>");

    VERIFICAR_TEXTO("<p>\na\nb\n</p>\n", saida);
    free(saida);
}

static void exibe_a_declaracao_doctype(void)
{
    char *saida = analisar("<!DOCTYPE html>\n<html></html>");

    VERIFICAR_TEXTO("<!DOCTYPE html>\n<html>\n</html>\n", saida);
    free(saida);
}

static void aceita_doctype_em_minusculas_e_com_espacos(void)
{
    char *saida = analisar("<!doctype\n   HTML >");

    VERIFICAR_TEXTO("<!doctype HTML >\n", saida);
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
    EXECUTAR(exibe_o_texto_dentro_das_tags);
    EXECUTAR(ignora_espacos_entre_tags);
    EXECUTAR(normaliza_os_espacos_do_texto);
    EXECUTAR(trata_sinal_de_menor_solto_como_texto);
    EXECUTAR(ignora_comentarios);
    EXECUTAR(exibe_a_declaracao_doctype);
    EXECUTAR(aceita_doctype_em_minusculas_e_com_espacos);
    return RESUMO();
}
