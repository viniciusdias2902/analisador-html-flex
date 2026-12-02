/* Testes do analisador léxico gerado pelo Flex. */
#include <stdlib.h>

#include "lexico/analisador.h"
#include "analise/documento.h"
#include "teste.h"

typedef struct {
    char *estrutura; /* hierarquia impressa (liberar com free) */
    size_t linhas;
    size_t pares;
    size_t caracteres;
} Resultado;

static Resultado analisar(const char *html)
{
    Resultado resultado = {NULL, 0, 0, 0};
    size_t tamanho = 0;
    FILE *entrada = tmpfile();
    FILE *saida = open_memstream(&resultado.estrutura, &tamanho);
    Documento *documento = documento_criar(saida);
    const Estatisticas *estatisticas = documento_estatisticas(documento);

    fputs(html, entrada);
    rewind(entrada);
    analisador_processar(entrada, documento);

    resultado.linhas = estatisticas_linhas(estatisticas);
    resultado.pares = estatisticas_pares(estatisticas);
    resultado.caracteres = estatisticas_caracteres(estatisticas);
    documento_destruir(documento);
    fclose(entrada);
    fclose(saida);
    return resultado;
}

/* ---------------------------------------------------------------- tags */

static void exibe_as_tags_respeitando_a_hierarquia(void)
{
    Resultado r = analisar("<html><body><p></p></body></html>");

    VERIFICAR_TEXTO("<html>\n"
                    "  <body>\n"
                    "    <p>\n"
                    "    </p>\n"
                    "  </body>\n"
                    "</html>\n",
                    r.estrutura);
    free(r.estrutura);
}

static void normaliza_nomes_em_maiusculas(void)
{
    Resultado r = analisar("<DIV></Div >");

    VERIFICAR_TEXTO("<div>\n</div>\n", r.estrutura);
    VERIFICAR_INT(1, r.pares);
    free(r.estrutura);
}

static void reconhece_atributos_no_formato_nome_e_valor(void)
{
    Resultado r = analisar(
        "<a href=\"pagina.html\" target=_blank class = 'x y' download>");

    VERIFICAR_TEXTO("<a href=\"pagina.html\" target=\"_blank\" class=\"x y\""
                    " download>\n",
                    r.estrutura);
    free(r.estrutura);
}

static void aceita_sinal_de_maior_dentro_do_valor(void)
{
    Resultado r = analisar("<p title=\"a > b\"></p>");

    VERIFICAR_TEXTO("<p title=\"a > b\">\n</p>\n", r.estrutura);
    free(r.estrutura);
}

static void reconhece_tag_espalhada_em_varias_linhas(void)
{
    Resultado r = analisar("<img\n    src=\"foto.png\"\n    alt=\"Foto\"\n>");

    VERIFICAR_TEXTO("<img src=\"foto.png\" alt=\"Foto\">\n", r.estrutura);
    VERIFICAR_INT(4, r.linhas);
    free(r.estrutura);
}

static void reconhece_tag_com_barra_final(void)
{
    Resultado r = analisar("<br/><br /><img src=\"a.png\"/>");

    VERIFICAR_TEXTO("<br>\n<br>\n<img src=\"a.png\">\n", r.estrutura);
    free(r.estrutura);
}

/* -------------------------------------------------------------- textos */

static void exibe_o_texto_dentro_da_tag(void)
{
    Resultado r = analisar("<p>Olá, mundo!</p>");

    VERIFICAR_TEXTO("<p>\n  Olá, mundo!\n</p>\n", r.estrutura);
    free(r.estrutura);
}

static void ignora_espacos_entre_tags(void)
{
    Resultado r = analisar("<ul>\n    <li>um</li>\n</ul>\n");

    VERIFICAR_TEXTO("<ul>\n  <li>\n    um\n  </li>\n</ul>\n", r.estrutura);
    VERIFICAR_INT(2, r.caracteres);
    free(r.estrutura);
}

static void normaliza_os_espacos_do_texto(void)
{
    Resultado r = analisar("<p>\n    Um texto\n    em   duas linhas\n</p>");

    VERIFICAR_TEXTO("<p>\n  Um texto em duas linhas\n</p>\n", r.estrutura);
    VERIFICAR_INT(23, r.caracteres);
    free(r.estrutura);
}

static void trata_sinal_de_menor_solto_como_texto(void)
{
    Resultado r = analisar("<p>a < b e 1<2</p><");

    VERIFICAR_TEXTO("<p>\n  a < b e 1<2\n</p>\n<\n", r.estrutura);
    VERIFICAR_INT(12, r.caracteres);
    free(r.estrutura);
}

/* ------------------------------------------- comentários e declarações */

static void ignora_comentarios(void)
{
    Resultado r = analisar("<!-- <b>oculto</b> -->\n"
                           "<p>a<!-- x - y -- z\n outra linha -->b</p>");

    VERIFICAR_TEXTO("<p>\n  a\n  b\n</p>\n", r.estrutura);
    VERIFICAR_INT(1, r.pares);
    VERIFICAR_INT(2, r.caracteres);
    VERIFICAR_INT(3, r.linhas);
    free(r.estrutura);
}

static void exibe_a_declaracao_doctype(void)
{
    Resultado r = analisar("<!DOCTYPE html>\n<html></html>");

    VERIFICAR_TEXTO("<!DOCTYPE html>\n<html>\n</html>\n", r.estrutura);
    VERIFICAR_INT(1, r.pares);
    free(r.estrutura);
}

static void aceita_doctype_em_minusculas_e_com_espacos(void)
{
    Resultado r = analisar("<!doctype\n   HTML >");

    VERIFICAR_TEXTO("<!doctype HTML >\n", r.estrutura);
    free(r.estrutura);
}

/* ------------------------------------------------------ script e style */

static void nao_interpreta_o_conteudo_de_script(void)
{
    Resultado r = analisar("<script>\n"
                           "  if (a < b && c > d) {\n"
                           "    document.write(\"<p>falso</p>\");\n"
                           "  }\n"
                           "</script>\n"
                           "<p>ok</p>\n");

    VERIFICAR_TEXTO("<script>\n</script>\n<p>\n  ok\n</p>\n", r.estrutura);
    VERIFICAR_INT(2, r.pares);
    VERIFICAR_INT(2, r.caracteres);
    VERIFICAR_INT(6, r.linhas);
    free(r.estrutura);
}

static void nao_conta_o_conteudo_de_style(void)
{
    Resultado r = analisar("<STYLE type=\"text/css\">\n"
                           "  p > a { color: red; }\n"
                           "</Style >");

    VERIFICAR_TEXTO("<style type=\"text/css\">\n</style>\n", r.estrutura);
    VERIFICAR_INT(1, r.pares);
    VERIFICAR_INT(0, r.caracteres);
    free(r.estrutura);
}

static void script_externo_seguido_de_conteudo_normal(void)
{
    Resultado r = analisar("<script src=\"a.js\"></script><b>x</b>");

    VERIFICAR_TEXTO("<script src=\"a.js\">\n</script>\n<b>\n  x\n</b>\n",
                    r.estrutura);
    VERIFICAR_INT(2, r.pares);
    VERIFICAR_INT(1, r.caracteres);
    free(r.estrutura);
}

/* -------------------------------------------------------- estatísticas */

static void conta_um_par_por_tag_fechada(void)
{
    Resultado r = analisar("<div><p>a</p><p>b</p></div>");

    VERIFICAR_INT(3, r.pares);
    free(r.estrutura);
}

static void conta_br_e_img_como_pares(void)
{
    Resultado r = analisar("<p>a<br>b<img src=\"x.png\"><br/></p>");

    VERIFICAR_INT(4, r.pares);
    free(r.estrutura);
}

static void conta_as_linhas_do_arquivo(void)
{
    Resultado com_quebra_final = analisar("<p>\na\n</p>\n");
    Resultado sem_quebra_final = analisar("<p>\na\n</p>");
    Resultado vazio = analisar("");

    VERIFICAR_INT(3, com_quebra_final.linhas);
    VERIFICAR_INT(3, sem_quebra_final.linhas);
    VERIFICAR_INT(0, vazio.linhas);
    free(com_quebra_final.estrutura);
    free(sem_quebra_final.estrutura);
    free(vazio.estrutura);
}

static void conta_apenas_os_caracteres_exibidos(void)
{
    Resultado r = analisar("<p class=\"destaque\">Olá <b>mundo</b>!</p>\n"
                           "<p>Caf&eacute; &amp; p&#227;o</p>\n");

    /* "Olá mundo!" (10) + "Café & pão" (10) */
    VERIFICAR_INT(20, r.caracteres);
    free(r.estrutura);
}

static void analisa_um_documento_completo(void)
{
    Resultado r = analisar("<!DOCTYPE html>\n"
                           "<html lang=\"pt-BR\">\n"
                           "<head>\n"
                           "    <meta charset=\"UTF-8\">\n"
                           "    <title>Exemplo</title>\n"
                           "</head>\n"
                           "<body>\n"
                           "    <!-- conteúdo principal -->\n"
                           "    <h1>Título</h1>\n"
                           "    <p>Um <a href=\"#\">link</a>.<br>\n"
                           "       Fim.</p>\n"
                           "    <img src=\"foto.png\" alt=\"Foto\">\n"
                           "</body>\n"
                           "</html>\n");

    VERIFICAR_TEXTO("<!DOCTYPE html>\n"
                    "<html lang=\"pt-BR\">\n"
                    "  <head>\n"
                    "    <meta charset=\"UTF-8\">\n"
                    "    <title>\n"
                    "      Exemplo\n"
                    "    </title>\n"
                    "  </head>\n"
                    "  <body>\n"
                    "    <h1>\n"
                    "      Título\n"
                    "    </h1>\n"
                    "    <p>\n"
                    "      Um\n"
                    "      <a href=\"#\">\n"
                    "        link\n"
                    "      </a>\n"
                    "      .\n"
                    "      <br>\n"
                    "      Fim.\n"
                    "    </p>\n"
                    "    <img src=\"foto.png\" alt=\"Foto\">\n"
                    "  </body>\n"
                    "</html>\n",
                    r.estrutura);
    /* html, head, title, body, h1, p, a + br + img */
    VERIFICAR_INT(9, r.pares);
    VERIFICAR_INT(14, r.linhas);
    /* "Exemplo" (7) + "Título" (6) + "Um link." (8) + "Fim." (4) */
    VERIFICAR_INT(25, r.caracteres);
    free(r.estrutura);
}

int main(void)
{
    EXECUTAR(exibe_as_tags_respeitando_a_hierarquia);
    EXECUTAR(normaliza_nomes_em_maiusculas);
    EXECUTAR(reconhece_atributos_no_formato_nome_e_valor);
    EXECUTAR(aceita_sinal_de_maior_dentro_do_valor);
    EXECUTAR(reconhece_tag_espalhada_em_varias_linhas);
    EXECUTAR(reconhece_tag_com_barra_final);
    EXECUTAR(exibe_o_texto_dentro_da_tag);
    EXECUTAR(ignora_espacos_entre_tags);
    EXECUTAR(normaliza_os_espacos_do_texto);
    EXECUTAR(trata_sinal_de_menor_solto_como_texto);
    EXECUTAR(ignora_comentarios);
    EXECUTAR(exibe_a_declaracao_doctype);
    EXECUTAR(aceita_doctype_em_minusculas_e_com_espacos);
    EXECUTAR(nao_interpreta_o_conteudo_de_script);
    EXECUTAR(nao_conta_o_conteudo_de_style);
    EXECUTAR(script_externo_seguido_de_conteudo_normal);
    EXECUTAR(conta_um_par_por_tag_fechada);
    EXECUTAR(conta_br_e_img_como_pares);
    EXECUTAR(conta_as_linhas_do_arquivo);
    EXECUTAR(conta_apenas_os_caracteres_exibidos);
    EXECUTAR(analisa_um_documento_completo);
    return RESUMO();
}
