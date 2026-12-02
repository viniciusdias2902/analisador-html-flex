/* Testes do analisador léxico gerado pelo Flex. */
#include <stdio.h>
#include <stdlib.h>

#include "lexico/analisador.h"
#include "saida/impressao.h"
#include "analise/documento.h"
#include "unity.h"

typedef struct {
    char *estrutura; /* árvore desenhada (liberar com free) */
    size_t linhas;
    size_t pares;
    size_t caracteres;
} Resultado;

void setUp(void)
{
}

void tearDown(void)
{
}

static Resultado analisar(const char *html)
{
    Resultado resultado = {NULL, 0, 0, 0};
    size_t tamanho = 0;
    FILE *entrada = tmpfile();
    FILE *saida = open_memstream(&resultado.estrutura, &tamanho);
    Documento *documento = documento_criar();
    const Estatisticas *estatisticas = documento_estatisticas(documento);

    fputs(html, entrada);
    rewind(entrada);
    analisador_processar(entrada, documento);
    impressao_arvore(saida, documento_arvore(documento));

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

    TEST_ASSERT_EQUAL_STRING("<html>\n"
                             "└─ <body>\n"
                             "   └─ <p>\n",
                             r.estrutura);
    free(r.estrutura);
}

static void normaliza_nomes_em_maiusculas(void)
{
    Resultado r = analisar("<DIV></Div >");

    TEST_ASSERT_EQUAL_STRING("<div>\n",
                             r.estrutura);
    TEST_ASSERT_EQUAL_INT(1, r.pares);
    free(r.estrutura);
}

static void reconhece_atributos_no_formato_nome_e_valor(void)
{
    Resultado r = analisar(
        "<a href=\"pagina.html\" target=_blank class = 'x y' download>");

    TEST_ASSERT_EQUAL_STRING(
        "<a href=\"pagina.html\" target=\"_blank\" class=\"x y\" download>\n",
        r.estrutura);
    free(r.estrutura);
}

static void aceita_sinal_de_maior_dentro_do_valor(void)
{
    Resultado r = analisar("<p title=\"a > b\"></p>");

    TEST_ASSERT_EQUAL_STRING("<p title=\"a > b\">\n",
                             r.estrutura);
    free(r.estrutura);
}

static void reconhece_tag_espalhada_em_varias_linhas(void)
{
    Resultado r = analisar("<img\n    src=\"foto.png\"\n    alt=\"Foto\"\n>");

    TEST_ASSERT_EQUAL_STRING("<img src=\"foto.png\" alt=\"Foto\">\n",
                             r.estrutura);
    TEST_ASSERT_EQUAL_INT(4, r.linhas);
    free(r.estrutura);
}

static void reconhece_tag_com_barra_final(void)
{
    Resultado r = analisar("<br/><br /><img src=\"a.png\"/>");

    TEST_ASSERT_EQUAL_STRING("<br>\n<br>\n<img src=\"a.png\">\n", r.estrutura);
    free(r.estrutura);
}

/* -------------------------------------------------------------- textos */

static void exibe_o_texto_dentro_da_tag(void)
{
    Resultado r = analisar("<p>Olá, mundo!</p>");

    TEST_ASSERT_EQUAL_STRING("<p>\n"
                             "└─ Olá, mundo!\n",
                             r.estrutura);
    free(r.estrutura);
}

static void ignora_espacos_entre_tags(void)
{
    Resultado r = analisar("<ul>\n    <li>um</li>\n</ul>\n");

    TEST_ASSERT_EQUAL_STRING("<ul>\n"
                             "└─ <li>\n"
                             "   └─ um\n",
                             r.estrutura);
    TEST_ASSERT_EQUAL_INT(2, r.caracteres);
    free(r.estrutura);
}

static void normaliza_os_espacos_do_texto(void)
{
    Resultado r = analisar("<p>\n    Um texto\n    em   duas linhas\n</p>");

    TEST_ASSERT_EQUAL_STRING("<p>\n"
                             "└─ Um texto em duas linhas\n",
                             r.estrutura);
    TEST_ASSERT_EQUAL_INT(23, r.caracteres);
    free(r.estrutura);
}

static void trata_sinal_de_menor_solto_como_texto(void)
{
    Resultado r = analisar("<p>a < b e 1<2</p><");

    TEST_ASSERT_EQUAL_STRING("<p>\n"
                             "└─ a < b e 1<2\n"
                             "<\n",
                             r.estrutura);
    TEST_ASSERT_EQUAL_INT(12, r.caracteres);
    free(r.estrutura);
}

/* ------------------------------------------- comentários e declarações */

static void ignora_comentarios(void)
{
    Resultado r = analisar("<!-- <b>oculto</b> -->\n"
                           "<p>a<!-- x - y -- z\n outra linha -->b</p>");

    TEST_ASSERT_EQUAL_STRING("<p>\n"
                             "├─ a\n"
                             "└─ b\n",
                             r.estrutura);
    TEST_ASSERT_EQUAL_INT(1, r.pares);
    TEST_ASSERT_EQUAL_INT(2, r.caracteres);
    TEST_ASSERT_EQUAL_INT(3, r.linhas);
    free(r.estrutura);
}

static void exibe_a_declaracao_doctype(void)
{
    Resultado r = analisar("<!DOCTYPE html>\n<html></html>");

    TEST_ASSERT_EQUAL_STRING("<!DOCTYPE html>\n"
                             "<html>\n",
                             r.estrutura);
    TEST_ASSERT_EQUAL_INT(1, r.pares);
    free(r.estrutura);
}

static void aceita_doctype_em_minusculas_e_com_espacos(void)
{
    Resultado r = analisar("<!doctype\n   HTML >");

    TEST_ASSERT_EQUAL_STRING("<!doctype HTML >\n", r.estrutura);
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

    TEST_ASSERT_EQUAL_STRING("<script>\n"
                             "<p>\n"
                             "└─ ok\n",
                             r.estrutura);
    TEST_ASSERT_EQUAL_INT(2, r.pares);
    TEST_ASSERT_EQUAL_INT(2, r.caracteres);
    TEST_ASSERT_EQUAL_INT(6, r.linhas);
    free(r.estrutura);
}

static void nao_conta_o_conteudo_de_style(void)
{
    Resultado r = analisar("<STYLE type=\"text/css\">\n"
                           "  p > a { color: red; }\n"
                           "</Style >");

    TEST_ASSERT_EQUAL_STRING("<style type=\"text/css\">\n",
                             r.estrutura);
    TEST_ASSERT_EQUAL_INT(1, r.pares);
    TEST_ASSERT_EQUAL_INT(0, r.caracteres);
    free(r.estrutura);
}

static void script_externo_seguido_de_conteudo_normal(void)
{
    Resultado r = analisar("<script src=\"a.js\"></script><b>x</b>");

    TEST_ASSERT_EQUAL_STRING("<script src=\"a.js\">\n"
                             "<b>\n"
                             "└─ x\n",
                             r.estrutura);
    TEST_ASSERT_EQUAL_INT(2, r.pares);
    TEST_ASSERT_EQUAL_INT(1, r.caracteres);
    free(r.estrutura);
}

/* -------------------------------------------------------- estatísticas */

static void conta_um_par_por_tag_fechada(void)
{
    Resultado r = analisar("<div><p>a</p><p>b</p></div>");

    TEST_ASSERT_EQUAL_INT(3, r.pares);
    free(r.estrutura);
}

static void conta_br_e_img_como_pares(void)
{
    Resultado r = analisar("<p>a<br>b<img src=\"x.png\"><br/></p>");

    TEST_ASSERT_EQUAL_INT(4, r.pares);
    free(r.estrutura);
}

static void conta_as_linhas_do_arquivo(void)
{
    Resultado com_quebra_final = analisar("<p>\na\n</p>\n");
    Resultado sem_quebra_final = analisar("<p>\na\n</p>");
    Resultado vazio = analisar("");

    TEST_ASSERT_EQUAL_INT(3, com_quebra_final.linhas);
    TEST_ASSERT_EQUAL_INT(3, sem_quebra_final.linhas);
    TEST_ASSERT_EQUAL_INT(0, vazio.linhas);
    free(com_quebra_final.estrutura);
    free(sem_quebra_final.estrutura);
    free(vazio.estrutura);
}

static void conta_apenas_os_caracteres_exibidos(void)
{
    Resultado r = analisar("<p class=\"destaque\">Olá <b>mundo</b>!</p>\n"
                           "<p>Caf&eacute; &amp; p&#227;o</p>\n");

    /* "Olá mundo!" (10) + "Café & pão" (10) */
    TEST_ASSERT_EQUAL_INT(20, r.caracteres);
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

    TEST_ASSERT_EQUAL_STRING("<!DOCTYPE html>\n"
                             "<html lang=\"pt-BR\">\n"
                             "├─ <head>\n"
                             "│  ├─ <meta charset=\"UTF-8\">\n"
                             "│  └─ <title>\n"
                             "│     └─ Exemplo\n"
                             "└─ <body>\n"
                             "   ├─ <h1>\n"
                             "   │  └─ Título\n"
                             "   ├─ <p>\n"
                             "   │  ├─ Um\n"
                             "   │  ├─ <a href=\"#\">\n"
                             "   │  │  └─ link\n"
                             "   │  ├─ .\n"
                             "   │  ├─ <br>\n"
                             "   │  └─ Fim.\n"
                             "   └─ <img src=\"foto.png\" alt=\"Foto\">\n",
                             r.estrutura);
    /* html, head, title, body, h1, p, a + br + img */
    TEST_ASSERT_EQUAL_INT(9, r.pares);
    TEST_ASSERT_EQUAL_INT(14, r.linhas);
    /* "Exemplo" (7) + "Título" (6) + "Um link." (8) + "Fim." (4) */
    TEST_ASSERT_EQUAL_INT(25, r.caracteres);
    free(r.estrutura);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(exibe_as_tags_respeitando_a_hierarquia);
    RUN_TEST(normaliza_nomes_em_maiusculas);
    RUN_TEST(reconhece_atributos_no_formato_nome_e_valor);
    RUN_TEST(aceita_sinal_de_maior_dentro_do_valor);
    RUN_TEST(reconhece_tag_espalhada_em_varias_linhas);
    RUN_TEST(reconhece_tag_com_barra_final);
    RUN_TEST(exibe_o_texto_dentro_da_tag);
    RUN_TEST(ignora_espacos_entre_tags);
    RUN_TEST(normaliza_os_espacos_do_texto);
    RUN_TEST(trata_sinal_de_menor_solto_como_texto);
    RUN_TEST(ignora_comentarios);
    RUN_TEST(exibe_a_declaracao_doctype);
    RUN_TEST(aceita_doctype_em_minusculas_e_com_espacos);
    RUN_TEST(nao_interpreta_o_conteudo_de_script);
    RUN_TEST(nao_conta_o_conteudo_de_style);
    RUN_TEST(script_externo_seguido_de_conteudo_normal);
    RUN_TEST(conta_um_par_por_tag_fechada);
    RUN_TEST(conta_br_e_img_como_pares);
    RUN_TEST(conta_as_linhas_do_arquivo);
    RUN_TEST(conta_apenas_os_caracteres_exibidos);
    RUN_TEST(analisa_um_documento_completo);
    return UNITY_END();
}
