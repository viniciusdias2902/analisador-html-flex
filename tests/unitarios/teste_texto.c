/* Testes das operações sobre o conteúdo textual. */
#include <stdlib.h>
#include <string.h>

#include "unity.h"
#include "util/texto.h"

void setUp(void)
{
}

void tearDown(void)
{
}

static void identifica_os_espacos_do_html(void)
{
    TEST_ASSERT_TRUE(texto_eh_espaco(' '));
    TEST_ASSERT_TRUE(texto_eh_espaco('\t'));
    TEST_ASSERT_TRUE(texto_eh_espaco('\n'));
    TEST_ASSERT_TRUE(texto_eh_espaco('\r'));
    TEST_ASSERT_TRUE(texto_eh_espaco('\f'));
    TEST_ASSERT_FALSE(texto_eh_espaco('a'));
    TEST_ASSERT_FALSE(texto_eh_espaco('\xC3'));
}

static void normaliza_espacos_das_pontas_e_do_meio(void)
{
    const char *bruto = "\n   Olá,\n\t  mundo   cruel  \n";
    char *normalizado = texto_normalizar(bruto, strlen(bruto));

    TEST_ASSERT_EQUAL_STRING("Olá, mundo cruel", normalizado);
    free(normalizado);
}

static void normaliza_texto_so_de_espacos_para_vazio(void)
{
    char *normalizado = texto_normalizar(" \n\t ", 4);

    TEST_ASSERT_EQUAL_STRING("", normalizado);
    free(normalizado);
}

static void normaliza_apenas_o_trecho_indicado(void)
{
    char *normalizado = texto_normalizar("um dois tres", 6);

    TEST_ASSERT_EQUAL_STRING("um doi", normalizado);
    free(normalizado);
}

static void caractere_ascii_ocupa_um_byte(void)
{
    TEST_ASSERT_EQUAL_INT(1, texto_tamanho_do_caractere("abc", 3));
}

static void caractere_utf8_ocupa_varios_bytes(void)
{
    TEST_ASSERT_EQUAL_INT(2, texto_tamanho_do_caractere("éa", 3));
    TEST_ASSERT_EQUAL_INT(3, texto_tamanho_do_caractere("€a", 4));
    TEST_ASSERT_EQUAL_INT(4, texto_tamanho_do_caractere("😀a", 5));
}

static void caractere_utf8_truncado_nao_ultrapassa_o_trecho(void)
{
    TEST_ASSERT_EQUAL_INT(2, texto_tamanho_do_caractere("€", 2));
}

static void entidade_conta_como_um_unico_caractere(void)
{
    TEST_ASSERT_EQUAL_INT(5, texto_tamanho_do_caractere("&amp;x", 6));
    TEST_ASSERT_EQUAL_INT(6, texto_tamanho_do_caractere("&nbsp;", 6));
    TEST_ASSERT_EQUAL_INT(6, texto_tamanho_do_caractere("&#233;", 6));
    TEST_ASSERT_EQUAL_INT(6, texto_tamanho_do_caractere("&#xE9;", 6));
}

static void e_comercial_solto_e_um_caractere_comum(void)
{
    TEST_ASSERT_EQUAL_INT(1, texto_tamanho_do_caractere("& b", 3));
    TEST_ASSERT_EQUAL_INT(1, texto_tamanho_do_caractere("&;", 2));
    TEST_ASSERT_EQUAL_INT(1, texto_tamanho_do_caractere("&semfim", 7));
    TEST_ASSERT_EQUAL_INT(1, texto_tamanho_do_caractere("&amp;", 4));
    TEST_ASSERT_EQUAL_INT(1, texto_tamanho_do_caractere("&#;", 3));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(identifica_os_espacos_do_html);
    RUN_TEST(normaliza_espacos_das_pontas_e_do_meio);
    RUN_TEST(normaliza_texto_so_de_espacos_para_vazio);
    RUN_TEST(normaliza_apenas_o_trecho_indicado);
    RUN_TEST(caractere_ascii_ocupa_um_byte);
    RUN_TEST(caractere_utf8_ocupa_varios_bytes);
    RUN_TEST(caractere_utf8_truncado_nao_ultrapassa_o_trecho);
    RUN_TEST(entidade_conta_como_um_unico_caractere);
    RUN_TEST(e_comercial_solto_e_um_caractere_comum);
    return UNITY_END();
}
