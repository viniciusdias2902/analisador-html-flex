/* Testes dos contadores de estatísticas do documento. */
#include <string.h>

#include "dominio/estatisticas.h"
#include "unity.h"

void setUp(void)
{
}

void tearDown(void)
{
}

static void registrar(Estatisticas *estatisticas, const char *trecho)
{
    estatisticas_registrar_trecho(estatisticas, trecho, strlen(trecho));
}

static void comeca_zerada(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    TEST_ASSERT_EQUAL_INT(0, estatisticas_linhas(&estatisticas));
    TEST_ASSERT_EQUAL_INT(0, estatisticas_pares(&estatisticas));
    TEST_ASSERT_EQUAL_INT(0, estatisticas_caracteres(&estatisticas));
}

static void conta_linhas_terminadas_por_quebra(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    registrar(&estatisticas, "um\ndois\ntres\n");
    TEST_ASSERT_EQUAL_INT(3, estatisticas_linhas(&estatisticas));
}

static void conta_ultima_linha_sem_quebra(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    registrar(&estatisticas, "um\ndois");
    TEST_ASSERT_EQUAL_INT(2, estatisticas_linhas(&estatisticas));
}

static void conta_linhas_em_branco(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    registrar(&estatisticas, "um\n\n\ndois\n");
    TEST_ASSERT_EQUAL_INT(4, estatisticas_linhas(&estatisticas));
}

static void acumula_linhas_entre_trechos(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    registrar(&estatisticas, "<p>");
    registrar(&estatisticas, "um\ndo");
    registrar(&estatisticas, "is\n");
    registrar(&estatisticas, "</p>");
    TEST_ASSERT_EQUAL_INT(3, estatisticas_linhas(&estatisticas));
}

static void quebra_no_estilo_windows_conta_uma_linha(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    registrar(&estatisticas, "um\r\ndois\r\n");
    TEST_ASSERT_EQUAL_INT(2, estatisticas_linhas(&estatisticas));
}

static void conta_pares_de_tags(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    estatisticas_registrar_par(&estatisticas);
    estatisticas_registrar_par(&estatisticas);
    TEST_ASSERT_EQUAL_INT(2, estatisticas_pares(&estatisticas));
}

static void soma_caracteres_de_conteudo(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    estatisticas_somar_caracteres(&estatisticas, 10);
    estatisticas_somar_caracteres(&estatisticas, 5);
    TEST_ASSERT_EQUAL_INT(15, estatisticas_caracteres(&estatisticas));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(comeca_zerada);
    RUN_TEST(conta_linhas_terminadas_por_quebra);
    RUN_TEST(conta_ultima_linha_sem_quebra);
    RUN_TEST(conta_linhas_em_branco);
    RUN_TEST(acumula_linhas_entre_trechos);
    RUN_TEST(quebra_no_estilo_windows_conta_uma_linha);
    RUN_TEST(conta_pares_de_tags);
    RUN_TEST(soma_caracteres_de_conteudo);
    return UNITY_END();
}
