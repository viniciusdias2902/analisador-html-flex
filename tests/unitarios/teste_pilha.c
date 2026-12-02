/* Testes da pilha de tags abertas. */

#include "dominio/pilha.h"
#include "unity.h"

void setUp(void)
{
}

void tearDown(void)
{
}

static void nasce_vazia(void)
{
    Pilha *pilha = pilha_criar();

    TEST_ASSERT_TRUE(pilha_vazia(pilha));
    TEST_ASSERT_EQUAL_INT(0, pilha_tamanho(pilha));
    TEST_ASSERT_NULL(pilha_topo(pilha));
    pilha_destruir(pilha);
}

static void empilha_e_consulta_o_topo(void)
{
    Pilha *pilha = pilha_criar();

    pilha_empilhar(pilha, "html");
    pilha_empilhar(pilha, "body");
    TEST_ASSERT_FALSE(pilha_vazia(pilha));
    TEST_ASSERT_EQUAL_INT(2, pilha_tamanho(pilha));
    TEST_ASSERT_EQUAL_STRING("body", pilha_topo(pilha));
    pilha_destruir(pilha);
}

static void desempilha_na_ordem_inversa(void)
{
    Pilha *pilha = pilha_criar();

    pilha_empilhar(pilha, "html");
    pilha_empilhar(pilha, "body");
    pilha_desempilhar(pilha);
    TEST_ASSERT_EQUAL_STRING("html", pilha_topo(pilha));
    pilha_desempilhar(pilha);
    TEST_ASSERT_TRUE(pilha_vazia(pilha));
    pilha_destruir(pilha);
}

static void desempilhar_vazia_nao_faz_nada(void)
{
    Pilha *pilha = pilha_criar();

    pilha_desempilhar(pilha);
    TEST_ASSERT_EQUAL_INT(0, pilha_tamanho(pilha));
    pilha_destruir(pilha);
}

static void guarda_copia_do_nome(void)
{
    Pilha *pilha = pilha_criar();
    char nome[] = "div";

    pilha_empilhar(pilha, nome);
    nome[0] = 'x';
    TEST_ASSERT_EQUAL_STRING("div", pilha_topo(pilha));
    pilha_destruir(pilha);
}

static void informa_se_contem_um_nome(void)
{
    Pilha *pilha = pilha_criar();

    pilha_empilhar(pilha, "html");
    pilha_empilhar(pilha, "body");
    TEST_ASSERT_TRUE(pilha_contem(pilha, "html"));
    TEST_ASSERT_TRUE(pilha_contem(pilha, "body"));
    TEST_ASSERT_FALSE(pilha_contem(pilha, "p"));
    pilha_destruir(pilha);
}

static void cresce_alem_da_capacidade_inicial(void)
{
    Pilha *pilha = pilha_criar();

    for (int i = 0; i < 1000; i++) {
        pilha_empilhar(pilha, "div");
    }
    pilha_empilhar(pilha, "span");
    TEST_ASSERT_EQUAL_INT(1001, pilha_tamanho(pilha));
    TEST_ASSERT_EQUAL_STRING("span", pilha_topo(pilha));
    pilha_destruir(pilha);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(nasce_vazia);
    RUN_TEST(empilha_e_consulta_o_topo);
    RUN_TEST(desempilha_na_ordem_inversa);
    RUN_TEST(desempilhar_vazia_nao_faz_nada);
    RUN_TEST(guarda_copia_do_nome);
    RUN_TEST(informa_se_contem_um_nome);
    RUN_TEST(cresce_alem_da_capacidade_inicial);
    return UNITY_END();
}
