/* Testes da montagem da hierarquia e das estatísticas do documento. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "analise/documento.h"
#include "unity.h"

static Documento *documento = NULL;
static FILE *saida = NULL;
static char *conteudo_capturado = NULL;
static size_t tamanho_capturado = 0;

/* Cada teste recebe um documento novo; a estrutura é capturada em memória. */
void setUp(void)
{
    saida = open_memstream(&conteudo_capturado, &tamanho_capturado);
    documento = documento_criar(saida);
}

void tearDown(void)
{
    documento_destruir(documento);
    fclose(saida);
    free(conteudo_capturado);
}

static void abrir(const char *nome)
{
    Tag *tag = tag_criar(nome);

    documento_abrir_tag(documento, tag, false);
    tag_destruir(tag);
}

static void abrir_autofechada(const char *nome)
{
    Tag *tag = tag_criar(nome);

    documento_abrir_tag(documento, tag, true);
    tag_destruir(tag);
}

static void texto(const char *conteudo)
{
    documento_adicionar_texto(documento, conteudo, strlen(conteudo));
}

/* Compara tudo o que o documento imprimiu até aqui com o esperado. */
#define VERIFICAR_ESTRUTURA(esperado)                                         \
    do {                                                                      \
        fflush(saida);                                                        \
        TEST_ASSERT_EQUAL_STRING(esperado, conteudo_capturado);               \
    } while (0)

static size_t pares(void)
{
    return estatisticas_pares(documento_estatisticas(documento));
}

static size_t caracteres(void)
{
    return estatisticas_caracteres(documento_estatisticas(documento));
}

static size_t linhas(void)
{
    return estatisticas_linhas(documento_estatisticas(documento));
}

static void recua_cada_nivel_da_hierarquia(void)
{
    abrir("html");
    abrir("body");
    abrir("p");
    texto("Olá");
    documento_fechar_tag(documento, "p");
    documento_fechar_tag(documento, "body");
    documento_fechar_tag(documento, "html");

    VERIFICAR_ESTRUTURA("<html>\n"
                        "  <body>\n"
                        "    <p>\n"
                        "      Olá\n"
                        "    </p>\n"
                        "  </body>\n"
                        "</html>\n");
    TEST_ASSERT_EQUAL_INT(3, pares());
    TEST_ASSERT_EQUAL_INT(3, caracteres());
}

static void imprime_atributos_na_abertura(void)
{
    Tag *tag = tag_criar("a");

    tag_adicionar_atributo(tag, "href", "x.html");
    documento_abrir_tag(documento, tag, false);
    tag_destruir(tag);

    VERIFICAR_ESTRUTURA("<a href=\"x.html\">\n");
}

static void br_e_img_contam_como_par_e_nao_aninham(void)
{
    abrir("p");
    abrir("br");
    abrir_autofechada("img");
    texto("fim");
    documento_fechar_tag(documento, "p");

    VERIFICAR_ESTRUTURA("<p>\n  <br>\n  <img>\n  fim\n</p>\n");
    TEST_ASSERT_EQUAL_INT(3, pares());
}

static void outras_tags_vazias_nao_contam_nem_aninham(void)
{
    abrir("head");
    abrir("meta");
    abrir("link");
    documento_fechar_tag(documento, "head");

    VERIFICAR_ESTRUTURA("<head>\n  <meta>\n  <link>\n</head>\n");
    TEST_ASSERT_EQUAL_INT(1, pares());
}

static void tag_autofechada_nao_aninha(void)
{
    abrir("svg");
    abrir_autofechada("path");
    abrir_autofechada("path");
    documento_fechar_tag(documento, "svg");

    VERIFICAR_ESTRUTURA("<svg>\n  <path>\n  <path>\n</svg>\n");
    TEST_ASSERT_EQUAL_INT(1, pares());
}

static void ignora_fechamento_sem_abertura(void)
{
    abrir("p");
    documento_fechar_tag(documento, "div");
    documento_fechar_tag(documento, "p");

    VERIFICAR_ESTRUTURA("<p>\n</p>\n");
    TEST_ASSERT_EQUAL_INT(1, pares());
}

/* <ul><li>um<li>dois</ul>: os <li> não têm fechamento, logo não formam par. */
static void fecha_implicitamente_as_tags_internas(void)
{
    abrir("ul");
    abrir("li");
    texto("um");
    documento_fechar_tag(documento, "ul");
    abrir("p");

    VERIFICAR_ESTRUTURA("<ul>\n  <li>\n    um\n</ul>\n<p>\n");
    TEST_ASSERT_EQUAL_INT(1, pares());
}

static void fecha_a_ocorrencia_mais_interna_de_tags_repetidas(void)
{
    abrir("div");
    abrir("div");
    documento_fechar_tag(documento, "div");
    documento_fechar_tag(documento, "div");

    VERIFICAR_ESTRUTURA("<div>\n  <div>\n  </div>\n</div>\n");
    TEST_ASSERT_EQUAL_INT(2, pares());
}

static void nao_exibe_texto_so_de_espacos(void)
{
    abrir("p");
    texto("\n    ");
    documento_fechar_tag(documento, "p");

    VERIFICAR_ESTRUTURA("<p>\n</p>\n");
    TEST_ASSERT_EQUAL_INT(0, caracteres());
}

/* <p>Olá <b>mundo</b>!</p> é exibido como "Olá mundo!": 10 caracteres. */
static void conta_o_espaco_em_torno_de_tags_em_linha(void)
{
    abrir("p");
    texto("Olá ");
    abrir("b");
    texto("mundo");
    documento_fechar_tag(documento, "b");
    texto("!");
    documento_fechar_tag(documento, "p");

    VERIFICAR_ESTRUTURA("<p>\n  Olá\n  <b>\n    mundo\n  </b>\n  !\n</p>\n");
    TEST_ASSERT_EQUAL_INT(10, caracteres());
}

static void nao_conta_espacos_entre_blocos(void)
{
    abrir("div");
    texto("\n  a\n  ");
    abrir("p");
    texto(" b ");
    documento_fechar_tag(documento, "p");
    texto("\n  c\n");
    documento_fechar_tag(documento, "div");

    TEST_ASSERT_EQUAL_INT(3, caracteres());
}

static void quebra_de_linha_br_separa_blocos(void)
{
    abrir("p");
    texto("a ");
    abrir("br");
    texto(" b");
    documento_fechar_tag(documento, "p");

    TEST_ASSERT_EQUAL_INT(2, caracteres());
}

static void conta_as_linhas_do_codigo_fonte(void)
{
    documento_registrar_fonte(documento, "<p>\n", 4);
    documento_registrar_fonte(documento, "oi\n</p>", 7);

    TEST_ASSERT_EQUAL_INT(3, linhas());
}

static void exibe_a_declaracao_normalizada(void)
{
    const char *declaracao = "<!DOCTYPE\n   html>";

    documento_declarar(documento, declaracao, strlen(declaracao));
    abrir("html");

    VERIFICAR_ESTRUTURA("<!DOCTYPE html>\n<html>\n");
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(recua_cada_nivel_da_hierarquia);
    RUN_TEST(imprime_atributos_na_abertura);
    RUN_TEST(br_e_img_contam_como_par_e_nao_aninham);
    RUN_TEST(outras_tags_vazias_nao_contam_nem_aninham);
    RUN_TEST(tag_autofechada_nao_aninha);
    RUN_TEST(ignora_fechamento_sem_abertura);
    RUN_TEST(fecha_implicitamente_as_tags_internas);
    RUN_TEST(fecha_a_ocorrencia_mais_interna_de_tags_repetidas);
    RUN_TEST(nao_exibe_texto_so_de_espacos);
    RUN_TEST(conta_o_espaco_em_torno_de_tags_em_linha);
    RUN_TEST(nao_conta_espacos_entre_blocos);
    RUN_TEST(quebra_de_linha_br_separa_blocos);
    RUN_TEST(conta_as_linhas_do_codigo_fonte);
    RUN_TEST(exibe_a_declaracao_normalizada);
    return UNITY_END();
}
