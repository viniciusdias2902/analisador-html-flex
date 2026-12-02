/* Testes da representação de tags e atributos. */
#include <stdio.h>
#include <stdlib.h>

#include "dominio/tag.h"
#include "unity.h"

void setUp(void)
{
}

void tearDown(void)
{
}

static void cria_tag_com_nome_em_minusculas(void)
{
    Tag *tag = tag_criar("DiV");

    TEST_ASSERT_EQUAL_STRING("div", tag->nome);
    TEST_ASSERT_EQUAL_INT(0, tag->quantidade_atributos);
    tag_destruir(tag);
}

static void adiciona_atributo_com_nome_e_valor(void)
{
    Tag *tag = tag_criar("a");

    tag_adicionar_atributo(tag, "HREF", "Pagina.html");
    TEST_ASSERT_EQUAL_INT(1, tag->quantidade_atributos);
    TEST_ASSERT_EQUAL_STRING("href", tag->atributos[0].nome);
    TEST_ASSERT_EQUAL_STRING("Pagina.html", tag->atributos[0].valor);
    tag_destruir(tag);
}

static void adiciona_atributo_sem_valor(void)
{
    Tag *tag = tag_criar("input");

    tag_adicionar_atributo(tag, "disabled", NULL);
    TEST_ASSERT_EQUAL_STRING("disabled", tag->atributos[0].nome);
    TEST_ASSERT_NULL(tag->atributos[0].valor);
    tag_destruir(tag);
}

static void preserva_a_ordem_de_muitos_atributos(void)
{
    Tag *tag = tag_criar("p");
    char nome[32];

    for (int i = 0; i < 40; i++) {
        snprintf(nome, sizeof nome, "data-%d", i);
        tag_adicionar_atributo(tag, nome, "x");
    }
    TEST_ASSERT_EQUAL_INT(40, tag->quantidade_atributos);
    TEST_ASSERT_EQUAL_STRING("data-0", tag->atributos[0].nome);
    TEST_ASSERT_EQUAL_STRING("data-39", tag->atributos[39].nome);
    tag_destruir(tag);
}

static void interpreta_lexema_com_aspas_duplas(void)
{
    Tag *tag = tag_criar("a");

    tag_adicionar_atributo_de_lexema(tag, "title=\"Olá, 'mundo' > tudo\"");
    TEST_ASSERT_EQUAL_STRING("title", tag->atributos[0].nome);
    TEST_ASSERT_EQUAL_STRING("Olá, 'mundo' > tudo", tag->atributos[0].valor);
    tag_destruir(tag);
}

static void interpreta_lexema_com_aspas_simples_e_espacos(void)
{
    Tag *tag = tag_criar("p");

    tag_adicionar_atributo_de_lexema(tag, "class \n=\t'a b'");
    TEST_ASSERT_EQUAL_STRING("class", tag->atributos[0].nome);
    TEST_ASSERT_EQUAL_STRING("a b", tag->atributos[0].valor);
    tag_destruir(tag);
}

static void interpreta_lexema_sem_aspas(void)
{
    Tag *tag = tag_criar("img");

    tag_adicionar_atributo_de_lexema(tag, "width=100");
    TEST_ASSERT_EQUAL_STRING("width", tag->atributos[0].nome);
    TEST_ASSERT_EQUAL_STRING("100", tag->atributos[0].valor);
    tag_destruir(tag);
}

static void interpreta_lexema_sem_valor(void)
{
    Tag *tag = tag_criar("input");

    tag_adicionar_atributo_de_lexema(tag, "REQUIRED");
    TEST_ASSERT_EQUAL_STRING("required", tag->atributos[0].nome);
    TEST_ASSERT_NULL(tag->atributos[0].valor);
    tag_destruir(tag);
}

static void interpreta_lexema_com_valor_vazio(void)
{
    Tag *tag = tag_criar("img");

    tag_adicionar_atributo_de_lexema(tag, "alt=\"\"");
    TEST_ASSERT_EQUAL_STRING("", tag->atributos[0].valor);
    tag_destruir(tag);
}

static void duplica_a_tag_com_seus_atributos(void)
{
    Tag *original = tag_criar("input");
    Tag *copia;

    tag_adicionar_atributo(original, "type", "text");
    tag_adicionar_atributo(original, "disabled", NULL);
    copia = tag_duplicar(original);
    tag_destruir(original);

    TEST_ASSERT_EQUAL_STRING("input", copia->nome);
    TEST_ASSERT_EQUAL_INT(2, copia->quantidade_atributos);
    TEST_ASSERT_EQUAL_STRING("type", copia->atributos[0].nome);
    TEST_ASSERT_EQUAL_STRING("text", copia->atributos[0].valor);
    TEST_ASSERT_EQUAL_STRING("disabled", copia->atributos[1].nome);
    TEST_ASSERT_NULL(copia->atributos[1].valor);
    tag_destruir(copia);
}

static void extrai_o_nome_de_uma_tag_de_fechamento(void)
{
    char *nome = tag_extrair_nome_de_fechamento("</DIV \n>");

    TEST_ASSERT_EQUAL_STRING("div", nome);
    free(nome);
}

static void identifica_tags_vazias(void)
{
    TEST_ASSERT_TRUE(tag_eh_vazia("br"));
    TEST_ASSERT_TRUE(tag_eh_vazia("img"));
    TEST_ASSERT_TRUE(tag_eh_vazia("meta"));
    TEST_ASSERT_TRUE(tag_eh_vazia("link"));
    TEST_ASSERT_TRUE(tag_eh_vazia("hr"));
    TEST_ASSERT_TRUE(tag_eh_vazia("input"));
    TEST_ASSERT_FALSE(tag_eh_vazia("p"));
    TEST_ASSERT_FALSE(tag_eh_vazia("b"));
}

static void apenas_br_e_img_contam_como_par_sozinhas(void)
{
    TEST_ASSERT_TRUE(tag_conta_como_par_sozinha("br"));
    TEST_ASSERT_TRUE(tag_conta_como_par_sozinha("img"));
    TEST_ASSERT_FALSE(tag_conta_como_par_sozinha("meta"));
    TEST_ASSERT_FALSE(tag_conta_como_par_sozinha("hr"));
    TEST_ASSERT_FALSE(tag_conta_como_par_sozinha("p"));
}

static void identifica_tags_em_linha(void)
{
    TEST_ASSERT_TRUE(tag_eh_em_linha("b"));
    TEST_ASSERT_TRUE(tag_eh_em_linha("a"));
    TEST_ASSERT_TRUE(tag_eh_em_linha("span"));
    TEST_ASSERT_TRUE(tag_eh_em_linha("strong"));
    TEST_ASSERT_TRUE(tag_eh_em_linha("img"));
    TEST_ASSERT_FALSE(tag_eh_em_linha("p"));
    TEST_ASSERT_FALSE(tag_eh_em_linha("div"));
    TEST_ASSERT_FALSE(tag_eh_em_linha("li"));
    TEST_ASSERT_FALSE(tag_eh_em_linha("br"));
}

static void identifica_tags_de_conteudo_bruto(void)
{
    TEST_ASSERT_TRUE(tag_tem_conteudo_bruto("script"));
    TEST_ASSERT_TRUE(tag_tem_conteudo_bruto("style"));
    TEST_ASSERT_FALSE(tag_tem_conteudo_bruto("p"));
    TEST_ASSERT_FALSE(tag_tem_conteudo_bruto("title"));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(cria_tag_com_nome_em_minusculas);
    RUN_TEST(adiciona_atributo_com_nome_e_valor);
    RUN_TEST(adiciona_atributo_sem_valor);
    RUN_TEST(preserva_a_ordem_de_muitos_atributos);
    RUN_TEST(interpreta_lexema_com_aspas_duplas);
    RUN_TEST(interpreta_lexema_com_aspas_simples_e_espacos);
    RUN_TEST(interpreta_lexema_sem_aspas);
    RUN_TEST(interpreta_lexema_sem_valor);
    RUN_TEST(interpreta_lexema_com_valor_vazio);
    RUN_TEST(duplica_a_tag_com_seus_atributos);
    RUN_TEST(extrai_o_nome_de_uma_tag_de_fechamento);
    RUN_TEST(identifica_tags_vazias);
    RUN_TEST(apenas_br_e_img_contam_como_par_sozinhas);
    RUN_TEST(identifica_tags_em_linha);
    RUN_TEST(identifica_tags_de_conteudo_bruto);
    return UNITY_END();
}
