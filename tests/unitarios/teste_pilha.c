/* Testes da pilha genérica de ponteiros. */
#include "unity.h"
#include "util/pilha.h"

static Pilha *pilha = NULL;
static int um = 1, dois = 2, tres = 3;

void setUp(void)
{
    pilha = pilha_criar();
}

void tearDown(void)
{
    pilha_destruir(pilha);
}

static void nasce_vazia(void)
{
    TEST_ASSERT_TRUE(pilha_vazia(pilha));
    TEST_ASSERT_EQUAL_INT(0, pilha_tamanho(pilha));
    TEST_ASSERT_NULL(pilha_topo(pilha));
}

static void empilha_e_consulta_o_topo(void)
{
    pilha_empilhar(pilha, &um);
    pilha_empilhar(pilha, &dois);

    TEST_ASSERT_FALSE(pilha_vazia(pilha));
    TEST_ASSERT_EQUAL_INT(2, pilha_tamanho(pilha));
    TEST_ASSERT_EQUAL_PTR(&dois, pilha_topo(pilha));
}

static void desempilha_na_ordem_inversa(void)
{
    pilha_empilhar(pilha, &um);
    pilha_empilhar(pilha, &dois);

    TEST_ASSERT_EQUAL_PTR(&dois, pilha_desempilhar(pilha));
    TEST_ASSERT_EQUAL_PTR(&um, pilha_desempilhar(pilha));
    TEST_ASSERT_TRUE(pilha_vazia(pilha));
}

static void desempilhar_vazia_devolve_nulo(void)
{
    TEST_ASSERT_NULL(pilha_desempilhar(pilha));
    TEST_ASSERT_EQUAL_INT(0, pilha_tamanho(pilha));
}

static void consulta_itens_abaixo_do_topo(void)
{
    pilha_empilhar(pilha, &um);
    pilha_empilhar(pilha, &dois);
    pilha_empilhar(pilha, &tres);

    TEST_ASSERT_EQUAL_PTR(&tres, pilha_consultar(pilha, 0));
    TEST_ASSERT_EQUAL_PTR(&dois, pilha_consultar(pilha, 1));
    TEST_ASSERT_EQUAL_PTR(&um, pilha_consultar(pilha, 2));
    TEST_ASSERT_NULL(pilha_consultar(pilha, 3));
}

static void nao_e_dona_dos_itens(void)
{
    pilha_empilhar(pilha, &um);
    pilha_desempilhar(pilha);

    TEST_ASSERT_EQUAL_INT(1, um);
}

static void cresce_alem_da_capacidade_inicial(void)
{
    for (int i = 0; i < 1000; i++) {
        pilha_empilhar(pilha, &um);
    }
    pilha_empilhar(pilha, &dois);

    TEST_ASSERT_EQUAL_INT(1001, pilha_tamanho(pilha));
    TEST_ASSERT_EQUAL_PTR(&dois, pilha_topo(pilha));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(nasce_vazia);
    RUN_TEST(empilha_e_consulta_o_topo);
    RUN_TEST(desempilha_na_ordem_inversa);
    RUN_TEST(desempilhar_vazia_devolve_nulo);
    RUN_TEST(consulta_itens_abaixo_do_topo);
    RUN_TEST(nao_e_dona_dos_itens);
    RUN_TEST(cresce_alem_da_capacidade_inicial);
    return UNITY_END();
}
