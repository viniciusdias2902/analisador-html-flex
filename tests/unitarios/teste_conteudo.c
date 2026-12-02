/* Testes da contagem de caracteres do conteúdo exibido. */
#include <string.h>

#include "dominio/conteudo.h"
#include "unity.h"

void setUp(void)
{
}

void tearDown(void)
{
}

static size_t adicionar(FluxoDeConteudo *fluxo, const char *texto)
{
    return conteudo_adicionar_texto(fluxo, texto, strlen(texto));
}

static void conta_os_caracteres_de_um_texto_simples(void)
{
    FluxoDeConteudo fluxo;

    conteudo_iniciar(&fluxo);
    TEST_ASSERT_EQUAL_INT(11, adicionar(&fluxo, "Olá, mundo!"));
}

static void sequencia_de_espacos_vale_um_caractere(void)
{
    FluxoDeConteudo fluxo;

    conteudo_iniciar(&fluxo);
    TEST_ASSERT_EQUAL_INT(3, adicionar(&fluxo, "a  \n\t b"));
}

static void espacos_nas_pontas_do_bloco_nao_contam(void)
{
    FluxoDeConteudo fluxo;

    conteudo_iniciar(&fluxo);
    TEST_ASSERT_EQUAL_INT(2, adicionar(&fluxo, "\n    oi\n  "));
    conteudo_quebrar_bloco(&fluxo);
    TEST_ASSERT_EQUAL_INT(2, adicionar(&fluxo, "  ok"));
}

static void texto_so_de_espacos_nao_conta(void)
{
    FluxoDeConteudo fluxo;

    conteudo_iniciar(&fluxo);
    TEST_ASSERT_EQUAL_INT(0, adicionar(&fluxo, " \n\t "));
    TEST_ASSERT_EQUAL_INT(1, adicionar(&fluxo, "a"));
}

/* Em "<p>Olá <b>mundo</b></p>" o navegador exibe "Olá mundo": 9 caracteres. */
static void espaco_entre_trechos_do_mesmo_bloco_conta(void)
{
    FluxoDeConteudo fluxo;

    conteudo_iniciar(&fluxo);
    TEST_ASSERT_EQUAL_INT(3, adicionar(&fluxo, "Olá "));
    TEST_ASSERT_EQUAL_INT(6, adicionar(&fluxo, "mundo"));
}

static void espaco_no_inicio_do_trecho_seguinte_conta(void)
{
    FluxoDeConteudo fluxo;

    conteudo_iniciar(&fluxo);
    TEST_ASSERT_EQUAL_INT(1, adicionar(&fluxo, "a"));
    TEST_ASSERT_EQUAL_INT(2, adicionar(&fluxo, " b"));
}

static void espaco_nao_atravessa_quebra_de_bloco(void)
{
    FluxoDeConteudo fluxo;

    conteudo_iniciar(&fluxo);
    TEST_ASSERT_EQUAL_INT(1, adicionar(&fluxo, "a "));
    conteudo_quebrar_bloco(&fluxo);
    TEST_ASSERT_EQUAL_INT(1, adicionar(&fluxo, " b"));
}

static void acento_e_entidade_valem_um_caractere_cada(void)
{
    FluxoDeConteudo fluxo;

    conteudo_iniciar(&fluxo);
    TEST_ASSERT_EQUAL_INT(4, adicionar(&fluxo, "é&amp;€&#233;"));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(conta_os_caracteres_de_um_texto_simples);
    RUN_TEST(sequencia_de_espacos_vale_um_caractere);
    RUN_TEST(espacos_nas_pontas_do_bloco_nao_contam);
    RUN_TEST(texto_so_de_espacos_nao_conta);
    RUN_TEST(espaco_entre_trechos_do_mesmo_bloco_conta);
    RUN_TEST(espaco_no_inicio_do_trecho_seguinte_conta);
    RUN_TEST(espaco_nao_atravessa_quebra_de_bloco);
    RUN_TEST(acento_e_entidade_valem_um_caractere_cada);
    return UNITY_END();
}
