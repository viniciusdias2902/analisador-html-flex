/* Testes da impressão da estrutura do documento. */
#include <stdio.h>
#include <stdlib.h>

#include "dominio/arvore.h"
#include "dominio/estatisticas.h"
#include "dominio/tag.h"
#include "saida/impressao.h"
#include "unity.h"

static char *conteudo_capturado = NULL;
static size_t tamanho_capturado = 0;

void setUp(void)
{
    conteudo_capturado = NULL;
}

void tearDown(void)
{
    free(conteudo_capturado);
}

static FILE *iniciar_captura(void)
{
    return open_memstream(&conteudo_capturado, &tamanho_capturado);
}

/* Fecha a captura e compara o que foi impresso com o esperado. */
#define VERIFICAR_CAPTURA(esperado, saida)                                    \
    do {                                                                      \
        fclose(saida);                                                        \
        TEST_ASSERT_EQUAL_STRING(esperado, conteudo_capturado);               \
    } while (0)

static void imprime_abertura_sem_atributos(void)
{
    FILE *saida = iniciar_captura();
    Tag *tag = tag_criar("p");

    impressao_abertura(saida, 0, tag);
    VERIFICAR_CAPTURA("<p>\n", saida);
    tag_destruir(tag);
}

static void recua_dois_espacos_por_nivel(void)
{
    FILE *saida = iniciar_captura();
    Tag *tag = tag_criar("p");

    impressao_abertura(saida, 3, tag);
    VERIFICAR_CAPTURA("      <p>\n", saida);
    tag_destruir(tag);
}

static void imprime_atributos_com_e_sem_valor(void)
{
    FILE *saida = iniciar_captura();
    Tag *tag = tag_criar("input");

    tag_adicionar_atributo(tag, "type", "text");
    tag_adicionar_atributo(tag, "disabled", NULL);
    tag_adicionar_atributo(tag, "value", "");
    impressao_abertura(saida, 0, tag);
    VERIFICAR_CAPTURA("<input type=\"text\" disabled value=\"\">\n", saida);
    tag_destruir(tag);
}

static void usa_aspas_simples_quando_o_valor_tem_aspas_duplas(void)
{
    FILE *saida = iniciar_captura();
    Tag *tag = tag_criar("a");

    tag_adicionar_atributo(tag, "title", "diga \"oi\"");
    impressao_abertura(saida, 0, tag);
    VERIFICAR_CAPTURA("<a title='diga \"oi\"'>\n", saida);
    tag_destruir(tag);
}

static void imprime_fechamento_recuado(void)
{
    FILE *saida = iniciar_captura();

    impressao_fechamento(saida, 1, "body");
    VERIFICAR_CAPTURA("  </body>\n", saida);
}

static void imprime_texto_recuado(void)
{
    FILE *saida = iniciar_captura();

    impressao_texto(saida, 2, "Olá, mundo!");
    VERIFICAR_CAPTURA("    Olá, mundo!\n", saida);
}

static void imprime_declaracao_na_raiz(void)
{
    FILE *saida = iniciar_captura();

    impressao_declaracao(saida, "<!DOCTYPE html>");
    VERIFICAR_CAPTURA("<!DOCTYPE html>\n", saida);
}

/* ------------------------------------------------- árvore com conectores */

static No *elemento(No *pai, const char *nome)
{
    Tag *tag = tag_criar(nome);
    No *no = arvore_adicionar_elemento(pai, tag);

    tag_destruir(tag);
    return no;
}

static void arvore_vazia_nao_imprime_nada(void)
{
    FILE *saida = iniciar_captura();
    No *raiz = arvore_criar();

    impressao_arvore(saida, raiz);
    arvore_destruir(raiz);
    VERIFICAR_CAPTURA("", saida);
}

static void nos_de_primeiro_nivel_ficam_sem_conector(void)
{
    FILE *saida = iniciar_captura();
    No *raiz = arvore_criar();

    arvore_adicionar_declaracao(raiz, "<!DOCTYPE html>");
    elemento(raiz, "html");
    impressao_arvore(saida, raiz);
    arvore_destruir(raiz);
    VERIFICAR_CAPTURA("<!DOCTYPE html>\n<html>\n", saida);
}

static void ultimo_filho_usa_conector_de_canto(void)
{
    FILE *saida = iniciar_captura();
    No *raiz = arvore_criar();
    No *lista = elemento(raiz, "ul");

    elemento(lista, "li");
    elemento(lista, "li");
    elemento(lista, "li");
    impressao_arvore(saida, raiz);
    arvore_destruir(raiz);
    VERIFICAR_CAPTURA("<ul>\n"
                      "├─ <li>\n"
                      "├─ <li>\n"
                      "└─ <li>\n",
                      saida);
}

static void guia_vertical_acompanha_ramos_ainda_abertos(void)
{
    FILE *saida = iniciar_captura();
    No *raiz = arvore_criar();
    No *html = elemento(raiz, "html");
    No *cabeca = elemento(html, "head");
    No *corpo = elemento(html, "body");

    arvore_adicionar_texto(elemento(cabeca, "title"), "Oi");
    arvore_adicionar_texto(elemento(corpo, "h1"), "Título");
    arvore_adicionar_texto(elemento(corpo, "p"), "Texto");
    impressao_arvore(saida, raiz);
    arvore_destruir(raiz);
    VERIFICAR_CAPTURA("<html>\n"
                      "├─ <head>\n"
                      "│  └─ <title>\n"
                      "│     └─ Oi\n"
                      "└─ <body>\n"
                      "   ├─ <h1>\n"
                      "   │  └─ Título\n"
                      "   └─ <p>\n"
                      "      └─ Texto\n",
                      saida);
}

static void elemento_da_arvore_exibe_seus_atributos(void)
{
    FILE *saida = iniciar_captura();
    No *raiz = arvore_criar();
    Tag *tag = tag_criar("a");

    tag_adicionar_atributo(tag, "href", "x.html");
    tag_adicionar_atributo(tag, "download", NULL);
    arvore_adicionar_texto(arvore_adicionar_elemento(raiz, tag), "baixar");
    tag_destruir(tag);
    impressao_arvore(saida, raiz);
    arvore_destruir(raiz);
    VERIFICAR_CAPTURA("<a href=\"x.html\" download>\n└─ baixar\n", saida);
}

static void imprime_as_estatisticas_no_formato_do_enunciado(void)
{
    FILE *saida = iniciar_captura();
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    estatisticas_registrar_trecho(&estatisticas, "a\nb\n", 4);
    estatisticas_registrar_par(&estatisticas);
    estatisticas_somar_caracteres(&estatisticas, 1533);
    impressao_estatisticas(saida, &estatisticas);
    VERIFICAR_CAPTURA("Quantidade de pares de tags HTML: 1;\n"
                      "Quantidade de linhas: 2;\n"
                      "Quantidade de caracteres do conteúdo: 1533.\n",
                      saida);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(imprime_abertura_sem_atributos);
    RUN_TEST(recua_dois_espacos_por_nivel);
    RUN_TEST(imprime_atributos_com_e_sem_valor);
    RUN_TEST(usa_aspas_simples_quando_o_valor_tem_aspas_duplas);
    RUN_TEST(imprime_fechamento_recuado);
    RUN_TEST(imprime_texto_recuado);
    RUN_TEST(imprime_declaracao_na_raiz);
    RUN_TEST(arvore_vazia_nao_imprime_nada);
    RUN_TEST(nos_de_primeiro_nivel_ficam_sem_conector);
    RUN_TEST(ultimo_filho_usa_conector_de_canto);
    RUN_TEST(guia_vertical_acompanha_ramos_ainda_abertos);
    RUN_TEST(elemento_da_arvore_exibe_seus_atributos);
    RUN_TEST(imprime_as_estatisticas_no_formato_do_enunciado);
    return UNITY_END();
}
